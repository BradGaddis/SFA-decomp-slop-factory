#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_870[];
extern const f32 lbl_12_data_5E0[][2];
extern u8 lbl_12_data_5F8[];
extern const u8 lbl_802A2B50[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8001F4C0(void *, s32);
extern void fn_8003CFD0(u8 *, void *);
extern void fn_80067A14(s32);
extern s32 fn_80067D2C(u32, void *, s32, void *, u32);
extern u32 fn_80123238(void *, void *);
extern void fn_12_134A8(void *, f32 *, const u8 *);
extern void fn_12_13348(void);
extern void fn_80123034(void);

u32 fn_12_13190(u32 arg0, u8 *arg1) {
    u32 p = (u32) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x200);

    if (p != 0) {
        u32 idx;

        fn_8002010C((void *) p, 4, 0x86);
        *(u16 *) (p + 0xC8) = 0x100;
        *(u32 *) (p + 0xC4) = 0;
        *(u16 *) (p + 6) &= ~2;
        *(u32 *) (p + 0x20) = (u32) fn_12_13348;
        *(u32 *) (p + 0x2C) = (u32) fn_80123034;
        if (fn_80123238((void *) p, arg1) != 0) {
            f32 v[3] __attribute__((aligned(16)));

            idx = (u32) (*(u8 *) (arg1 + 0x31) & 0xF) % 3;
            *(u8 *) (p + 0x1FF) = idx;
            *(u32 *) (p + 0xA8) = ((u32 *) lbl_12_data_5E0)[*(u8 *) (p + 0x1FF) * 2];
            fn_8001F4C0((void *) p, 0xFFFF);
            *(u16 *) (p + 0xE4) = 0;
            *(u32 *) (p + 0x1F8) =
                fn_80067D2C(*(u32 *) (lbl_12_data_5F8 + *(u8 *) (p + 0x1FF) * 4),
                            (void *) p, 0, (void *) (p + 0x40), 0x1841);
            if (*(s32 *) (p + 0x1F8) >= 0) {
                fn_80067A14(*(s32 *) (p + 0x1F8));
            }
            *(s16 *) (p + 0x1FC) = *(s16 *) (arg1 + 0x2C);
            *(u16 *) (p + 0x100) |= 0x100;
            {
                f32 t = lbl_12_rodata_870[0];
                v[0] = t;
                v[1] = lbl_12_data_5E0[*(u8 *) (p + 0x1FF)][1];
                v[2] = t;
            }
            fn_12_134A8((void *) p, v, lbl_802A2B50);
        } else {
            fn_8003CFD0(lbl_802B2900, (void *) p);
        }
    }
    return p;
}
