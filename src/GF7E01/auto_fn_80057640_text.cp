#include "types.h"

extern "C" {

extern u8 lbl_802B2900[];
extern f32 lbl_802991A0[];
extern s32 lbl_80385AF4;

extern void *fn_8003D1D4(void *heap, void *owner, s32 id, u32 size);
extern void fn_80057844();
extern void fn_80057CBC();

struct Node {
    u8 pad000[0x06];
    u16 flags;          // 0x06
    u8 pad008[0x24];
    void (*fn2C)();     // 0x2C
    u8 pad030[0x10];
    f32 f40;            // 0x40
    f32 f44;
    f32 f48;
    u8 pad04C[4];
    f32 f50;            // 0x50
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    u32 f68;            // 0x68
    u32 f6C;
    f32 f70;            // 0x70
    f32 f74;
    f32 f78;
    f32 f7C;
    u32 f80;            // 0x80
    u32 f84;            // 0x84
};

struct Owner {
    u8 pad00[0x20];
    void (*fn20)();     // 0x20
};

void fn_80057640(Owner *own) {
    Node *n;
    s32 i;

    own = (Owner *)fn_8003D1D4(lbl_802B2900, own, -1, 0x400);
    if (own == 0) {
        return;
    }
    own->fn20 = fn_80057844;
    for (i = 0; i < 0x1C; i++) {
        n = (Node *)fn_8003D1D4(lbl_802B2900, own, -1, 0x400);
        if (n != 0) {
            n->fn2C = fn_80057CBC;
            n->flags |= 1;
            n->f84 = 0x1000090B;
            n->f40 = 0.0f;
            n->f44 = 16.0f * i;
            n->f48 = 10.0f;
            n->f50 = 0.0f;
            n->f54 = 0.0f;
            n->f58 = 640.0f;
            n->f5C = 16.0f;
            n->f60 = 1.0f;
            n->f64 = 1.0f;
            n->f68 = 0;
            n->f6C = 0;
            n->f70 = 0.0f;
            n->f74 = 0.0f;
            n->f78 = 1.0f;
            n->f7C = 1.0f;
            n->f80 = 0x01000004;
        }
    }
    n = (Node *)fn_8003D1D4(lbl_802B2900, own, -1, 0x400);
    if (n != 0) {
        n->fn2C = fn_80057CBC;
        n->flags |= 1;
        n->f84 = 0x1000090D;
        n->f40 = 0.0f;
        n->f44 = 320.0f;
        n->f48 = 9.0f;
        n->f50 = 0.0f;
        n->f54 = 0.0f;
        n->f58 = 640.0f;
        n->f5C = 96.0f;
        n->f60 = 1.0f;
        n->f64 = 1.0f;
        n->f68 = 0;
        n->f6C = 0;
        n->f70 = 1.0f;
        n->f74 = 1.0f;
        n->f78 = 1.0f;
        n->f7C = 1.0f;
        n->f80 = 0x01000004;
    }
    lbl_802991A0[2] = 0.0f;
    lbl_802991A0[1] = 0.0f;
    lbl_802991A0[0] = 0.0f;
    lbl_80385AF4 = 0x3C;
}

}
