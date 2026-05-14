# Exercise 03 — rtrim (C and C++)

Two language implementations, same algorithm. The point of the C++
counterpart is to **exercise lambdas** — specifically the canonical
`std::find_if` + lambda-predicate idiom that you'll use for *every*
custom-predicate algorithm in C++ (count_if, remove_if, partition,
all_of, ...). Get the lambda muscle wired now and it pays off forever.

---

## Phase 2 — Contract

### C version

```
void rtrim(char *s);
```

- **Input:** `s` — pointer to a writable, NUL-terminated C string. May
  be `NULL`.
- **Effect:** removes trailing whitespace **in place**, preserving the
  NUL discipline. After the call, `s` (if non-NULL) is a valid C string
  whose last byte before `'\0'` is *not* whitespace, or whose first
  byte *is* `'\0'` (the all-whitespace case).
- **Output:** none — pure side effect on the buffer.
- **Whitespace** = anything for which `isspace((unsigned char)c)` is
  true: ` `, `\t`, `\n`, `\v`, `\f`, `\r`.
- **NULL behaviour:** must not crash. Sanitizers will catch a deref.
- **Allocation:** none. Do not call `malloc`, `realloc`, or `strdup`.
- **Complexity target:** O(n) time, O(1) extra space.

### C++ version (lambda exercise)

```
void rtrim(std::string &s);
```

- **Input:** mutable reference to a `std::string`.
- **Effect:** trailing whitespace removed in place. `s.size()` reflects
  the new length; the underlying buffer is shortened (or left as-is —
  capacity is implementation's choice).
- **Whitespace test:** `std::isspace` on `unsigned char` (yes, the cast
  is still required — same UB rule as C).
- **Implementation requirement for this drill:** use **`std::find_if`
  with a lambda predicate** on a reverse iterator range, then `erase`
  from the converted forward iterator to `end()`. The `pop_back` while
  loop is *not* the version we want here — it doesn't use a lambda.
- **Complexity target:** O(n) time, O(1) extra space (the lambda is a
  zero-overhead inline closure; no heap allocation).

### Tiny example

```
input:   "hello \t\n  "
output:  "hello"

input:   "   "
output:  ""

input:   "no trailing"
output:  "no trailing"

input:   ""
output:  ""

input:   NULL    (C only)
output:  no crash
```

---

## Phase 3 — Algorithm description (no code)

### C version — the walk-back idiom

1. Guard the NULL input — if `s == NULL`, return.
2. Find the current length `n` with `strlen(s)`. (One O(n) scan; the
   only such scan in the function.)
3. While `n > 0` AND the byte at index `n - 1` is whitespace:
   - Decrement `n` and write `'\0'` at the new `n` position.
4. Return.

Edge cases the implementer must think about:

- **Empty string** → `n == 0` from the start; the `while` body never
  runs; correct.
- **All whitespace** → loop walks every byte, all the way to `n == 0`,
  and writes `'\0'` at index 0 → string is now `""`. Correct.
- **No trailing whitespace** → first iteration's condition is false →
  loop exits → string unchanged. Correct.
- **`isspace` argument type** → `s[n - 1]` is a `char`. On platforms
  where `char` is signed, a byte ≥ `0x80` would be a negative `int` after
  promotion → **UB for `isspace`**. Cast to `unsigned char` first.
  Failing this is the single most common interview-grade bug here.
- **Off-by-one** → write `'\0'` at index `n` *after* decrementing, not
  at index `n - 1` before. Use `s[--n] = '\0';` or split into two
  statements with the same effect. Get this wrong and you erase one too
  few or one too many bytes.
- **String literal input** → caller's responsibility, but worth
  remembering: `rtrim("abc ")` is UB because the literal lives in
  `.rodata`. The function can't detect this; it just trusts the
  contract.

### C++ version — the find_if + lambda + reverse-iterator dance

1. Build a lambda that takes an `unsigned char` and returns `true` for
   non-whitespace, `false` for whitespace. The lambda's job is to
   answer "is this the byte where we should *stop* trimming?".
2. Call `std::find_if(s.rbegin(), s.rend(), <lambda>)`. This walks the
   string **backward** and returns a *reverse* iterator to the first
   non-whitespace byte. If everything is whitespace, it returns
   `s.rend()`.
3. Convert the reverse iterator to a forward iterator with `.base()`.
   Important detail: `rit.base()` points **one past** the byte that
   `rit` points to (in forward terms), which is exactly the new `end()`
   you want.
4. Call `s.erase(<that forward iterator>, s.end())`.

Edge cases:

- **All whitespace** → `find_if` returns `rend()`. `rend().base()` is
  `s.begin()`. So `s.erase(s.begin(), s.end())` empties the string.
  Correct.
- **No trailing whitespace** → `find_if` returns `rbegin()`.
  `rbegin().base()` is `s.end()`. `s.erase(s.end(), s.end())` is a
  no-op. Correct.
- **The cast to `unsigned char` inside the lambda** is mandatory for
  the same UB reason as the C version. `std::isspace(static_cast<unsigned char>(c))`.
  Forgetting it is the C++ version of the C bug.
- **The lambda's parameter type:** take `unsigned char` (or `char` and
  cast inside) — but in either case `std::isspace` must receive an
  `unsigned char` value or `EOF`.

#### Lambda anatomy worth memorising

```
[ capture_clause ] ( parameter_list ) -> return_type { body }
```

For this exercise:
- **Capture clause:** empty — `[]`. The lambda needs no state from
  outside, and capturing nothing makes it a stateless function object,
  which the optimizer can inline trivially.
- **Parameter:** `unsigned char c` (or `char c` with a cast to
  `unsigned char` inside).
- **Return type:** can be deduced — omit the `-> bool`.
- **Body:** "is `c` not whitespace?".

The reason `[]` is the right capture here, not `[&]` or `[=]`:
defaulting to "capture by reference everything I touch" is a habit that
will cost you later — especially in async / async-task code where the
captured reference may outlive the lambda. Default to **explicit
capture**. Empty `[]` says "I depend on nothing from the enclosing
scope", and that's what we want here.

---

## What you do next

1. On paper, write **both** functions: the C `rtrim(char *s)` and the
   C++ `rtrim(std::string &s)` using `find_if` + lambda.
2. Photo. Drop into `photos/`.
3. I'll evaluate both as an Amazon interviewer — same rubric: correctness,
   complexity, language-specific issues, communication, bar-raiser verdict.
4. Type up your solutions into `solution.c` and `solution.cpp` (the
   stubs are there, replace the bodies). Then:

```
cmake --build build --target run-03-rtrim         # C version
cmake --build build --target run-03-rtrim_cpp     # C++ version
```

Both should print "all tests passed".
