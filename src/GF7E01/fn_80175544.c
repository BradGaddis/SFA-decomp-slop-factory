#include "types.h"

typedef struct Node {
    s32 f0;
    struct Node *next;
    s32 f8;
} Node;

extern u8 lbl_802FB050[];
extern s32 lbl_80386920;
extern Node *lbl_803869F0;
extern Node *lbl_80386A1C;

u32 fn_80175544(s32 *src, u32 n) {
    s32 idx = lbl_80386920;
    u8 *tab = lbl_802FB050;
    Node *p;
    Node *q;

    p = (Node *)((u8 *)(*(Node **)(tab + idx * 4 + 0x28)) - 0xC);
    if (lbl_803869F0 != NULL) {
        lbl_80386A1C->next = p;
    } else {
        lbl_803869F0 = p;
    }
    q = p;
    while (n != 0) {
        Node *r = q;
        q = q - 1;
        r->f0 = src[0];
        r->f8 = src[1];
        r->next = q;
        src += 2;
        n--;
    }
    q->next = NULL;
    lbl_80386A1C = q;
    *(Node **)(tab + idx * 4 + 0x28) = q;
    return (u32)(tab + idx * 4);
}
