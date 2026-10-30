#include "types.h"

typedef struct {
    u32 x, y, z;
} Vec3;

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_568[];
extern const f32 lbl_12_rodata_588[];
extern const f32 lbl_12_rodata_590[];
extern const f32 lbl_12_rodata_594[];
extern const f32 lbl_12_rodata_5AC[];
extern Vec3 lbl_12_rodata_50C[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8003CFD0(void *, void *);
extern void fn_8001F4C0(void *, s32);
extern u32 fn_80123238(void *, void *);
extern void fn_80123C54(void *, void *, Vec3, s32, s32, f32);
extern void fn_80123D10(void *);
extern void fn_80123034(void);
extern void fn_801239BC(void);
extern void fn_12_BED0(void);
extern void fn_12_BFCC(void);

u8 *fn_12_BD1C(s32 arg0, u8 *arg1) {
    u8 *p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x200);

    if (p != 0) {
        Vec3 mv;

        fn_8002010C(p, 4, 0x5F);
        *(u16 *) (p + 0xC8) = 0xC100;
        *(void **) (p + 0xC4) = (void *) fn_801239BC;
        *(void **) (p + 0x20) = (void *) fn_12_BED0;
        *(void **) (p + 0x2C) = (void *) fn_80123034;
        if (fn_80123238(p, arg1) != 0) {
            u8 v;
            f32 n;

            *(u32 *) (p + 0xA8) = 0x5EE;
            fn_8001F4C0(p, 0x3C);
            v = *(u8 *) (arg1 + 0x32);
            *(s16 *) (p + 0xE4) = v ? v : 1;
            if (*(u8 *) (arg1 + 0x33) != 0) {
                n = lbl_12_rodata_568[0] * (f32) * (u8 *) (arg1 + 0x33);
            } else {
                n = lbl_12_rodata_588[0];
            }
            *(f32 *) (p + 0x180) = n;
            *(s16 *) (p + 0x1C4) = 0x32;
            *(f32 *) (p + 0x1CC) = lbl_12_rodata_5AC[0];
            *(f32 *) (p + 0x1D0) = lbl_12_rodata_590[0];
            *(u8 *) (p + 0x1C6) = 2;
            *(u8 *) (p + 0x1C7) = 2;
            *(void **) (p + 0x1D8) = (void *) fn_12_BFCC;
            mv = lbl_12_rodata_50C[0];
            fn_80123C54(p, p + 0x40, mv, 0, 0, lbl_12_rodata_594[0]);
            fn_80123D10(p);
        } else {
            fn_8003CFD0(lbl_802B2900, p);
        }
    }
    return p;
}
