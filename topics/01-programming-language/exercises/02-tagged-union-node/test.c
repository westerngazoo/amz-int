/* test.c — exercise tests for tagged-union Node + node_free.
 *
 * Behavioral assertions plus implicit ASan/UBSan coverage:
 *   - missing free of the inner string  -> ASan leak report on exit
 *   - double-free in node_free            -> ASan abort
 *   - use-after-free                      -> ASan abort
 *   - reading wrong union member          -> caller-side mistake; not
 *                                            tested here, but kind is
 *                                            asserted before access. */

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

static void test_int_constructor(void)
{
    Node *n = node_int(7);
    MUST(n != NULL, "node_int must allocate");
    MUST(n->kind == NODE_INT, "kind must be NODE_INT");
    MUST(n->val.i == 7, "as.i must hold the value");
    node_free(n);
}

static void test_int_negative(void)
{
    Node *n = node_int(-42);
    MUST(n != NULL, "node_int must allocate");
    MUST(n->kind == NODE_INT, "kind must be NODE_INT");
    MUST(n->val.i == -42, "as.i must hold a negative value");
    node_free(n);
}

static void test_str_constructor(void)
{
    const char *src = "hello";
    Node *n = node_str(src);
    MUST(n != NULL, "node_str must allocate");
    MUST(n->kind == NODE_STR, "kind must be NODE_STR");
    MUST(n->val.s != NULL, "inner string must be allocated");
    MUST(n->val.s != src, "inner string must be a distinct heap copy");
    MUST(strcmp(n->val.s, src) == 0, "content must match");
    MUST(strlen(n->val.s) == 5, "length must match");
    node_free(n);
}

static void test_str_empty(void)
{
    Node *n = node_str("");
    MUST(n != NULL, "empty string must allocate");
    MUST(n->kind == NODE_STR, "kind must be NODE_STR");
    MUST(n->val.s != NULL, "inner string must be allocated");
    MUST(n->val.s[0] == '\0', "empty string must be NUL-terminated");
    node_free(n);
}

static void test_str_null_input_returns_null(void)
{
    MUST(node_str(NULL) == NULL,
         "node_str(NULL) must return NULL");
}

static void test_free_null_is_no_op(void)
{
    node_free(NULL);  /* must not crash, must not abort */
}

static void test_str_copy_is_independent(void)
{
    char src[] = "world";
    Node *n = node_str(src);
    MUST(n != NULL, "must allocate");
    MUST(n->val.s != src, "must be a distinct heap copy");
    src[0] = 'X';
    MUST(strcmp(n->val.s, "world") == 0,
         "modifying source must not affect the node's copy");
    node_free(n);
}

static void test_many_nodes_no_leaks(void)
{
    /* Bulk allocate + free both kinds. ASan reports a leak summary on
     * exit; even one missed free of an inner string fails the test. */
    enum { N = 64 };
    Node *nodes[N];
    for (int i = 0; i < N; ++i) {
        nodes[i] = (i % 2 == 0) ? node_int(i) : node_str("payload");
        MUST(nodes[i] != NULL, "bulk allocation must succeed");
    }
    for (int i = 0; i < N; ++i) {
        node_free(nodes[i]);
    }
}

int main(void)
{
    test_int_constructor();
    test_int_negative();
    test_str_constructor();
    test_str_empty();
    test_str_null_input_returns_null();
    test_free_null_is_no_op();
    test_str_copy_is_independent();
    test_many_nodes_no_leaks();
    puts("OK");
    return 0;
}
