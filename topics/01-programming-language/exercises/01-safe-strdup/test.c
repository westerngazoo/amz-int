/* test.c — exercise tests for safe_strdup.
 *
 * Goals:
 *   - Verify behavior against the contract in PROMPT.md.
 *   - Give ASan + UBSan something to chew on (the build enables both
 *     in Debug), so leaks and overruns surface as test failures.
 *
 * Each test exits the process on first failure with a clear line ref. */

#include "solution.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MUST(cond, msg)                                                \
    do {                                                               \
        if (!(cond)) {                                                 \
            fprintf(stderr, "FAIL %s:%d  %s\n", __FILE__, __LINE__,    \
                    (msg));                                            \
            exit(1);                                                   \
        }                                                              \
    } while (0)

static void test_null_input_returns_null(void)
{
    MUST(safe_strdup(NULL) == NULL, "NULL input must return NULL");
}

static void test_empty_string_roundtrips(void)
{
    char *r = safe_strdup("");
    MUST(r != NULL, "empty string must allocate");
    MUST(r[0] == '\0', "empty string must be NUL-terminated");
    free(r);
}

static void test_short_string_content(void)
{
    const char *src = "hello";
    char *r = safe_strdup(src);
    MUST(r != NULL, "non-empty string must allocate");
    MUST(r != src, "must return a distinct allocation, not the input");
    MUST(strcmp(r, src) == 0, "content must match the source");
    MUST(strlen(r) == 5, "length must match");
    free(r);
}

static void test_copy_is_independent(void)
{
    char src[] = "world";
    char *r = safe_strdup(src);
    MUST(r != NULL, "must allocate");
    MUST(r != src, "must be a distinct allocation");
    src[0] = 'X';
    MUST(strcmp(r, "world") == 0,
         "modifying source after copy must not affect copy");
    free(r);
}

static void test_long_string(void)
{
    enum { N = 1024 };
    char buf[N];
    for (size_t i = 0; i < (size_t)(N - 1); ++i) {
        buf[i] = 'a';
    }
    buf[N - 1] = '\0';

    char *r = safe_strdup(buf);
    MUST(r != NULL, "long string must allocate");
    MUST(strcmp(r, buf) == 0, "long content must match");
    MUST(strlen(r) == (size_t)(N - 1), "long length must match");
    /* Touch the last byte and the terminator — ASan trips on +0/-1
     * sizing mistakes. */
    MUST(r[N - 2] == 'a', "last data byte must be copied");
    MUST(r[N - 1] == '\0', "terminator must be present at the end");
    free(r);
}

static void test_embedded_nul_truncates_at_nul(void)
{
    /* By contract safe_strdup follows C-string semantics: it copies
     * up to the first '\0'. The trailing 'X' is past the terminator
     * and must not appear in the result. */
    const char src[] = {'a', 'b', '\0', 'X', '\0'};
    char *r = safe_strdup(src);
    MUST(r != NULL, "must allocate");
    MUST(strlen(r) == 2, "length must stop at first NUL");
    MUST(r[0] == 'a' && r[1] == 'b' && r[2] == '\0',
         "only bytes before NUL must be copied");
    free(r);
}

int main(void)
{
    test_null_input_returns_null();
    test_empty_string_roundtrips();
    test_short_string_content();
    test_copy_is_independent();
    test_long_string();
    test_embedded_nul_truncates_at_nul();
    puts("OK");
    return 0;
}
