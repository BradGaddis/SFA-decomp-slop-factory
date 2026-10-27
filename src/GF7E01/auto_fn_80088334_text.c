#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C4B8;
__declspec(section ".data") extern M2C_UNK lbl_8022C4C4;
extern s32 lbl_80385AFC;
extern const f32 lbl_803883E8;

u32 fn_80088334(u32 arg0) {
    M2C_UNK (*temp_r12)(u32);
    M2C_UNK (*temp_r12_2)(u32);
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    u8 temp_r0;
    u8 *var_r3;

    var_r3 = M2C_FIELD(arg0, void **, 0x38);
    temp_r0 = M2C_FIELD(var_r3, u8 *, 0x136);
    if (((s8) temp_r0 == 3) || ((s8) temp_r0 == 7)) {
        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) M2C_FIELD(var_r3, f32 *, 0x13C);
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), f32 *, 0x140);
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), f32 *, 0x144);
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + lbl_803883E8);
        M2C_FIELD(arg0, s16 *, 0x48) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s16 *, 0x154);
        M2C_FIELD(arg0, s16 *, 0x4A) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s16 *, 0x156);
        M2C_FIELD(arg0, s16 *, 0x4C) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s16 *, 0x158);
        M2C_FIELD(arg0, s16 *, 0x48) = (s16) (M2C_FIELD(arg0, s16 *, 0x48) + M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s16 *, 0x1E6));
        M2C_FIELD(arg0, s16 *, 0x4A) = (s16) (M2C_FIELD(arg0, s16 *, 0x4A) + M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s16 *, 0x1E8));
        M2C_FIELD(arg0, s16 *, 0x4C) = (s16) (M2C_FIELD(arg0, s16 *, 0x4C) + M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s16 *, 0x1EA));
        M2C_FIELD(arg0, s16 *, 0x4E) = (s16) (s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), u8 *, 0x1FA);
        M2C_FIELD(arg0, s16 *, 0x5A) = 0;
        M2C_FIELD(arg0, s16 *, 0x5C) = 0;
        M2C_FIELD(arg0, s16 *, 0x56) = 0;
        M2C_FIELD(arg0, s16 *, 0x58) = 0;
        M2C_FIELD(arg0, s8 *, 0x5E) = 0;
        M2C_FIELD(arg0, s8 *, 0x5F) = 0;
        M2C_FIELD(arg0, u8 *, 0x60) = (u8) (M2C_FIELD(arg0, u8 *, 0x60) - ((s32) lbl_80385AFC >> 8));
        if ((s8) M2C_FIELD(arg0, u8 *, 0x60) < 0) {
            M2C_FIELD(arg0, u8 *, 0x60) = 0U;
        }
        M2C_FIELD(arg0, s8 *, 0x61) = 0;
        temp_r12 = (int (*)(unsigned int))(((void **)&lbl_8022C4C4)[M2C_FIELD(arg0, s16 *, 0x54)]);
        if (temp_r12 != NULL) {
            temp_r12(arg0);
        }
        temp_r12_2 = (int (*)(unsigned int))(((void **)&lbl_8022C4B8)[M2C_FIELD(arg0, s16 *, 0x50)]);
        if (temp_r12_2 != NULL) {
            temp_r12_2(arg0);
        }
        temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x5A);
        if (temp_r0_2 < -0xC0) {
            M2C_FIELD(arg0, s16 *, 0x5A) = -0xC0;
        } else if (temp_r0_2 > 0xC0) {
            M2C_FIELD(arg0, s16 *, 0x5A) = 0xC0;
        }
        temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x5C);
        if (temp_r0_3 < -0xC0) {
            M2C_FIELD(arg0, s16 *, 0x5C) = -0xC0;
        } else if (temp_r0_3 > 0xC0) {
            M2C_FIELD(arg0, s16 *, 0x5C) = 0xC0;
        }
        temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x58);
        if (temp_r0_4 < -0xC0) {
            M2C_FIELD(arg0, s16 *, 0x58) = -0xC0;
        } else if (temp_r0_4 > 0xC0) {
            M2C_FIELD(arg0, s16 *, 0x58) = 0xC0;
        }
        temp_r0_5 = M2C_FIELD(arg0, s16 *, 0x56);
        if (temp_r0_5 < -0x40) {
            M2C_FIELD(arg0, s16 *, 0x56) = -0x40;
        } else if (temp_r0_5 > 0xC0) {
            M2C_FIELD(arg0, s16 *, 0x56) = 0xC0;
        }
        M2C_FIELD(arg0, s32 *, 0x64) = (s32) (M2C_FIELD(arg0, s32 *, 0x64) - lbl_80385AFC);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x64) < 0) {
            M2C_FIELD(arg0, s32 *, 0x64) = 0;
        }
        M2C_FIELD(arg0, s32 *, 0x6C) = (s32) (M2C_FIELD(arg0, s32 *, 0x6C) - lbl_80385AFC);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x6C) < 0) {
            M2C_FIELD(arg0, s32 *, 0x6C) = 0;
        }
        var_r3 = M2C_FIELD(arg0, void **, 0x68);
        M2C_FIELD(arg0, void **, 0x68) = (void *) (var_r3 + 1);
    }
    return (u32) var_r3;
}
