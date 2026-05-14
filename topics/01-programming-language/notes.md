# Topic #1 — Programming language (C)

## Phase 1 — Theory outline

C is a small, low-level, statically-typed language that gives you a
direct view of the machine. The language itself is roughly: types,
operators, control flow, functions, pointers, structs, unions, the
preprocessor. Everything else (containers, strings as objects, threads,
networking) is *not* in the core language; it lives in the standard
library or in code you write. That is exactly why we picked it — there
is nowhere to hide behind an abstraction.

The mental model to hold:
1. The compiler turns each `.c` file into an object file.
2. The linker stitches object files (and libraries) into one binary.
3. At runtime the binary has a stack, a heap, static storage, and
   read-only data. You manage all of it explicitly.

The C standard describes an *abstract machine*. The compiler is allowed
to do anything it wants as long as the *observable behavior* (I/O,
volatile access, program termination) matches that machine. This is why
"undefined behavior" matters: writing UB lets the optimizer do
surprising things, including deleting the surrounding code.


### 1. Memory model

Four kinds of storage:

| Storage     | Lifetime                         | Where             | Example                               |
| ----------- | -------------------------------- | ----------------- | ------------------------------------- |
| Automatic   | Function call (entry → return)   | Stack             | `int x;` inside a function            |
| Static      | Whole program                    | Data / BSS        | `static int n;`, globals, string lits |
| Allocated   | Until you `free()`               | Heap              | `malloc`, `calloc`, `realloc`         |
| Thread      | Lifetime of the thread (C11)     | Per-thread block  | `_Thread_local int tid;`              |

`malloc(n)` returns `n` bytes uninitialised, or `NULL` on failure.
`calloc(k, n)` returns `k*n` zeroed bytes (and checks the multiplication
for overflow).
`realloc(p, n)` may move the block; the old pointer is invalid after.
`free(p)` releases the block; freeing twice or freeing a non-`malloc`
pointer is UB.

Ownership has no language support — it lives in your head and in
comments. The convention is: whoever returns a `malloc`'d pointer
documents whether the caller must free it. Common idioms: a `_create`
function returns owned memory; a matching `_destroy` releases it.

Common bugs: leak (forgot `free`), double free, use-after-free,
returning the address of a stack local, freeing an interior pointer
(not the original `malloc` result). All of these are UB.


### 2. Pointers

A pointer is a typed memory address. The type matters because pointer
arithmetic is in *units of the pointee*: `p + 1` advances by
`sizeof(*p)` bytes.

- `&x` — address of `x`
- `*p` — the object `p` points at
- `p->m` — equivalent to `(*p).m`
- Arrays decay to a pointer to their first element in most contexts;
  `sizeof` and `&array` are the exceptions.
- A pointer can be `NULL`. Dereferencing `NULL` is UB.
- Function pointers: `int (*fp)(int, int) = &add;` then `fp(2, 3)`.
- `const T *p`  — pointer to const T (can't write through `p`)
- `T *const p`  — const pointer to T (can't repoint `p`)
- `const T *const p` — both.

Pointer pitfalls:
- "I returned the address of a local" — local dies at return; UB.
- "I incremented past the end" — one-past-the-end is allowed for
  comparison, but dereferencing it is UB.
- "I cast `int*` to `float*` and dereferenced" — strict aliasing UB.
  Use `memcpy` to type-pun safely.
- "I forgot the parentheses in a function-pointer typedef" —
  `typedef int (*cmp_fn)(const void*, const void*);` not
  `typedef int *cmp_fn(...)`.


### 3. Integer types & overflow

Standard integer types (sizes are minimums, real sizes are
implementation-defined): `char` ≥ 8 bits, `short` ≥ 16, `int` ≥ 16
(usually 32), `long` ≥ 32 (usually 64 on Linux/macOS, 32 on Windows),
`long long` ≥ 64. For deterministic widths use `<stdint.h>`:
`int8_t, int16_t, int32_t, int64_t` and the unsigned counterparts;
`size_t` for sizes/indices; `ptrdiff_t` for pointer differences;
`intptr_t` for pointers-as-integers when really needed.

`char` may be signed or unsigned — implementation-defined. If you do
arithmetic on bytes, use `unsigned char` or `uint8_t`.

Integer promotion: anything narrower than `int` is promoted to `int`
before arithmetic. Signed/unsigned mixed in one expression converts the
signed operand to unsigned; this bites loops like
`for (size_t i = n - 1; i >= 0; i--)` — `size_t` is unsigned, so the
condition is always true and you wrap forever.

Overflow rules:
- **Signed** overflow is **undefined behavior**. The compiler assumes
  it cannot happen and may delete checks like `if (x + 1 < x)`.
- **Unsigned** overflow is defined: it wraps modulo `2^N`.

Format specifiers worth memorizing for `printf`/`scanf`:
`%d` int, `%u` unsigned, `%ld`/`%lu` long, `%zu` size_t, `%zd` ssize/ptrdiff,
`%lld`/`%llu` long long, `%p` pointer, `%s` C string, `%c` char,
`%x` hex, `%f`/`%g` double. Mismatched format specifiers and arguments
are UB and are exactly the kind of thing `-Wformat=2` catches.


### 4. Strings

A C string is a `char` array containing a sequence of bytes terminated
by a `'\0'` byte. The terminator is part of the string's storage but
not its "length" as reported by `strlen`.

- `strlen(s)` — bytes before the first `'\0'`, O(n).
- `strcpy(dst, src)` — unsafe (no bounds). Prefer `memcpy` with a known
  length, or `snprintf` for formatted writes.
- `strncpy(dst, src, n)` — does **not** guarantee a `'\0'` terminator
  if `src` is at least `n` bytes long. Surprising. Many people prefer
  `snprintf` or a hand-written `safe_copy`.
- `strcmp(a, b)` — 0 if equal, else negative/positive.
- `memcmp(a, b, n)` — byte compare, used a lot for fixed-length keys.
- `strchr`, `strstr` — search.
- `strtok` — destructive tokenizer that uses a static buffer; not
  reentrant. Use `strtok_r` (POSIX) when available.

Pitfalls:
- Off-by-one when allocating: `malloc(strlen(s) + 1)`, never
  `malloc(strlen(s))`.
- Reading past the terminator because you forgot to write one.
- Treating `char*` as both "owned string" and "borrowed view"
  inconsistently.


### 5. Standard library essentials

Headers you should know cold:

- `<stddef.h>`  — `size_t`, `ptrdiff_t`, `NULL`, `offsetof`.
- `<stdint.h>`  — fixed-width integer types and limits.
- `<stdbool.h>` — `bool`, `true`, `false`.
- `<stdlib.h>`  — `malloc`, `calloc`, `realloc`, `free`, `qsort`,
  `bsearch`, `abs`, `atoi`, `strtol`, `exit`, `abort`, `rand`.
- `<string.h>`  — `memcpy`, `memmove` (overlap-safe), `memset`,
  `memcmp`, `strlen`, `strcmp`, `strncmp`, `strcpy`, `strncpy`,
  `strchr`, `strstr`.
- `<stdio.h>`   — `printf`, `scanf`, `snprintf`, `fopen`, `fclose`,
  `fread`, `fwrite`, `fgets`, `fputs`.
- `<ctype.h>`   — `isdigit`, `isalpha`, `isalnum`, `isspace`,
  `tolower`, `toupper`. Pass them `unsigned char`, not `char`.
- `<assert.h>`  — `assert(cond)` aborts in debug if false.
- `<limits.h>`  — `INT_MAX`, `INT_MIN`, `LONG_MAX`, `CHAR_BIT`, etc.
- `<errno.h>`   — `errno` global, `EINVAL`, `ENOMEM`, ...

`qsort(base, nmemb, size, compar)` — the canonical sort. The
comparator is `int (*)(const void*, const void*)`, returning negative/
zero/positive. Trap: don't write `*(int*)a - *(int*)b`; that overflows
on extreme inputs. Compare and return -1/0/1 explicitly.

`bsearch(key, base, nmemb, size, compar)` — same comparator shape.


### 6. Undefined behavior — the short list

Behaviors the standard says are UB. The compiler is allowed to assume
they never happen, which is why "it worked for me" is a lie.

- Signed integer overflow.
- Out-of-bounds array access (read or write).
- Dereferencing `NULL` or a wild pointer.
- Use-after-free, double free.
- Reading an uninitialised variable.
- Strict aliasing violation (cast through incompatible pointer types
  and dereference, except via `char*`/`unsigned char*`/`memcpy`).
- Modifying an object more than once between sequence points
  (`i = i++`, `a[i] = i++`).
- Shifting by a width ≥ the type's bit width (`x << 32` for a 32-bit x).
- Calling a function through a pointer of incompatible type.
- Calling `va_arg` with the wrong type.
- Returning from a function that's declared to return a value, without
  actually returning one (`-Werror=return-type` catches this).

Mitigations during prep: build with `-Wall -Wextra -Wpedantic
-fsanitize=address,undefined`. Our CMake does this in Debug.


### 7. Compilation model

- A *translation unit* is a `.c` file plus everything its
  `#include`s pull in.
- The preprocessor handles `#include`, `#define`, `#if`, `#ifdef`. It
  is text substitution; macros do not respect scope.
- Each translation unit is compiled to an object file (`.o`).
- The linker resolves *external* symbols across object files and
  libraries to produce a binary.

Storage class & linkage:

| Keyword      | Linkage              | Lifetime       | Notes                              |
| ------------ | -------------------- | -------------- | ---------------------------------- |
| (none) at file scope | external     | static         | Default for globals                |
| `static` at file scope | internal   | static         | Hidden from other translation units|
| `static` inside function | none     | static         | Persists across calls              |
| `extern`     | external             | static         | Declares without defining          |
| `auto` (default in fn) | none       | automatic      | Stack local                        |

Headers:
- A header is a *declaration* file: function prototypes, struct/union
  declarations, `extern` globals, macros, `inline` definitions.
- Use header guards (`#ifndef FOO_H / #define FOO_H / #endif`) or
  `#pragma once`.
- Definitions go in `.c`; declarations in `.h`. The "one definition
  rule" matters: a non-`static` global must have *exactly one*
  definition across the program.

`inline`: a hint, not a command. An `inline` function in a header must
either also be `static` or have exactly one external definition in some
`.c`.


### 8. Idioms (replacing what OO/STL give you)

C does not have classes, methods, templates, exceptions, or RAII. You
build the same effect with structs and discipline.

- **Encapsulation by opaque pointer:**
  ```
  // hashmap.h
  typedef struct Hashmap Hashmap;
  Hashmap *hashmap_create(void);
  void     hashmap_destroy(Hashmap *m);
  bool     hashmap_put(Hashmap *m, const char *k, int v);
  ```
  The struct definition lives in `hashmap.c`; callers can't poke at
  fields. This is the closest thing to a private class.

- **Polymorphism by function pointers / vtable:**
  ```
  typedef struct {
      int  (*compare)(const void *a, const void *b);
      void (*destroy)(void *self);
  } SetOps;
  ```
  Or one struct embedded inside another for "inheritance".

- **Tagged union for sum types:**
  ```
  typedef enum { NODE_INT, NODE_STR } NodeKind;
  typedef struct {
      NodeKind kind;
      union { int i; char *s; } as;
  } Node;
  ```

- **Error handling by return code, not exceptions.** Conventions:
  return `0` on success and `-1`/an enum on failure, or return a
  pointer (`NULL` on failure). Never mix the two in one function.

- **Construct + destruct paired calls:** `T *t = t_create(); ...
  t_destroy(t);`. Put the cleanup at a single `cleanup:` label and
  `goto cleanup;` from each error path — this is the closest thing to
  RAII C has and is the canonical idiom in the Linux kernel.

- **`assert` for invariants, return codes for runtime errors.**
  `assert(p != NULL)` is a programmer-error check; it should *never*
  fire in production. A user supplying bad input is not an `assert`.


### 9. Pre-Phase-2 self-check

Before we move to Phase 2 you should be able to answer, without
looking, these:

1. What is the difference between `char *p = "abc";` and
   `char p[] = "abc";`? Where does each live, and what can you do to
   each?
2. Why is `int x = INT_MAX; if (x + 1 < x)` not a reliable overflow
   check?
3. What does `realloc` do when the new size is smaller than the
   current size? When it's larger? When the call fails — what happens
   to the original pointer?
4. Given `void f(int a[10])`, what is `sizeof(a)` inside `f`?
5. Why is `for (size_t i = n - 1; i >= 0; i--)` an infinite loop?
6. What is the difference between `memcpy` and `memmove`?
7. Where does the string returned by `strtok` come from across calls?
8. If you have `static int counter;` inside a function, what's its
   lifetime and visibility?
9. Sketch a tagged union for a value that is either an int or a
   string, and the function that frees it correctly.
10. Why do we sanitise builds with `-fsanitize=address,undefined`
    instead of just running and seeing if it works?

These are the questions an Amazon interviewer can drop on you between
problem rounds. We will turn each weak answer into a Phase-4 paper
exercise.
