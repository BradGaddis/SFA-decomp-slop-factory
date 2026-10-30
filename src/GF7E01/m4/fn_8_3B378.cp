#include "types.h"
struct Node {
    Node* left;
    Node* right;
    Node* parent;
    u32 key;
};
struct Map {
    u8 pad[4];
    Node head;
};

extern "C" void fn_8_3B378(Node** out, Map* __restrict m, u32* __restrict key) {
    Node* x = m->head.left;
    Node* y = &m->head;
    while (x != NULL) {
        if (x->key >= *key) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    if (y == &m->head || *key < y->key) {
        *out = &m->head;
        return;
    }
    *out = y;
}
