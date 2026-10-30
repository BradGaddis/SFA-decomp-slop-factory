#include "types.h"

typedef struct {
    u32 x, y, z;
} Vec3;

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_39C[];
extern const f32 lbl_12_rodata_3B4[];
extern const f32 lbl_12_rodata_3B8[];
extern const f32 lbl_12_rodata_3D0[];
extern const f32 lbl_12_rodata_3FC[];
extern const f32 lbl_12_rodata_46C[];
extern Vec3 lbl_12_rodata_354[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8003CFD0(void *, void *);
extern void fn_8001F4C0(void *, s32);
extern u32 fn_80123238(void *, void *);
extern void fn_80123C54(void *, void *, Vec3, s32, s32, f32);
extern void fn_80123034(void);
extern void fn_801239BC(void);
extern void fn_12_A350(void);
extern void fn_12_A7B0(void);

u8 *fn_12_A188(s32 arg0, u8 *arg1) {
    u8 *p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x200);

    if (p != 0) {
        Vec3 mv;

        fn_8002010C(p, 4, 0x73);
        *(u16 *) (p + 0xC8) = 0xC100;
        *(void **) (p + 0xC4) = (void *) fn_801239BC;
        *(void **) (p + 0x20) = (void *) fn_12_A350;
        *(void **) (p + 0x2C) = (void *) fn_80123034;
        if (fn_80123238(p, arg1) != 0) {
            u8 v;
            f32 n;

            *(u32 *) (p + 0xA8) = 0x573;
            fn_8001F4C0(p, 0x3C);
            v = *(u8 *) (arg1 + 0x32);
            *(s16 *) (p + 0xE4) = v ? v : 1;
            if (*(u8 *) (arg1 + 0x33) != 0) {
                n = lbl_12_rodata_39C[0] * (f32) * (u8 *) (arg1 + 0x33);
            } else {
                n = lbl_12_rodata_46C[0];
            }
            *(f32 *) (p + 0x180) = n;
            *(f32 *) (p + 0x1F0) = n;
            if ((*(u8 *) (arg1 + 0x31) & 0xF) == 0) {
                *(s16 *) (p + 0x1C4) = 0x3A;
                *(f32 *) (p + 0x1CC) = lbl_12_rodata_3D0[0];
            } else {
                *(s16 *) (p + 0x1C4) = 0x3C;
                *(f32 *) (p + 0x1CC) = lbl_12_rodata_3FC[0];
                *(s16 *) (p + 0x1F8) = 1;
            }
            *(f32 *) (p + 0x1D0) = lbl_12_rodata_3B4[0];
            *(void **) (p + 0x1D8) = (void *) fn_12_A7B0;
            mv = lbl_12_rodata_354[0];
            fn_80123C54(p, p + 0x40, mv, 0, 1, lbl_12_rodata_3B8[0]);
        } else {
            fn_8003CFD0(lbl_802B2900, p);
        }
    }
    return p;
}
