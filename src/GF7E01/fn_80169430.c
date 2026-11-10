#include "types.h"

__declspec(section ".data") extern u32 lbl_802FA458;
__declspec(section ".data") extern u32 lbl_802FA5EC;
extern u32 lbl_80386958;

typedef struct Node {
    u32 key;
    struct Node *left;
    struct Node *right;
} Node;

#define SENT ((Node *) &lbl_802FA5EC)

u32 fn_80169430(u32 param_1) {
    Node **slot;
    Node *node;
    Node *s;
    Node **p;

    lbl_802FA5EC = param_1;
    slot = (Node **) ((u8 *) &lbl_802FA458) + param_1 % 0x65;
    while (param_1 != (*slot)->key) {
        if (param_1 > (*slot)->key) {
            slot = &(*slot)->left;
        } else {
            slot = &(*slot)->right;
        }
    }
    node = *slot;
    if (node == SENT) {
        return 0xFFFFFFFF;
    }
    if (node->left == SENT) {
        *slot = node->right;
    } else if (node->right == SENT) {
        *slot = node->left;
    } else {
        p = &node->right;
        while (((Node *) *p)->left != SENT) {
            p = &node->left;
        }
        s = (Node *) *p;
        *p = s->right;
        s->left = node->left;
        s->right = node->right;
        *slot = s;
    }
    node->left = (Node *) lbl_80386958;
    lbl_80386958 = (u32) node;
    return 0;
}
