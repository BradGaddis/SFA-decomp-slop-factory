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

s32 fn_8008D454(s16 *arg0) {
    arg0[0] = lbl_80385EE4[0];
    arg0[1] = lbl_80385EE4[1];
    arg0[2] = lbl_80385EE4[2];
    return 0;
}

s32 fn_8008D478(u32 *arg0, f32 *arg1, f32 *arg2) {
    u8 *b = lbl_802C0370;

    arg0[0] = *(u32 *) (b + 0x260);
    arg0[1] = *(u32 *) (b + 0x264);
    arg0[2] = *(u32 *) (b + 0x268);
    arg0[3] = *(u32 *) (b + 0x26C);
    arg0[4] = *(u32 *) (b + 0x270);
    arg0[5] = *(u32 *) (b + 0x274);
    arg1[0] = *(f32 *) (b + 0x278);
    arg1[1] = *(f32 *) (b + 0x27C);
    arg1[2] = *(f32 *) (b + 0x280);
    arg2[0] = *(f32 *) (b + 0x290);
    arg2[1] = *(f32 *) (b + 0x294);
    arg2[2] = *(f32 *) (b + 0x298);
    arg2[3] = *(f32 *) (b + 0x29C);
    return 0;
}

void fn_8008D4FC(u32 arg0, u32 arg1) {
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
        if (*(u32 *) (node + 0xC0) == arg0) {
            *(u8 *) (node + 0x100) = *(u8 *) (node + 0x100) & ~1;
            *(u8 *) (node + 0x100) = *(u8 *) (node + 0x100) | arg1;
        }
        node = *(u8 **) (node + 0x18);
    }
}
