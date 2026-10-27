#include "types.h"

typedef struct Sub Sub;
typedef struct Obj Obj;

struct Sub {
    u8 pad00[0x14];
    f32 f14;
    f32 f18;
    u8 pad1C[0x10];
    s32 i2C;
    s32 i30;
    s32 i34;
    s32 i38;
    s32 i3C;
    s32 i40;
    s32 i44;
    s32 i48;
    s32 i4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    s16 s64;
    u8 pad66[2];
    f32 f68;
    f32 f6C;
    s8 b70;
    s8 b71;
    s8 b72;
    u8 pad73[0x11];
    s32 i84;
    u8 pad88[4];
    f32 f8C;
};

struct Obj {
    u8 pad00[0x80];
    f32 f80;
    f32 f84;
    f32 f88;
    u8 pad8C[0x110 - 0x8C];
    f32 f110;
    u8 pad114[0x338 - 0x114];
    Sub *sub;
};

extern Obj *fn_800554C8(u32, s32, u32, u32);
extern void fn_80020BC4(void *, f32);
extern f32 fn_8003C92C(f32, f32);
__declspec(section ".data") extern s16 lbl_80227B58[];
extern const f32 lbl_803879D0;
extern const f32 lbl_803879D4;
extern const f32 lbl_803879E4;
extern const f32 lbl_803879E8;
extern const f32 lbl_803879EC;

Obj *fn_800550A0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1) {
    Obj *obj;
    Sub *sub;
    Sub *base;
    f32 t;

    obj = NULL;
    if (lbl_80227B58[arg2] >= 0) {
        obj = fn_800554C8(arg0, 4, arg1, arg2);
        if (obj != NULL) {
            base = obj->sub;
            sub = (Sub *)((u8 *)base + 0xF0);
            obj->f80 = ((f32 *)arg3)[0];
            obj->f84 = ((f32 *)arg3)[1];
            t = ((f32 *)arg3)[2];
            obj->f88 = t;
            obj->f110 = lbl_803879E4;
            fn_80020BC4(sub, t);
            sub->f14 = lbl_803879D0;
            sub->f18 = lbl_803879D4;
            sub->i2C = 0x3000;
            sub->i30 = 0x400;
            sub->i34 = 0x10;
            sub->i38 = 0x2000;
            sub->i3C = -0x2000;
            sub->f50 = ((f32 *)arg3)[0];
            sub->f54 = ((f32 *)arg3)[1];
            sub->f58 = ((f32 *)arg3)[2];
            sub->f5C = farg0;
            sub->f60 = farg1;
            sub->s64 = 3;
            sub->f68 = fn_8003C92C(lbl_803879E8, lbl_803879EC);
            sub->f6C = fn_8003C92C(lbl_803879E8, lbl_803879EC);
            sub->b70 = 1;
            sub->b71 = 0;
            sub->b72 = 0;
            sub->i84 = 0;
            sub->f8C = lbl_803879E4;
        }
    }
    return obj;
}
