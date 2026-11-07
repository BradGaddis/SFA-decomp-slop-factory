#define fn_800F61B8__FPv fn_800F61B8
#include "types.h"

extern "C" {

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s32 x, y;
} IVec2;

typedef struct {
    IVec2 p;
    s32 z;
} IVec3;

typedef struct {
    u8 pad0[0x08];
    u32 f08;
    u32 f0C;
    u8 pad1[0x14 - 0x10];
    u8 f14;
    u8 f15;
    u8 f16;
    u8 pad2[0x24 - 0x17];
    f32 f24;
    f32 f28;
    f32 f2C;
    s16 f30;
    s16 f32v;
    s16 f34;
    f32 f38;
    f32 f3C;
    s16 f40;
    s16 f42;
    s16 f44;
    f32 f48;
    f32 f4C;
    u8 pad3[0x58 - 0x50];
    u32 f58;
    u8 pad4[0x64 - 0x5C];
    u32 f64;
    u32 f68;
    u32 f6C;
    u8 pad5[0x78 - 0x70];
    u32 f78;
    u32 f7C;
} Cfg;

typedef struct {
    Vec3 pos;
    u8 pad0[0x30 - 0x0C];
    s16 f30;
    s16 f32v;
    s16 f34;
    u8 pad1[0x50 - 0x36];
} Rec;

typedef struct {
    u8 pad0[0x40];
    u8 f40[0x40];
    Vec3 f80;
    u8 pad1a[0x90 - 0x8C];
    IVec3 f90;
    u8 pad1[0xE0 - 0x9C];
    Cfg *fE0;
    Rec *fE4;
    u8 pad2[0xF0 - 0xE8];
    u8 f0F0[0x40];
    s32 f130;
    s32 f134;
    u8 pad4[0x140 - 0x138];
    Vec3 f140;
    u8 pad4b[0x150 - 0x14C];
    Vec3 f150;
    u8 pad4c[0x160 - 0x15C];
    u8 f160[0x0C];
    f32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    f32 f17C;
    u8 f180;
    u8 f181;
    u8 f182;
    u8 pad5[0x184 - 0x183];
    f32 f184;
    f32 f188;
    f32 f18C;
    s32 f190;
    s32 f194;
    s32 f198;
    u8 pad6[0x1A0 - 0x19C];
    s32 f1A0;
    s32 f1A4;
    s32 f1A8;
    s32 f1AC;
    s32 f1B0;
    s32 f1B4;
    s32 f1B8;
    f32 f1BC;
    s32 f1C0;
    s32 f1C4;
    s32 f1C8;
    s32 f1CC;
    f32 f1D0;
    f32 f1D4;
    s32 f1D8;
    s32 f1DC;
    s32 f1E0;
    u8 pad7[0x230 - 0x1E4];
    u16 f230;
    u16 f232;
    u16 f234;
} Obj;

extern "C" u32 lbl_8025B7E0[];
extern "C" u32 lbl_8025B84C[];
extern "C" u8 lbl_802A2B60[];
extern "C" u32 lbl_80385700[2];
extern "C" s32 lbl_80385AF4;
extern "C" const f32 lbl_80385AF8;
extern "C" const f32 lbl_80389B70;
extern "C" const f32 lbl_80389B74;
extern "C" const f32 lbl_80389B78;
extern "C" const f32 lbl_80389B7C;
extern "C" const f32 lbl_80389B80;

void fn_800159AC(void *, void *);
void fn_8015D1C4(void *);
void fn_8015D840(f32, f32, f32);
void fn_800FB840(IVec3 *);
void fn_8015D25C(void *);
void fn_80067D2C(s32, void *, s32, void *, s32);
void fn_8015E8A8(void *, void *, void *);
f32 fn_8015ECE4(void *);
u16 fn_800911D4(s32, void *, s32, s32, f32, f32);

}

void fn_800F61B8(void *oo) {
    Obj *o = (Obj *)oo;
    f32 acc;
    IVec3 v;

    acc = lbl_80389B70;
    o->f16C = o->fE0->f38;
    o->f1C4 = 1;
    o->f1C0 = 2;
    o->f1BC = lbl_80389B74;
    o->f130 = o->fE0->f08 - 1;
    o->f180 = o->fE0->f14;
    o->f181 = o->fE0->f15;
    o->f232 = 1;
    o->f234 = 0;
    o->f1D0 = o->fE0->f48;
    o->f1D4 = o->fE0->f4C;
    o->f182 = o->fE0->f16;
    o->f184 = o->fE0->f24;
    o->f188 = o->fE0->f28;
    o->f18C = o->fE0->f2C;
    o->f190 = o->fE0->f40;
    o->f194 = o->fE0->f42;
    o->f198 = o->fE0->f44;
    o->f1A0 = o->fE0->f30 * 0x3C / lbl_80385AF4;
    o->f1A4 = o->fE0->f32v * 0x3C / lbl_80385AF4;
    o->f1A8 = o->fE0->f34 * 0x3C / lbl_80385AF4;
    o->f17C = o->fE0->f3C;
    o->f134 = o->fE0->f0C;
    o->f1AC = 0;
    if (o->f134 >= o->f130) {
        o->f134 = 0;
    }

    if (lbl_802A2B60[0x153] == 4) {
        o->f1D8 = lbl_8025B7E0[o->fE0->f6C];
        o->f1DC = lbl_8025B84C[o->fE0->f78];
        o->f1E0 = lbl_80385700[o->fE0->f7C];
    } else {
        o->f1D8 = lbl_8025B7E0[o->fE0->f58];
        o->f1DC = lbl_8025B84C[o->fE0->f64];
        o->f1E0 = lbl_80385700[o->fE0->f68];
    }

    o->f140.x = o->fE4[o->f134].pos.x;
    o->f140.y = o->fE4[o->f134].pos.y;
    o->f140.z = o->fE4[o->f134].pos.z;
    o->f80.x = o->f140.x;
    o->f80.y = o->f140.y;
    o->f80.z = o->f140.z;
    if (o->f134 + 1 < o->f130) {
        o->f150.x = o->fE4[o->f134 + 1].pos.x;
        o->f150.y = o->fE4[o->f134 + 1].pos.y;
        o->f150.z = o->fE4[o->f134 + 1].pos.z;
    } else {
        o->f150.x = o->fE4[0].pos.x;
        o->f150.y = o->fE4[0].pos.y;
        o->f150.z = o->fE4[0].pos.z;
    }
    o->f1B0 = o->fE0->f40;
    o->f1B4 = o->fE0->f42;
    o->f1B8 = o->fE0->f44;
    o->f90.p.x = o->f1B0;
    o->f90.p.y = o->f1B4;
    o->f90.z = o->f1B8;
    o->f170 = o->fE4[o->f134].f30;
    o->f174 = o->fE4[o->f134].f32v;
    {
        Rec *r = o->fE4 + o->f134;
        o->f178 = r->f34;
        fn_8015D1C4(r);
    }
    fn_8015D840(o->f80.x, o->f80.y, o->f80.z);
    v = o->f90;
    fn_800FB840(&v);
    fn_8015D25C(o->f40);
    if (o->f1DC != 0) {
        fn_800159AC(o->f0F0, o->f40);
        fn_80067D2C(o->f1DC, o, 0, o->f0F0, 0x17FF);
    }
    fn_8015E8A8(o->f160, &o->f150, &o->f140);
    acc = acc + fn_8015ECE4(o->f160);
    o->f1C8 = (s32)(acc / (lbl_80389B78 * o->f16C / lbl_80389B7C / lbl_80385AF8));
    o->f1CC = 0;
    o->f230 = fn_800911D4(0x7D, &o->f80, 0, 0, lbl_80389B80, lbl_80389B70);
}
