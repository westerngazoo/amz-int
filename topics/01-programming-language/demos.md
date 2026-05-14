# Topic #1 — Demos of every Phase-1 gotcha

One small, runnable example per self-check question. Compile each with:

```
gcc -std=c11 -Wall -Wextra -O2 -fsanitize=address,undefined demo.c && ./a.out
```

Some demos rely on `-O2` to surface the bug (the optimizer is part of
the lesson). The point of each demo is *not* to write production code —
it is to *show the failure mode in isolation* so the model sticks.

---

## Q1 — string literal vs `char[]`

```c
#include <string.h>

int main(void) {
    char *p  = "abc";   // points into .rodata (read-only)
    char  a[] = "abc";  // 4 bytes copied onto the stack: a,b,c,\0

    a[0] = 'A';         // OK — writing to your own stack buffer
    p[0] = 'A';         // UB — writing to read-only memory
    return 0;
}
```

**What happens:** `p[0] = 'A'` segfaults on Linux/macOS (`.rodata` is
mapped read-only). On some embedded systems it silently corrupts.
**Fix:** if you need to mutate, use `char a[] = "..."` or copy into a
heap buffer with `malloc + memcpy`.

---

## Q2 — the optimizer eats your overflow check

```c
#include <stdio.h>
#include <limits.h>

static int unsafe(int x) {
    if (x + 1 < x) return -1;   // signed overflow is UB →
    return 0;                   // optimizer assumes false → branch deleted
}

int main(void) {
    printf("%d\n", unsafe(INT_MAX));   // expected -1, prints 0 at -O2
    return 0;
}
```

**What happens:** at `-O0` the check fires (returns -1). At `-O2`
GCC/Clang prove `x + 1 > x` for any defined `x` and **delete the `if`**.
The function silently returns 0 for `INT_MAX`.

**Fix — three variants:**

```c
// (A) check before the op, in defined territory
if (x > INT_MAX - 1) return -1;

// (B) compiler builtin — easiest, portable across GCC/Clang
int r;
if (__builtin_add_overflow(x, 1, &r)) return -1;

// (C) C23
#include <stdckdint.h>
int r;
if (ckd_add(&r, x, 1)) return -1;
```

---

## Q3 — `realloc` leak-on-failure

```c
#include <stdlib.h>
#include <string.h>

int main(void) {
    char *p = malloc(16);
    strcpy(p, "hello");

    // BUG: if realloc fails, returns NULL, and we just lost the
    // only pointer to the original 16-byte block.
    p = realloc(p, (size_t)-1);   // (size_t)-1 forces failure
    if (!p) { /* leaked the original */ return 1; }

    free(p);
    return 0;
}
```

**Fix:** never overwrite the only pointer you have until you know
realloc succeeded.

```c
void *tmp = realloc(p, n);
if (!tmp) {
    /* p still valid — keep using it, or free(p) and bail */
    return -1;
}
p = tmp;
```

---

## Q4 — `sizeof` on an array parameter

```c
#include <stdio.h>

static void f(int a[10]) {
    printf("inside f:  sizeof a = %zu\n", sizeof a);   // sizeof(int*) — 8 on 64-bit
}

int main(void) {
    int x[10];
    printf("in main:   sizeof x = %zu\n", sizeof x);   // 40
    f(x);
    return 0;
}
```

**What happens:** `int a[10]` decays to `int *a` at the call boundary.
Inside `f`, `sizeof a` is the pointer size, not 40. The classic
`sizeof(arr)/sizeof(arr[0])` length idiom works *only at the array's
declaration scope*, never inside a function it was passed to.

**Fix:** pass the length explicitly. `void f(int *a, size_t n);`

---

## Q5 — reverse `size_t` loop is infinite

```c
#include <stdio.h>

int main(void) {
    size_t n = 5;
    for (size_t i = n - 1; i >= 0; i--) {  // i >= 0 always true (unsigned)
        printf("%zu\n", i);
        if (i > 100) break;                // safety net so we don't spin
    }
    return 0;
}
```

**What happens:** when `i == 0` and we decrement, `i` wraps to `SIZE_MAX`
(defined behavior — unsigned wraps modulo 2^N, *not* UB). The condition
is still true. The loop prints `4, 3, 2, 1, 0, SIZE_MAX, SIZE_MAX-1,
...` until our safety net breaks out.

**Fix — the C idiom:**

```c
for (size_t i = n; i-- > 0; ) {
    /* visits n-1, n-2, ..., 0 */
}
```

The post-decrement in the condition does the wrap-safety dance for you.

---

## Q6 — `memcpy` vs `memmove` on overlapping regions

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char buf[8] = "abcdef";

    /* Want to shift "bcdef" one to the right → "abcdef" → "aabcde" */
    memcpy(buf + 1, buf, 5);   // UB — regions overlap
    printf("memcpy:  %s\n", buf);

    char buf2[8] = "abcdef";
    memmove(buf2 + 1, buf2, 5);
    printf("memmove: %s\n", buf2);  // "aabcde" — correct
    return 0;
}
```

**What happens:** `memcpy` makes no overlap guarantee; on a SIMD-y
implementation you may get `"aaaaaa"` or worse. `memmove` checks the
direction (here `dst > src` so it copies backward) and is safe.

**Fix:** use `memmove` whenever the regions might overlap. If you've
proven they don't, `memcpy` documents that.

---

## Q7 — `strtok` mutates input + holds static state

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char buf[] = "a,b,c";

    char *t = strtok(buf, ",");
    printf("token1: %s\n", t);
    printf("buf is now: ");
    for (size_t i = 0; i < sizeof buf; i++)
        printf("%c", buf[i] ? buf[i] : '|');   // | shows the inserted '\0'
    printf("\n");

    t = strtok(NULL, ",");                 // continues from internal static
    printf("token2: %s\n", t);

    /* DANGER: if a *different* call to strtok happens between these
     * two NULL calls (in another function, on another buffer), the
     * shared static state is overwritten and we silently jump to the
     * other string. Reentrancy bug. Use strtok_r in real code. */
    return 0;
}
```

**What you'll see:**

```
token1: a
buf is now: a|b,c
token2: b
```

The `,` between `a` and `b` was overwritten with `\0`. Two more
landmines:

```c
strtok("a,b", ",");   // UB — string literal lives in .rodata,
                      // strtok will try to write to it
```

**Fix:** `strtok_r(str, delim, &saveptr)` — state lives in the caller's
`saveptr`, so it's reentrant and thread-safe.

---

## Q8 — `static` inside a function

```c
#include <stdio.h>

static void f(void) {
    static int counter;     // zero-initialized; persists across calls
    counter++;
    printf("%d ", counter);
}

int main(void) {
    f(); f(); f();          // prints "1 2 3"
    return 0;
}
```

**What's actually happening:** the compiler emits a hidden symbol with
internal linkage (something like `f.counter`) in `.bss`. Block scope
hides it from other code; static storage duration keeps it alive for
the program. The keyword `static` does *double duty* — at block scope it
changes lifetime; at file scope it changes linkage.

**Threading caveat:**

```c
/* Two threads racing on this counter is a data race — UB. */
static int counter;
counter++;   /* read-modify-write, not atomic */
```

If a `static` local can be touched from multiple threads, make it
`_Atomic int` (C11) or guard it with a mutex.

---

## Q9 — half-built tagged union on OOM

```c
typedef struct {
    NodeKind kind;
    union { int i; char *s; } val;
} Node;

/* BUG: if str_dup fails, we return a Node whose val.s is NULL.
 * The caller has no way to know construction half-failed. */
Node *node_str_buggy(const char *s) {
    Node *n = malloc(sizeof *n);
    if (!n) return NULL;
    n->kind = NODE_STR;
    n->val.s = str_dup(s);     // may return NULL
    return n;                  // ← lies on partial failure
}

/* FIX: atomic constructor — fully succeeds or returns NULL. */
Node *node_str(const char *s) {
    if (!s) return NULL;
    Node *n = malloc(sizeof *n);
    if (!n) return NULL;
    n->kind = NODE_STR;
    n->val.s = str_dup(s);
    if (!n->val.s) { free(n); return NULL; }
    return n;
}
```

**Rule of thumb:** every constructor in C should be *atomic* — either
fully succeeds or returns NULL with no allocations leaked. The fix
above does both NULL-input handling and OOM cleanup in one pass.

---

## Q10 — sanitizers turn silent UB into loud aborts

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *p = malloc(sizeof *p);
    *p = 42;
    free(p);

    /* Use-after-free. The slot hasn't been recycled yet, so a plain
     * Debug build often prints 42 and "passes". Add a sanitizer and
     * the program aborts with the exact line. */
    printf("%d\n", *p);
    return 0;
}
```

**Plain build (`gcc demo.c`)**: prints `42`. You walk away thinking
the code works.

**With sanitizer (`gcc -fsanitize=address demo.c`)**:

```
==12345==ERROR: AddressSanitizer: heap-use-after-free on address 0x...
READ of size 4 at 0x...
    #0 main demo.c:9
freed by thread T0 here:
    #0 free
    #1 main demo.c:7
previously allocated by thread T0 here:
    #0 malloc
    #1 main demo.c:4
```

Same code, two different stories. That gap — silent UB vs a labeled
abort — is why our CMake turns sanitizers on for Debug. They don't make
the code correct; they make the bugs *visible*.

**One bonus UBSan demo** to round out Q2 + Q5:

```c
#include <limits.h>
int main(void) {
    int x = INT_MAX;
    int y = x + 1;        // signed overflow
    return y;
}
```

Plain build: silently returns whatever the optimizer decided.
`-fsanitize=undefined`:

```
runtime error: signed integer overflow: 2147483647 + 1 cannot be
represented in type 'int'
```

That single line, pointing at the exact source location, is the entire
case for sanitizers in study builds.
