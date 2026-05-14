#ifndef SAFE_STRDUP_H
#define SAFE_STRDUP_H

/* Returns a heap-allocated, NUL-terminated copy of `s`.
 * Caller owns the result and must free() it.
 * Returns NULL on allocation failure. Returns NULL if `s` is NULL. */
char *safe_strdup(const char *s);

#endif
