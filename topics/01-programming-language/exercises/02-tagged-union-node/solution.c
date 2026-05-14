#include "solution.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define _POSIX_C_SOURCE 200809L

static char *str_dup(const char *s) 
{
    size_t n = strlen(s) + 1;       // +1 for the null terminator
    char *copy = malloc(n);
    if (!copy) return NULL;
    memcpy(copy, s, n);
    return copy;
}

Node *node_int(int v)
{
    Node *n = malloc(sizeof *n);

    if(!n) return NULL;

    n->kind = NODE_INT;
    n->val.i = v;

    return n;
}

Node *node_str(const char *s)
{
    if(!s) return NULL;
    Node *n = malloc(sizeof *n);

    if(!n) return NULL;

    n->kind = NODE_STR;
    n->val.s = str_dup(s);

    return n;
}

void node_free(Node *n)
{
   if(!n) return;

   if(n->kind == NODE_STR) free(n->val.s);
   free(n);
}
