#include "types.h"

typedef struct Node {
    u32 v0;
    struct Node *next;
    u32 v1;
} Node;

typedef struct {
    u8 pad[0x28];
    u32 *arr[2];
} Base;

extern Base lbl_802FB050;
extern s32 lbl_80386920;

u32 *fn_80175658(u32 *src, u32 count) {
    s32 idx;
    Node *p;
    Base *b;
    Node *node;
    Node *end;
    s32 i;

    idx = lbl_80386920;
    b = &lbl_802FB050;
    p = (Node *)b->arr[idx];
    end = (Node *)((u8 *)p - 0xc);
    p = end;
    for (i = (s32) count; i > 0; i--) {
        node = p;
        p = (Node *)((u8 *)p - 0xc);
        node->v0 = src[0];
        node->v1 = src[1];
        node->next = p;
        src += 2;
    }
    *(u32 *)((u8 *)node - 4) = (u32)end;
    b->arr[idx] = (u32 *)((u8 *)node - 4);
    return (u32 *)((u8 *)node - 4);
}
