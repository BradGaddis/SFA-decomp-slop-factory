#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_744[];
extern const f32 lbl_12_rodata_748[];
extern const f32 lbl_12_rodata_74C[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8001F4C0(void *, s32);
extern u32 fn_80123238(void *, u32);
extern void fn_8003CFD0(void *, void *);
extern void fn_801239BC(void);
extern void fn_80123034(void);
extern void fn_12_F560(void);
extern void fn_12_F4C4(void);
extern void fn_12_103F0(void);
extern void fn_12_1054C(void *);

u32 fn_12_F328(u32 arg0, u32 arg1) {
    u32 p = (u32) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x2F0);
    f32 n;
    f32 v;

    if (p != 0) {
        u8 b;

        fn_8002010C((void *) p, 4, 0x84);
        *(u16 *) (p + 0xC8) = 0x100;
        *(u32 *) (p + 0xC4) = (u32) fn_801239BC;
        *(u32 *) (p + 0x20) = (u32) fn_12_F560;
        *(u32 *) (p + 0x2C) = (u32) fn_80123034;
        *(u32 *) (p + 0x28) = (u32) fn_12_F4C4;
        if (fn_80123238((void *) p, arg1) != 0) {
            *(u32 *) (p + 0xA8) = 0x683;
            fn_8001F4C0((void *) p, 0x3C);
            b = *(u8 *) (arg1 + 0x32);
            *(s16 *) (p + 0xE4) = b ? b : 1;
            *(u32 *) (p + 0x1D8) = (u32) fn_12_103F0;
            *(u32 *) (p + 0x2E4) = (s32) * (s16 *) (arg1 + 0x2C);
            *(u32 *) (p + 0x2E8) = arg0;
            *(u32 *) (p + 0x2EC) = *(u32 *) arg0;
            if (*(u8 *) (arg1 + 0x33) != 0) {
                n = lbl_12_rodata_744[0] * (f32) * (u8 *) (arg1 + 0x33);
            } else {
                n = lbl_12_rodata_748[0];
            }
            *(f32 *) (p + 0x1FC) = n;
            *(f32 *) (p + 0x1F0) = *(f32 *) (p + 0x110);
            *(f32 *) (p + 0x1F4) = *(f32 *) (p + 0x114);
            v = *(f32 *) (p + 0x118);
            *(f32 *) (p + 0x1F8) = v;
            *(u32 *) (p + 0x204) = 0xFFFFFFFF;
            *(s8 *) (p + 0x203) = -1;
            *(u8 *) (p + 0x200) = 0;
            *(f32 *) (p + 0x208) = lbl_12_rodata_74C[0];
            fn_12_1054C((void *) p);
        } else {
            fn_8003CFD0(lbl_802B2900, (void *) p);
        }
    }
    return p;
}
