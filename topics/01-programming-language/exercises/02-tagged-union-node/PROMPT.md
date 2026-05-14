# Exercise 02 — Tagged-union `Node` and `node_free`

Topic #1 — Programming Language (C). Phase 4: paper first, photo into
`topics/01-programming-language/photos/02-tagged-union-node-*.jpg`,
then type into `solution.c` and run the tests.

Build a tagged-union sum type that is either an `int` or an *owned*
heap string, plus matching constructors and a destructor.

## Contract

The header (`solution.h`) is given. You implement three functions in
`solution.c`:

```
Node *node_int(int v);
Node *node_str(const char *s);
void  node_free(Node *n);
```

Behavior:

- `node_int(v)` allocates a `Node` with `kind == NODE_INT` and
  `as.i == v`. Returns `NULL` on allocation failure.
- `node_str(s)` allocates a `Node` with `kind == NODE_STR` and `as.s`
  pointing at a heap copy of `s`. Returns `NULL` if `s` is `NULL` or
  on allocation failure. The copy must outlive `s` — don't store the
  input pointer directly.
- `node_free(n)` releases everything `n` owns: for `NODE_STR`, free
  the inner string *before* freeing the struct. `NULL` is a no-op.

You may not call `strdup`. You can call `safe_strdup` from exercise 01
or roll the copy inline.

## What this exercise is testing

- Tagged union with `enum NodeKind` plus `union as`
- Allocating a struct and initialising the active union member only
- Ownership: who owns the inner `char *` (the `Node` does)
- `switch (n->kind)` in the destructor — never blindly free `as.s`
  regardless of kind
- Cleanup discipline on the *partial-failure path*: if `malloc` for the
  struct succeeds but the inner-string copy fails, you must `free` the
  struct before returning `NULL` — no half-built nodes leaked
- `NULL` safety in `node_free`

## Bar

- `node_str("")` round-trips: a 1-byte heap copy holding only `'\0'`.
- `node_free(NULL)` is a no-op, not a crash.
- ASan must stay silent: zero leaks, zero double-frees, zero
  use-after-free.
- The destructor switches on `kind` — a future `NODE_LIST` shouldn't
  break it; the `default:` case should be deliberate.

## Out of scope

- Don't add new tag values. Two is enough.
- Don't return error codes. `NULL` = failure.
- Don't add `node_print` or other helpers — keep the surface small.

## How to run

```
cmake --build build
ctest --test-dir build -R 01-programming-language/02-tagged-union-node --output-on-failure
```
