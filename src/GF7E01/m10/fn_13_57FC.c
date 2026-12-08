#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s16 a;
    s16 b;
    u16 c;
} Ang;

extern f32 lbl_80385AA8[];
extern f32 lbl_80385B08;
extern f32 lbl_13_rodata_6A0;
extern f32 lbl_13_rodata_6E4;
extern f32 lbl_13_rodata_6E8;
extern f64 lbl_13_rodata_6F0;
extern f64 lbl_13_rodata_6F8;
extern f32 lbl_13_rodata_700;
extern f32 lbl_13_rodata_704;
extern Vec3 lbl_13_rodata_534;
extern Vec3 lbl_13_rodata_540;
extern Ang lbl_13_rodata_54C;
extern u8 lbl_80386170[];
extern u8 lbl_802B2900[];

typedef union {
    f32 f;
    s32 i;
} F32Bits;

typedef struct {
    void *p0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 pad14[0xC];
    u8 b20;
    u8 pad21[3];
    s32 f24;
    s16 f28;
    u8 b2A;
    u8 pad2B[1];
} Args;

typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    f32 z;
    u8 pad8C[0x222 - 0x8C];
    s8 flag222;
} Obj;

typedef struct {
    u8 pad0[0x38];
    u32 *p38;
    u32 v3C;
    f32 f40;
    s16 idx44;
    u8 pad46[6];
    f32 *arr4C;
} Self;

typedef struct {
    u32 *p;
    u32 id;
} Weak;

extern Weak lbl_13_bss_450;

extern s32 memset(void *, s32, u32);
extern s32 fn_80025494(void *, f32);
extern u32 fn_8015F1BC(f32, f32);
extern u32 fn_800D335C(void *, u8 *, s32, s32, void *, void *, s32, s32, f32);
extern s32 fn_800D1680(void *, s32, f32);
extern s32 fn_8003CFD0(u8 *, Self *);

void fn_13_57FC(Self *arg0) {
    Args args;
    Vec3 pos;
    Vec3 dir;
    Ang ang;
    u64 sp14;
    u64 spC;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f31;
    f32 var_f2;
    f64 temp_f1_5;
    f64 temp_f1_6;
    f64 temp_f1_7;
    s32 var_r0;
    F32Bits bits;
    Obj *var_r30;
    Obj *var_r31;

    arg0->f40 += lbl_80385B08;
    var_r31 = (Obj *) arg0->p38;
    if (var_r31 != NULL && *((u32 *) var_r31) == arg0->v3C) {
    } else {
        var_r31 = NULL;
    }
    if (var_r31 == NULL) {
        goto block_31;
    }
    if (var_r31->flag222 != 0) {
        goto block_31;
    }
    if (!(arg0->arr4C[arg0->idx44] <= arg0->f40)) {
        goto block_32;
    }
    var_r30 = (Obj *) lbl_13_bss_450.p;
    if (var_r30 != NULL && *((u32 *) var_r30) == lbl_13_bss_450.id) {
    } else {
        var_r30 = NULL;
    }
    if (var_r30 == NULL) {
        goto block_31;
    }
    memset(&args, 0, 0x2C);
    args.f24 = 0x20;
    args.p0 = var_r31;
    args.b20 = 1;
    args.f4 = var_r30->x;
    args.f8 = var_r30->y;
    args.fC = var_r30->z;
    args.f10 = lbl_13_rodata_6E4;
    args.f28 = 0x80;
    args.b2A = 5;
    fn_80025494(&args, args.fC);
    pos = lbl_13_rodata_534;
    dir = lbl_13_rodata_540;
    temp_f3 = var_r30->x;
    pos.x = (lbl_13_rodata_6E8 * (var_r31->x - temp_f3)) + temp_f3;
    dir.x = temp_f3 - pos.x;
    temp_f5 = var_r30->y;
    temp_f2 = dir.x * dir.x;
    temp_f1 = (lbl_13_rodata_6E8 * (var_r31->y - temp_f5)) + temp_f5;
    pos.y = temp_f1;
    dir.y = temp_f5 - temp_f1;
    temp_f5 = var_r30->z;
    temp_f3 = var_r31->z;
    ang = lbl_13_rodata_54C;
    temp_f1 = (lbl_13_rodata_6E8 * (temp_f3 - temp_f5)) + temp_f5;
    temp_f31 = temp_f5 - temp_f1;
    pos.z = temp_f1;
    dir.z = temp_f31;
    temp_f1 = temp_f31 * temp_f31;
    var_f2 = temp_f2 + temp_f1;
    if (var_f2 > lbl_13_rodata_6A0) {
        temp_f1_5 = __frsqrte(var_f2);
        temp_f1_6 = lbl_13_rodata_6F0 * temp_f1_5 * -(((f64) var_f2 * (temp_f1_5 * temp_f1_5)) - lbl_13_rodata_6F8);
        temp_f1_7 = lbl_13_rodata_6F0 * temp_f1_6 * -(((f64) var_f2 * (temp_f1_6 * temp_f1_6)) - lbl_13_rodata_6F8);
        var_f2 = (f32) ((f64) var_f2 * (lbl_13_rodata_6F0 * temp_f1_7 * -(((f64) var_f2 * (temp_f1_7 * temp_f1_7)) - lbl_13_rodata_6F8)));
    } else if (var_f2 < lbl_13_rodata_6A0) {
        var_f2 = lbl_80385AA8[0];
    } else {
        bits.f = var_f2;
        switch (bits.i & 0x7F800000) {
        case 0x7F800000:
            if (bits.i & 0x7FFFFF) {
                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
            break;
        case 0x0:
            if (bits.i & 0x7FFFFF) {
                var_r0 = 5;
            } else {
                var_r0 = 3;
            }
            break;
        default:
            var_r0 = 4;
            break;
        }
        if (var_r0 == 1) {
            var_f2 = lbl_80385AA8[0];
        }
    }
    ang.a = -fn_8015F1BC(-dir.y, var_f2);
    ang.b = fn_8015F1BC(-dir.x, -temp_f31);
    fn_800D335C(&sp14, lbl_80386170, 0, 0x140, &pos.x, &ang, 4, 1, lbl_13_rodata_700);
    *(u32 *) &spC = *(u32 *) &lbl_80386170[0];
    *((u32 *) &spC + 1) = *(u32 *) &lbl_80386170[4];
    fn_800D1680(&spC, -1, lbl_13_rodata_704);
    arg0->idx44 = arg0->idx44 + 1;
    if (arg0->idx44 >= *((s16 *) ((u8 *) arg0->arr4C + 0x10))) {
        goto block_31;
    }
    return;
block_31:
    fn_8003CFD0(lbl_802B2900, arg0);
block_32:
    return;
}