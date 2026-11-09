#include "types.h"

extern u8 lbl_21_bss_18[];

__declspec(section ".data") static f32 seed(s32 n) {
    return 32768.0f * (0.5f / (f32) (n + 1) / 1000.875f);
}
static const u8 fill[0x28] = {0};

s32 fn_21_7CC0(void) {
    u8 *g = lbl_21_bss_18;

    *(f32 *) (g + 0x388) = *(f32 *) (g + 0x388) * 0.9994586f;
    *(f32 *) (g + 0x388) = *(f32 *) (g + 0x388) + (f32) *(s32 *) (g + 0x380);
    *(s32 *) (g + 0x380) = 0;
    if (*(f32 *) (g + 0x388) > 127.0f) {
        *(f32 *) (g + 0x388) = 127.0f;
    }
    if (*(f32 *) (g + 0x388) < -127.0f) {
        *(f32 *) (g + 0x388) = -127.0f;
    }
    *(f32 *) (g + 0x38C) = *(f32 *) (g + 0x38C) + (*(f32 *) (g + 0x388) - *(f32 *) (g + 0x38C)) * 0.25f;
    return (s32) (216.0f * *(f32 *) (g + 0x38C));
}
