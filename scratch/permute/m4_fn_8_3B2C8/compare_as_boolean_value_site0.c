#include "types.h"
typedef struct Node { struct Node *left; struct Node *right; u8 pad[4]; u32 key; } Node;
typedef struct Map { u8 pad0[4]; Node *root; } Map;
extern u32 lbl_8_data_262C;
extern Node *fn_8_4DA48(Map *, Node *, u32 *);
u32 *fn_8_3B2C8(Map *m, u32 *k) {
    Node *n = m->root;
    Node *last = 0;
    u32 key = *k;
    u32 sp8;
    Node *r;
    while (n != 0) {
        if ((key < n->key) != 0) { n = n->left; }
        else { last = n; n = n->right; }
    }
    if (last != 0 && last->key >= *k) {
        return (u32 *)((u8*)last + 0xC);
    }
    sp8 = *k;
    r = fn_8_4DA48(m, last, &sp8);
    return (u32 *)((u8*)r + 0xC);
}
