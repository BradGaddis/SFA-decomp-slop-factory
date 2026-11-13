#include "types.h"

/* Pool ladder for the mbg0 translation unit whose FP constants live in retail's
 * `lbl_19_rodata_E8` block. */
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
    return v;
}

extern u8 lbl_19_bss_18[];

s32 fn_19_7CA0(void) {
    u8 *p = lbl_19_bss_18;
    s32 n = *(s32 *) (p + 0x380);
    f32 v;

    v = *(f32 *) (p + 0x388) * 0.9994586110115051f;
    *(s32 *) (p + 0x380) = 0;
    *(f32 *) (p + 0x388) = v;
    v = v + (f32) n;
    *(f32 *) (p + 0x388) = v;
    if (127.0f < v) {
        *(f32 *) (p + 0x388) = 127.0f;
    }
    if (*(f32 *) (p + 0x388) < -127.0f) {
        *(f32 *) (p + 0x388) = -127.0f;
    }
    *(f32 *) (p + 0x38C) = (*(f32 *) (p + 0x388) - *(f32 *) (p + 0x38C)) * 0.25f
                           + *(f32 *) (p + 0x38C);
    return (s32) (216.0f * *(f32 *) (p + 0x38C));
}
