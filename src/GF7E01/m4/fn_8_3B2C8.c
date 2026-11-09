#include "types.h"

typedef struct Node Node;
struct Node {
    Node *left;   /* 0x0 */
    Node *right;  /* 0x4 */
    u32 pad;      /* 0x8 */
    u32 key;      /* 0xc */
};

typedef struct Tree {
    u32 field_0;  /* 0x0 */
    Node *root;   /* 0x4 */
} Tree;

extern u32 lbl_8_data_262C;
extern Node *fn_8_4DA48(Tree *tree, Node *parent, s32 a, s32 b, u32 *value);

u32 *fn_8_3B2C8(Tree *tree, u32 *pkey) {
    u32 tmp[2];
    Node *node;
    Node *parent;
    Node *pred;
    s32 a;
    s32 b;
    node = tree->root;
    parent = (Node *)&tree->root;
    pred = 0;
    a = 1;
    b = 1;
    while (node != 0) {
        parent = node;
        if (*pkey < node->key) {
            node = node->left;
            a = 1;
        } else {
            pred = node;
            node = node->right;
            a = 0;
            b = 0;
        }
    }
    if (pred != 0 && *pkey <= pred->key) {
        return &pred->key;
    }
    tmp[0] = *pkey;
    tmp[1] = lbl_8_data_262C;
    return (u32 *)((u8 *)fn_8_4DA48(tree, parent, a, b, tmp) + 0xc);
}
