#include "types.h"

typedef struct Node Node;
struct Node {
    Node *left;
    Node *right;
    u32 unk8;
    u32 unkC;
    s32 id;
    u32 unk14;
    u32 ver;
};

typedef struct Key {
    u32 unk0;
    s32 id;
    u32 unk8;
    u32 ver;
} Key;

static inline u8 lessNK(Node *a, Key *b) {
    s32 x = a->id;
    u8 r;
    if (x != -1 && b->id != -1) {
        r = x < b->id;
    } else if (x != -1 && b->id == -1) {
        r = 1;
    } else if (x == -1 && b->id != -1) {
        r = 0;
    } else {
        r = a->ver < b->ver;
    }
    return r;
}

static inline u8 lessKN(Key *a, Node *b) {
    u8 r;
    if (a->id != -1 && b->id != -1) {
        r = a->id < b->id;
    } else if (a->id != -1 && b->id == -1) {
        r = 1;
    } else if (a->id == -1 && b->id != -1) {
        r = 0;
    } else {
        r = a->ver < b->ver;
    }
    return r;
}

void fn_8_3AE6C(Node **out, u8 *self, Key *key) {
    Node *node = *(Node **)(self + 4);
    Node *parent = (Node *)(self + 4);

    while (node != 0) {
        if (!lessNK(node, key)) {
            parent = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    if (parent == (Node *)(self + 4) || lessKN(key, parent)) {
        *out = (Node *)(self + 4);
    } else {
        *out = parent;
    }
}
