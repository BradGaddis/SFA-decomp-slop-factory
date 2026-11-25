#include "types.h"

typedef struct Node {
    u32 v0;
    struct Node *next;
    u32 v2;
} Node;

extern u8 lbl_802FB050[];
extern s32 lbl_80386920;
extern u8 *lbl_803869F4;
extern u8 *lbl_803869F8;

void fn_8017574C(const u32 *src, u32 count) {
    u8 *base = lbl_802FB050;
    u32 idx = lbl_80386920;
    u32 *q;
    Node *node;
    Node *dst;

    q = (u32 *) (base + idx * 4);
    dst = (Node *) (q[10] - 0xC);
    if (lbl_803869F4 != NULL) {
        *(u32 **) (lbl_803869F8 + 4) = (u32 *) dst;
    } else {
        lbl_803869F4 = (u8 *) dst;
    }
    if (count > 0) {
        register s32 n;

        for (n = count >> 2; n != 0; n--) {
                node = dst;
                dst -= 1;
                node->v0 = src[0];
                node->v2 = src[1];
                node->next = dst;
                src += 2;
                node = dst;
                dst -= 1;
                node->v0 = src[0];
                node->v2 = src[1];
                node->next = dst;
                src += 2;
                node = dst;
                dst -= 1;
                node->v0 = src[0];
                node->v2 = src[1];
                node->next = dst;
                src += 2;
                node = dst;
                dst -= 1;
                node->v0 = src[0];
                node->v2 = src[1];
                node->next = dst;
                src += 2;
        }
        for (n = count & 3; n != 0; n--) {
                node = dst;
                dst -= 1;
                node->v0 = src[0];
                node->v2 = src[1];
                node->next = dst;
                src += 2;
        }
    }
    lbl_803869F8 = (u8 *) node;
    q = (u32 *) (base + idx * 4);
    q[10] = (u32) node - 4;
}
