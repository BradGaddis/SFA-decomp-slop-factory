#include "types.h"

extern const f32 lbl_18_rodata_74;
extern u8 lbl_18_data_14[];
extern u8 lbl_802B2900[];
extern void fn_18_2C28(s32, f32, f32, f32, f32, f32);

    extern M2C_UNK fn_18_2BDC;
    extern M2C_UNK fn_18_5DF4;
    extern M2C_UNK fn_18_5E3C;
    extern M2C_UNK fn_18_5DA8;
    extern M2C_UNK fn_8003D75C;
void fn_18_28C0(s32 arg0) {
    u32 temp_r3_2;
    u32 b0;
    u32 temp_r3;
    u32 temp_ret_2;
    u32 temp_ret;

    temp_ret = fn_8003D1D4((u32) lbl_802B2900, (u32) arg0, -1U, 0x170U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret));
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = &fn_18_5DA8;
        if ((s32) M2C_FIELD(lbl_18_data_14, s32 *, 0) >= 0) {
            M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(lbl_18_data_14, s32 *, 0);
        } else {
            M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
            M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = NULL;
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
        }
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(lbl_18_data_14, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(lbl_18_data_14, f32 *, 0xC);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(lbl_18_data_14, f32 *, 0x10);
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
        if ((s32) M2C_FIELD(lbl_18_data_14, s32 *, 4) >= 0) {
            if ((s32) M2C_FIELD(lbl_18_data_14, s32 *, 4) == 0x20D) {
                M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(lbl_18_data_14, s32 *, 4), temp_r3, 0U, temp_r3 + 0x40, 0x1002U);
            } else {
                M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(lbl_18_data_14, s32 *, 4), temp_r3, 0U, temp_r3 + 0x40, 0x19FFU);
                M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2000);
            }
            M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = &fn_18_5E3C;
        } else {
            M2C_FIELD(temp_r3, s16 *, 0xDC) = -1;
        }
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = &fn_18_5DF4;
        M2C_FIELD(temp_r3, s8 *, 0xCC) = 0x11;
    }
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, s8 *, 0x108) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x11C) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x12C) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x130) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x134) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x138) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x13C) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x140) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x144) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x148) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x14C) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x164) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x16C) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, void (**)(s32, f32, f32, f32, f32, f32), 0x20) = fn_18_2C28;
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_18_2BDC);
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_2 = fn_8003D1D4((u32) lbl_802B2900, temp_r3, -1U, 0x100U);
        temp_r3_2 = temp_ret_2;
        if (temp_r3_2 != 0) {
            fn_8002010C(temp_r3_2, 4U, M2C_BITWISE(f32, temp_ret_2));
            M2C_FIELD(temp_r3_2, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = &fn_18_5DA8;
            if ((s32) M2C_FIELD(lbl_18_data_14, s32 *, 0xA0) >= 0) {
                M2C_FIELD(temp_r3_2, s32 *, 0xA8) = (s32) M2C_FIELD(lbl_18_data_14, s32 *, 0xA0);
            } else {
                M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0;
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = NULL;
                M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
            }
            M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(lbl_18_data_14, f32 *, 0xA8);
            M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(lbl_18_data_14, f32 *, 0xAC);
            M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(lbl_18_data_14, f32 *, 0xB0);
            M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
            M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
            if ((s32) M2C_FIELD(lbl_18_data_14, s32 *, 0xA4) >= 0) {
                if ((s32) M2C_FIELD(lbl_18_data_14, s32 *, 0xA4) == 0x20D) {
                    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(lbl_18_data_14, s32 *, 0xA4), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x1002U);
                } else {
                    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(lbl_18_data_14, s32 *, 0xA4), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x19FFU);
                    M2C_FIELD(temp_r3_2, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0xC8) | 0x2000);
                }
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = &fn_18_5E3C;
            } else {
                M2C_FIELD(temp_r3_2, s16 *, 0xDC) = -1;
            }
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = &fn_18_5DF4;
            M2C_FIELD(temp_r3_2, s8 *, 0xCC) = 0x11;
        }
    }
}
