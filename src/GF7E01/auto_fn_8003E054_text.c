#include "types.h"

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    u8 pad0C[4];
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    s32 f28;
    s32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    s32 f40;
    s32 f44;
} Obj;

extern Obj lbl_802B2AB0;
extern void fn_8016F89C();

extern const f32 lbl_80387520;
extern const f32 lbl_80387524;
extern const f32 lbl_80387528;
extern const f32 lbl_80387534;

void fn_8003E054(u32 color, f32 a, f32 b, f32 c, f32 d) {
    f32 r;
    f32 g;
    f32 bl;
    f32 al;

    r = (f32) (u8) (color >> 24) / lbl_80387534;
    g = (f32) (u8) (color >> 16) / lbl_80387534;
    bl = (f32) (u8) (color >> 8) / lbl_80387534;
    al = (f32) (u8) color / lbl_80387534;

    lbl_802B2AB0.f44 = 0x10000002;
    lbl_802B2AB0.f00 = a;
    lbl_802B2AB0.f04 = b;
    lbl_802B2AB0.f08 = lbl_80387524;
    lbl_802B2AB0.f10 = lbl_80387520;
    lbl_802B2AB0.f14 = lbl_80387520;
    lbl_802B2AB0.f18 = lbl_80387528;
    lbl_802B2AB0.f1C = lbl_80387528;
    lbl_802B2AB0.f20 = c;
    lbl_802B2AB0.f24 = d;
    lbl_802B2AB0.f28 = 0;
    lbl_802B2AB0.f2C = 0;
    lbl_802B2AB0.f30 = r;
    lbl_802B2AB0.f34 = g;
    lbl_802B2AB0.f38 = bl;
    lbl_802B2AB0.f3C = al;
    lbl_802B2AB0.f40 = 0x01020004;
    fn_8016F89C(&lbl_802B2AB0);
}
