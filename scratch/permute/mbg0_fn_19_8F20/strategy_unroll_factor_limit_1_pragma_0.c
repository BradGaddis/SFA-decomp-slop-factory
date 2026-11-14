#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") static f32 poolLadder1(s32 n) {
    f32 v = (f32) n;
    v = v * 32768.0f;
    v = v * 0.5f;
    v = v * 1000.875f;
    return v;
}
__declspec(section ".data") static f32 poolLadder2(f32 n) {
    f32 v = n;
    v = v * 0.0625f;
    v = v * 0.125f;
    v = v * 0.00390625f;
    if (v > 1.0f) {
        v = v - 1.0f;
    }
    v = v * -0.06410299986600876f;
    return v;
}
__declspec(section ".data") static f32 poolLadder3(f64 n) {
    f64 d = n;
    d = d * -0.064103;
    return (f32) d;
}
__declspec(section ".data") static f32 poolLadder4(f32 n) {
    f32 v = n;
    v = v * 4096.0f;
    v = v * 16.0f;
    v = v * 0.9994586110115051f;
    v = v * 127.0f;
    v = v * -127.0f;
    v = v * 0.25f;
    v = v * 216.0f;
    v = v * 262144.0f;
    v = v * 500.4375f;
    v = v * 1024.0f;
    v = v * 0.0009765625f;
    return v;
}
__declspec(section ".data") static f32 poolLadder5(f64 n) {
    f64 d = n;
    d = d * 4503599627370496.0;
    return (f32) d;
}
__declspec(section ".data") static f32 poolLadder6(f32 n) {
    f32 v = n;
    if (v < 0.0f) {
        v = -v;
    }
    v = v * 1680.0f;
    v = v * 5.0f;
    return v;
}
__declspec(section ".data") static f32 poolLadder7(f64 n) {
    f64 d = n;
    d = d * 2.5;
    return (f32) d;
}
__declspec(section ".data") static f32 poolLadder8(f32 n) {
    f32 v = n;
    v = v * 2.5f;
    return v;
}


extern u8 lbl_19_bss_18[];
extern u8 lbl_19_data_B388[];
extern u8 lbl_19_rodata_E8[];

extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern void fn_19_8D00(s32, s16 *);
extern void fn_19_8A00(void);

void fn_19_8F20(u16 a) {
    u8 *bss;
    u8 *rod;
    u8 *dat;
    u8 *hi;
    s32 count;
    s32 frames;
    u32 i;
    s32 irq;

    bss = lbl_19_bss_18;
    rod = lbl_19_rodata_E8;
    dat = lbl_19_data_B388;
    hi = lbl_19_bss_18 + 0x10000;
    if (a == 0) {
        if (*(s8 *) (hi - 0x7B30) == 0) {
            *(s8 *) (hi - 0x7B30) = 1;
            *(f32 *) (hi - 0x7B34) = 0.0f;
        }
        irq = OSDisableInterrupts();
        count = *(s32 *) (dat + 0x4AC);
        if (count < 0x460) {
            f32 v = (5.0f * (f32) (0x460 - count) + 1680.0f) / 1680.0f
                * (f32) * (u32 *) (dat + 0x3B4);
            *(f32 *) (hi - 0x7B2C) = v;
            if (v > 2.5) {
                *(f32 *) (hi - 0x7B2C) = 2.5f;
            }
        } else if (count > 0x690) {
            *(f32 *) (hi - 0x7B2C) = (f32) * (u32 *) (dat + 0x3B4)
                * (1680.0f / (f32) ((count - 0x690) * 5 + 0x690));
        } else {
            *(f32 *) (hi - 0x7B2C) = (f32) * (u32 *) (dat + 0x3B4);
        }
        *(f32 *) (hi - 0x7B34) = *(f32 *) (hi - 0x7B34) + *(f32 *) (hi - 0x7B2C);
        frames = (s32) * (f32 *) (hi - 0x7B34);
        *(f32 *) (hi - 0x7B34) = *(f32 *) (hi - 0x7B34) - (f32) frames;
        fn_19_8D00(frames, (s16 *) (hi - 0x7B54));
        if (frames != 0) {
            s16 *src = (s16 *) (hi - 0x7B54);
            s16 *ring = (s16 *) (bss + 0x44A8);
            for (i = 0; i < frames; i++) {
                if (*(s32 *) (dat + 0x4AC) == 0x2000) {
                    break;
                }
                ring[*(u32 *) (dat + 0x4A8)] = src[i];
                *(u32 *) (dat + 0x4A8) += 1;
                if (*(s32 *) (dat + 0x4A8) == 0x2000) {
                    *(u32 *) (dat + 0x4A8) = 0;
                }
                *(s32 *) (dat + 0x4AC) += 1;
            }
        }
        OSRestoreInterrupts(irq);
        return;
    }
    fn_19_8A00();
}
