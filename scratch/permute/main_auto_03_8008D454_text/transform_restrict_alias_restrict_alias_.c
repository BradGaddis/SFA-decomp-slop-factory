#include "types.h"

typedef struct {
    u8 pad0[0x260];
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
    u32 w4;
    u32 w5;
    f32 f0;
    f32 f1;
    f32 f2;
    u8 pad1[0xC];
    f32 g0;
    f32 g1;
    f32 g2;
    f32 g3;
} Cfg;

extern s16 lbl_80385EE4[3];
extern u8 lbl_802C0370[];
extern u8 *lbl_80385EEC;

s32 fn_8008D454(s16 * __restrict arg0) {
    s16 *self = arg0;
    self[0] = lbl_80385EE4[0];
    self[1] = lbl_80385EE4[1];
    self[2] = lbl_80385EE4[2];
    return 0;
}

s32 fn_8008D478(u32 *self, f32 *arg1, f32 *arg2) {
    u32 *w = (u32 *) (lbl_802C0370 + 0x260);
    f32 *f = (f32 *) (lbl_802C0370 + 0x278);
    f32 *g = (f32 *) (lbl_802C0370 + 0x290);

    self[0] = w[0];
    self[1] = w[1];
    self[2] = w[2];
    self[3] = w[3];
    self[4] = w[4];
    self[5] = w[5];
    arg1[0] = f[0];
    arg1[1] = f[1];
    arg1[2] = f[2];
    arg2[0] = g[0];
    arg2[1] = g[1];
    arg2[2] = g[2];
    arg2[3] = g[3];
    return 0;
}

void fn_8008D4FC(u32 self, u32 arg1) {
    u8 *p;
    u8 *node;
    s32 i;

    p = lbl_80385EEC;
    if (p == 0) {
        return;
    }
    node = *(u8 **) (p + 0x18);
    arg1 = arg1 & 1;
    for (i = 0; i < *(u16 *) (lbl_80385EEC + 8); i++) {
        if (*(u32 *) (node + 0xC0) == self) {
            *(u8 *) (node + 0x100) = *(u8 *) (node + 0x100) & ~1;
            *(u8 *) (node + 0x100) = *(u8 *) (node + 0x100) | arg1;
        }
        node = *(u8 **) (node + 0x18);
    }
}
