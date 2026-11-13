#include "types.h"
extern u32 fn_800FBAE4();
extern u32 fn_800FC6D4();
extern u32 fn_800FC6E0();

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_803862E8;
extern f32 lbl_80389C54;
extern const f32 lbl_80389C58;
extern const f32 lbl_80389C5C;
extern const f32 lbl_80389C60;
extern const f32 lbl_80389C64;
extern const f32 lbl_80389C68;
extern const f32 lbl_80389C6C;
extern const f32 lbl_80389C70;

u32 fn_800FB918(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u32 var_r9;
    u32 temp_r31;
    u32 var_r3;
    s32 var_ctr;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    temp_r31 = var_r3;
    if (temp_r31 != 0) {
        lbl_803862E8 = temp_r31;
        M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) lbl_80389C54;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
            M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) lbl_80389C58;
        } else {
            M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) lbl_80389C5C;
        }
        var_r9 = temp_r31;
        for (var_ctr = 0; var_ctr < 4; var_ctr++) {
            M2C_FIELD(var_r9, s8 *, 0x68) = 0xFF;
            M2C_FIELD(var_r9, s8 *, 0x69) = 0xFF;
            M2C_FIELD(var_r9, s8 *, 0x6A) = 0;
            M2C_FIELD(var_r9, s8 *, 0x6B) = 0xFF;
            M2C_FIELD(var_r9, s8 *, 0x70) = 0xFF;
            M2C_FIELD(var_r9, s8 *, 0x71) = 0xFF;
            M2C_FIELD(var_r9, s8 *, 0x72) = 0;
            M2C_FIELD(var_r9, s8 *, 0x73) = 0xFF;
            M2C_FIELD(var_r9, s8 *, 0x64) = 0x28;
            M2C_FIELD(var_r9, s8 *, 0x65) = 0xC8;
            M2C_FIELD(var_r9, s8 *, 0x66) = 0xF8;
            M2C_FIELD(var_r9, s8 *, 0x67) = 0xFF;
            M2C_FIELD(var_r9, s8 *, 0x6C) = 0x28;
            M2C_FIELD(var_r9, s8 *, 0x6D) = 0xC8;
            M2C_FIELD(var_r9, s8 *, 0x6E) = 0xF8;
            M2C_FIELD(var_r9, s8 *, 0x6F) = 0xFF;
            M2C_FIELD(var_r9, f32 *, 0x90) = (f32) lbl_80389C58;
            M2C_FIELD(var_r9, f32 *, 0x94) = (f32) lbl_80389C60;
            M2C_FIELD(var_r9, f32 *, 0x98) = (f32) lbl_80389C54;
            M2C_FIELD(var_r9, f32 *, 0x40) = (f32) lbl_80389C54;
            M2C_FIELD(var_r9, f32 *, 0x44) = (f32) lbl_80389C54;
            M2C_FIELD(var_r9, s32 *, 0x48) = 0;
            M2C_FIELD(var_r9, f32 *, 0x9C) = (f32) lbl_80389C64;
            M2C_FIELD(var_r9, f32 *, 0xA0) = (f32) lbl_80389C64;
            M2C_FIELD(var_r9, s32 *, 0x4C) = 0;
            M2C_FIELD(var_r9, f32 *, 0x50) = (f32) lbl_80389C68;
            M2C_FIELD(var_r9, s32 *, 0x58) = 0;
            M2C_FIELD(var_r9, s32 *, 0x54) = 0;
            M2C_FIELD(var_r9, s32 *, 0x5C) = 0x4000;
            M2C_FIELD(var_r9, s32 *, 0x60) = 0x4000;
            M2C_FIELD(var_r9, s32 *, 0xA4) = 1;
            M2C_FIELD(var_r9, s8 *, 0xA8) = 1;
            var_r9 += 0x70;
        }
        fn_800FADE0(lbl_80389C54, lbl_80389C54, lbl_80389C6C, lbl_80389C70, lbl_80389C70);
        M2C_FIELD(temp_r31, s32 *, 0x340) = 0x01000810;
        M2C_FIELD(temp_r31, f32 *, 0x204) = (f32) lbl_80389C54;
        M2C_FIELD(temp_r31, f32 *, 0x200) = (f32) lbl_80389C54;
        M2C_FIELD(temp_r31, f32 *, 0x210) = (f32) lbl_80389C54;
        M2C_FIELD(temp_r31, s32 *, 0x214) = 0;
        fn_80020288((s32) temp_r31, 0);
        M2C_FIELD(temp_r31, void (**)(void *), 0x20) = (void (*)(void *))(fn_800FC6E0);
        var_r3 = (u32) fn_800FC6D4;
        M2C_FIELD(temp_r31, u32 (**)(u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, float, float, float, float, float, float, float))(fn_800FBAE4);
        M2C_FIELD(temp_r31, u32 *, 0x28) = (u32) fn_800FC6D4;
        M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) | 1);
    }
}
