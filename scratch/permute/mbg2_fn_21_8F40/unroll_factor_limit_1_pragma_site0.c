#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_21_8A20(void);
extern void fn_21_8D20(s32, void *);
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);

extern u8 lbl_21_bss_18[];
extern u8 lbl_21_data_7390[];
extern u8 lbl_21_rodata_E8[];

void fn_21_8F40(u16 arg0) {
    u16 s0;
    u8 *bss = lbl_21_bss_18;
    u8 *dat = lbl_21_data_7390;
    u8 *rod = lbl_21_rodata_E8;
    u8 *bhi = bss + 0x10000;
    s32 intr;
    s32 idx;
    f32 t;
    s32 n;
    u32 i;

    if (arg0 == 0) {
        if (*(s8 *)(bhi - 0x7B30) == 0) {
            *(s8 *)(bhi - 0x7B30) = 1;
            *(f32 *)(bhi - 0x7B34) = *(f32 *)(rod + 0x70);
        }
        intr = OSDisableInterrupts();
        if (*(s32 *)(dat + 0x4AC) < 0x460) {
            t = ((*(f32 *)(rod + 0x78) * (f32)(0x460 - *(s32 *)(dat + 0x4AC)) + *(f32 *)(rod + 0x74)) /
                 *(f32 *)(rod + 0x74)) *
                (f32) * (u32 *)(dat + 0x3B4);
            *(f32 *)(bhi - 0x7B2C) = t;
            if (t > *(f64 *)(rod + 0x80)) {
                *(f32 *)(bhi - 0x7B2C) = *(f32 *)(rod + 0x88);
            }
        } else if (*(s32 *)(dat + 0x4AC) > 0x690) {
            *(f32 *)(bhi - 0x7B2C) = (f32) * (u32 *)(dat + 0x3B4) *
                                     (*(f32 *)(rod + 0x74) /
                                      (f32)((*(s32 *)(dat + 0x4AC) - 0x690) * 5 + 0x690));
        } else {
            *(f32 *)(bhi - 0x7B2C) = (f32) * (u32 *)(dat + 0x3B4);
        }
        t = *(f32 *)(bhi - 0x7B34) + *(f32 *)(bhi - 0x7B2C);
        *(f32 *)(bhi - 0x7B34) = t;
        n = (s32)t;
        *(f32 *)(bhi - 0x7B34) = t - (f32)n;
        fn_21_8D20(n, bhi - 0x7B54);
        if (n != 0) {
            s16 *src = (s16 *)(bhi - 0x7B54);
            s16 *dst = (s16 *)(bss + 0x44A8);

            for (i = 0; i < n; i++) {
                if (*(s32 *)(dat + 0x4AC) == 0x2000) {
                    break;
                }
                idx = *(s32 *)(dat + 0x4A8);
                dst[idx] = src[i];
                idx++;
                if (idx == 0x2000) {
                    idx = 0;
                }
                *(s32 *)(dat + 0x4A8) = idx;
                *(s32 *)(dat + 0x4AC) += 1;
            }
        }
        OSRestoreInterrupts(intr);
        return;
    }
    fn_21_8A20();
}
