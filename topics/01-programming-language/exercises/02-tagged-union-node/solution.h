#ifndef NODE_H
#define NODE_H

typedef enum {
    NODE_INT,
    NODE_STR
} NodeKind;

typedef struct Node {
    NodeKind kind;
    union {
        int   i;
        char *s;  /* heap-owned by the Node; node_free releases it */
    } val;
} Node;

/* Constructors. Return NULL on allocation failure. node_str also returns
 * NULL if `s` is NULL. The copy stored in val.s outlives the input. */
Node *node_int(int v);
Node *node_str(const char *s);

/* Destructor. Releases the node and any memory it owns.
 * Calling node_free(NULL) is a no-op. */
void  node_free(Node *n);

#endif
