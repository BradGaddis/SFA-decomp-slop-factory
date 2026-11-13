#include "types.h"

extern u8 lbl_802B2900[];
extern f32 lbl_11_rodata_B40;
extern const f32 lbl_11_rodata_B44;
extern const f32 lbl_11_rodata_B48;
extern const f32 lbl_11_rodata_B4C;
extern u32 lbl_11_rodata_B28[];
extern u32 lbl_11_rodata_B34[];
extern f32 lbl_80385B08;

extern void fn_11_109FC(void);
extern void fn_11_3BF48(void);
extern u8 *fn_8003D1D4(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_8002010C(u8 *arg0, s32 arg1, s32 arg2);
extern void fn_800D335C(void *arg0, s32 arg1, u8 *arg2, s32 arg3, void *arg4,
                         s32 arg5, s32 arg6, s32 arg7, f32 arg8);
extern void fn_800D2EF8(void *arg0, void *arg1);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u32 a;
    u32 b;
} Pair;

typedef struct {
    u8   pad000[0x20];
    u32  f20;
    u8   pad024[0x5C];
    f32  f80;
    f32  f84;
    f32  f88;
    u8   pad08C[0x20];
    u8   fAC;
    u8   pad0AD[0x1B];
    u16  fC8;
    u8   pad0CA[0x36];
    s32  f100;
    f32  f104;
    s32  f108;
    u8   pad10C[0x18];
    f32  f124;
    u8   pad128[0x28];
    u32  f150;
    u32  f154;
} Obj;

u32 fn_11_107E8(s32 arg0, Vec3 * __restrict arg1, s32 arg2, s32 arg3) {
    Vec3 *self = arg1;
    Obj *o;

    o = (Obj *)fn_8003D1D4(lbl_802B2900, arg0, -1, 0x160);
    if (o != NULL) {
        o->f100 = arg2;
        fn_8002010C((u8 *)o, 4, 0x1B);
        o->fAC = 2;
        o->fC8 = (u16)(o->fC8 | 0xC000);
        *(u16 *)((u8 *)o + 0xF4) = 0x6E;
        *(u32 *)((u8 *)o + 0xA8) = 0x690;
        o->f20 = (u32)&fn_11_109FC;
        *(u32 *)((u8 *)o + 0xC4) = (u32)&fn_11_3BF48;
        o->f80 = self->x;
        o->f84 = self->y;
        o->f88 = self->z;
        o->f124 = lbl_11_rodata_B40 * (lbl_11_rodata_B44 * lbl_80385B08);
        o->f104 = lbl_11_rodata_B48;
        o->f108 = arg3;
        if (o->f108 >= 0) {
            u32 v[3];
            Pair out;
            Pair p;
            v[0] = lbl_11_rodata_B28[0];
            v[1] = lbl_11_rodata_B28[1];
            v[2] = lbl_11_rodata_B28[2];
            fn_800D335C(&out, 0, (u8 *)o, 0xAB, v, 0, 0, 1, lbl_11_rodata_B4C);
            o->f150 = out.a;
            o->f154 = out.b;
            p.a = o->f150;
            p.b = o->f154;
            fn_800D2EF8(&p, (u8 *)o + 0x40);
        } else {
            u32 v[3];
            Pair out;
            Pair p;
            v[0] = *lbl_11_rodata_B34;
            v[1] = lbl_11_rodata_B34[1];
            v[2] = lbl_11_rodata_B34[2];
            fn_800D335C(&out, 0, (u8 *)o, 0xAC, v, 0, 0, 1, lbl_11_rodata_B4C);
            o->f150 = out.a;
            o->f154 = out.b;
            p.a = o->f150;
            p.b = o->f154;
            fn_800D2EF8(&p, (u8 *)o + 0x40);
        }
    }
    return (u32)o;
}
