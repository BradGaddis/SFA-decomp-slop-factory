#include "types.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 pad0[0x20 - 0xC];
    f32 f20;
    f32 f24;
    u8 pad1[0x30 - 0x28];
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
} Data;

extern Data lbl_80222060;
extern const f32 lbl_80386D40;

void fn_8016F89C(Data *);

void fn_80017F98(u32 color, f32 a0, f32 a1, f32 a2, f32 a3) {

    s32 r;
    s32 g;
    s32 b;
    s32 a;

    r = ((color >> 16) & 0xFF);
    g = ((color >> 8) & 0xFF);
    b = (color & 0xFF);
    a = (color >> 24);
    lbl_80222060.f0 = a0;
    lbl_80222060.f4 = a1;
    lbl_80222060.f8 = lbl_80386D40;
    lbl_80222060.f20 = a2 - a0;
    lbl_80222060.f24 = a3 - a1;
    lbl_80222060.f30 = r / 255.0f;
    lbl_80222060.f34 = g / 255.0f;
    lbl_80222060.f38 = b / 255.0f;
    lbl_80222060.f3C = a / 255.0f;
    fn_8016F89C(&lbl_80222060);
}
