#include "types.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct { u32 x, y, z; } UV3;

typedef struct {
    void *owner;
    Vec c;
    Vec b;
    f32 t;
    u8 pad0[4];
    u32 count;
    u16 width;
    u8 mode;
    u8 pad1;
} Blk;

extern u8 lbl_80223CE8[];
extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_870[];
extern const f32 lbl_12_rodata_864[];
extern const f32 lbl_12_rodata_88C[];
extern UV3 lbl_12_rodata_848;
extern const f32 lbl_12_rodata_8B0[];
extern const f32 lbl_12_rodata_860[];
extern void fn_8003CFD0(void *, void *);
extern void fn_801243BC(void *);
extern void fn_80015884(void *, void *, void *);
extern void fn_80025774(void *, void *);
extern void fn_80124060(void *, void *, s32, f32);
extern s32 fn_80091020(s32, f32);
extern void fn_80123D9C(void *, u32, s32, s32);
extern void fn_80121C0C(void *, void *, s32);

void fn_12_13770(u8 *arg0) {
    Blk blk;
    f32 m[9];
    Vec c;
    Vec b;
    UV3 a;
    u16 f;

    if (*(u32 *) (arg0 + 0x168) != *(u32 *) (arg0 + 0x10) ||
        *(u32 *) (arg0 + 0x16C) != *(u32 *) (*(u32 *) (arg0 + 0x10))) {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    fn_801243BC(arg0 + 0xE8);
    *(f32 *) (arg0 + 0x158) = lbl_12_rodata_870[0];
    *(f32 *) (arg0 + 0x15C) = lbl_12_rodata_864[0];
    *(f32 *) (arg0 + 0x160) = lbl_12_rodata_88C[0];
    fn_80015884(arg0 + 0x158, arg0 + 0x158, arg0 + 0x40);
    if (*(s8 *) (*(u32 *) (arg0 + 0x10) + 0xFE) == 1) {
        a = lbl_12_rodata_848;
        fn_80015884(&c, &a, arg0 + 0x40);
        *(f32 *) &a.z += lbl_12_rodata_8B0[0];
        fn_80015884(&b, &a, arg0 + 0x40);
        memset(&blk, 0, 0x2C);
        blk.owner = arg0;
        blk.c.x = c.x;
        blk.c.y = c.y;
        blk.c.z = c.z;
        blk.b.x = b.x;
        blk.b.y = b.y;
        blk.b.z = b.z;
        blk.t = lbl_12_rodata_860[0];
        blk.count = 0x20;
        blk.width = 0x40;
        blk.mode = 5;
        fn_80025774(&blk, m);
    }
    fn_80124060(arg0, arg0 + 0x70, 0x40, *(f32 *) (lbl_80223CE8 + 0x10D8));
    f = *(u16 *) (arg0 + 0x100);
    if (!(f & 0x4000)) {
        return;
    }
    if (f & 0x2000) {
        if (*(s32 *) (arg0 + 0x164) >= 0) {
            fn_80091020(*(s32 *) (arg0 + 0x164), lbl_12_rodata_870[0]);
            *(s32 *) (arg0 + 0x164) = -1;
        }
        fn_80123D9C(arg0 + 0x70, *(u32 *) (arg0 + 0xA8), 0x46, 0x222);
        fn_80121C0C(arg0 + 0x70, arg0 + 0x110, 1);
        *(u16 *) (arg0 + 0x100) &= ~0x2000;
    } else {
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}
