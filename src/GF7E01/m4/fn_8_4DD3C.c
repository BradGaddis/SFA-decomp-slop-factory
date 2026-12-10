#include "types.h"

typedef struct Node {
    struct Node *left;
    struct Node *right;
    u32 parent;
} Node;

#define PARENT(n) ((Node *) ((n)->parent & 0xFFFFFFFEu))
#define RED(n) ((n)->parent & 1u)

extern void fn_8_4DF2C(Node *n, Node **root);
extern void fn_8_4DFAC(Node *n, Node **root);

void fn_8_4DD3C(Node *x, Node *root) {
    Node *y;
    Node *g;

    x->parent |= 1u;
    while (x != root && (PARENT(x)->parent & 1u) == 1u) {
        if (PARENT(x) == PARENT(PARENT(x))->left) {
            y = PARENT(PARENT(x))->right;
            if (y != NULL && (y->parent & 1u) == 1u) {
                PARENT(x)->parent &= 0xFFFFFFFEu;
                y->parent &= 0xFFFFFFFEu;
                g = PARENT(PARENT(x));
                x = g;
                g->parent |= 1u;
            } else {
                if (x == PARENT(x)->right) {
                    x = PARENT(x);
                    fn_8_4DF2C(x, &root);
                }
                PARENT(x)->parent &= 0xFFFFFFFEu;
                PARENT(PARENT(x))->parent |= 1u;
                fn_8_4DFAC(PARENT(PARENT(x)), &root);
            }
        } else {
            y = PARENT(PARENT(x))->left;
            if (y != NULL && (y->parent & 1u) == 1u) {
                PARENT(x)->parent &= 0xFFFFFFFEu;
                y->parent &= 0xFFFFFFFEu;
                g = PARENT(PARENT(x));
                x = g;
                g->parent |= 1u;
            } else {
                if (x == PARENT(x)->left) {
                    x = PARENT(x);
                    fn_8_4DFAC(x, &root);
                }
                PARENT(x)->parent &= 0xFFFFFFFEu;
                PARENT(PARENT(x))->parent |= 1u;
                fn_8_4DF2C(PARENT(PARENT(x)), &root);
            }
        }
    }
    root->parent &= 0xFFFFFFFEu;
}
