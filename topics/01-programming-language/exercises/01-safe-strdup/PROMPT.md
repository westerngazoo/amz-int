# Exercise 01 — `safe_strdup`

Topic #1 — Programming Language (C). Phase 4: implement on paper first,
photo into `topics/01-programming-language/photos/01-safe-strdup-*.jpg`.
After the photo, you may type your paper version into `solution.c` and
run the tests; ASan + UBSan will catch leaks and overruns.

## Contract

```
char *safe_strdup(const char *s);
```

- Returns a newly heap-allocated, NUL-terminated copy of `s`.
- The caller owns the result and must `free()` it.
- On allocation failure, returns `NULL`. The original `s` is not modified.
- If `s` is `NULL`, return `NULL` (do not crash).

You may not call `strdup` or any library function that already does the
job. You may use anything in `<string.h>`, `<stdlib.h>`, `<stddef.h>`.

## What this exercise is testing

- `malloc` sizing and the `+1` for the NUL terminator
- `NULL`-input handling at the boundary
- Allocation-failure handling
- `size_t` for sizes, not `int`
- Ownership convention in the doc comment

## Acceptance criteria

Your paper answer should include:

1. The function definition.
2. A one-line doc comment above it stating ownership ("caller frees").
3. A short `main` (or pseudo-`main`) showing one correct usage,
   including the matching `free`.
4. A list, in your own words, of the edge cases your implementation
   handles — at minimum: `NULL` input, empty string `""`, allocation
   failure.

## Out of scope (don't do these)

- No `strncpy`. No `strcpy_s`. No `strdup`.
- No global state, no error codes via `errno`.
- No length cap — assume `s` is properly NUL-terminated.

## Bar

Strong-Hire bar for this one is small but exact:

- `malloc(strlen(s) + 1)`, never `+ 0`.
- The `NULL` from `malloc` is checked and propagated.
- The copy uses `memcpy(dst, s, n + 1)` (copies the terminator) **or**
  `strcpy` — either is fine, but be ready to defend the choice.
- The empty string `""` round-trips correctly: a 1-byte allocation
  containing only `'\0'`.
- No leaks on the failure path.

## How to run the tests

From the repo root, after `cmake -S . -B build`:

```
cmake --build build
ctest --test-dir build -R 01-programming-language/01-safe-strdup --output-on-failure
```

When the green light is on (and you've photoed the paper version),
ping me for a Phase-5 evaluation.
