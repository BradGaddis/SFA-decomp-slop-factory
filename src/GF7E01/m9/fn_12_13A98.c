#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_864[];
extern const f32 lbl_12_rodata_8B4[];
extern const f32 lbl_12_rodata_890[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8003CFD0(u8 *, void *);
extern void fn_8001F4C0(void *, s32);
extern u32 fn_80123238(void *, u8 *);
extern void fn_80123034(void);
extern void fn_801239BC(void);
extern void fn_12_13C08(void);
extern void fn_12_13C50(void);
extern void fn_12_141C4(void);

u32 fn_12_13A98(u32 arg0, u8 *arg1) {
    u32 p = (u32) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x200);

    if (p != 0) {
        u8 v;
        f32 n;

        fn_8002010C((void *) p, 4, 0x85);
        *(u16 *) (p + 0xC8) = 0x8100;
        *(u32 *) (p + 0xC4) = (u32) fn_801239BC;
        *(u32 *) (p + 0x20) = (u32) fn_12_13C50;
        *(u32 *) (p + 0x28) = (u32) fn_12_13C08;
        *(u32 *) (p + 0x2C) = (u32) fn_80123034;
        if (fn_80123238((void *) p, arg1) != 0) {
            *(u32 *) (p + 0xA8) = 0x3C9;
            fn_8001F4C0((void *) p, 0xC8);
            v = *(u8 *) (arg1 + 0x32);
            *(s16 *) (p + 0xE4) = v ? v : 1;
            if (*(u8 *) (arg1 + 0x33) != 0) {
                n = lbl_12_rodata_864[0] * (f32) * (u8 *) (arg1 + 0x33);
            } else {
                n = lbl_12_rodata_8B4[0];
            }
            *(f32 *) (p + 0x1F0) = n;
            {
                u32 b = (0xF - (*(u8 *) (arg1 + 0x31) & 0xF)) == 0;
                *(s8 *) (p + 0x1F9) = b;
            }
            *(u32 *) (p + 0x1F4) = 0xFFFFFFFF;
            *(u32 *) (p + 0x1D8) = (u32) fn_12_141C4;
            *(u16 *) (p + 0x100) |= 0x100;
        } else {
            fn_8003CFD0(lbl_802B2900, (void *) p);
        }
    }
    return p;
}
