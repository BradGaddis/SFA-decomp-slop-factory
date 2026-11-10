#include "types.h"

typedef struct Node {
    struct Node *f0;
    struct Node *f4;
    u32 f8;
    struct Node *fC;
    u32 f10;
} Node;

__declspec(section ".data") extern u32 lbl_8021CA18;
extern u32 fn_801F201C();

u32 fn_801F1BF4(u32 arg0, u32 arg1, u32 arg2) {
    u32 *t;
    Node *node;
    Node *next;
    Node *entry;
    u8 *p;
    u32 idx;

    t = &lbl_8021CA18;
    idx = 0;
    while (arg2 > *t) {
        t += 1;
        idx += 1;
    }
    entry = (Node *) (arg1 - 4);
    node = entry->f0;
    p = (u8 *) arg0 + idx * 8 + 4;
    if (node->fC == NULL) {
        if (*(Node **) (p + 4) != node) {
            if (*(Node **) p == node) {
                *(Node **) (p + 4) = (*(Node **) (p + 4))->f0;
                *(Node **) p = (*(Node **) p)->f0;
            } else {
                node->f0->f4 = node->f4;
                node->f4->f0 = node->f0;
                node->f4 = *(Node **) (p + 4);
                node->f0 = node->f4->f0;
                node->f0->f4 = node;
                node->f4->f0 = node;
                *(Node **) (p + 4) = node;
            }
        }
    }
    entry->f4 = node->fC;
    node->fC = entry;
    if (--node->f10 == 0) {
        if (*(Node **) (p + 4) == node) {
            *(Node **) (p + 4) = node->f4;
        }
        if (*(Node **) p == node) {
            *(Node **) p = node->f0;
        }
        node->f0->f4 = node->f4;
        next = node->f4;
        next->f0 = node->f0;
        if (*(Node **) (p + 4) == node) {
            *(Node **) (p + 4) = NULL;
        }
        if (*(Node **) p == node) {
            *(Node **) p = NULL;
        }
        return fn_801F201C(arg0, (u32) node, (u32) p, (u32) next, idx, (u32) entry);
    }
    return arg0;
}
