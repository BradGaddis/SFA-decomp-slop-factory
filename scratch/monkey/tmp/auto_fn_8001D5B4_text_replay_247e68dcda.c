#include "types.h"

typedef struct S_auto_fn_8001D5B4_text_0 {
    u8 pad_000[0x6];
    u8 f_006;
    u8 pad_007[0x1];
    f32 f_008;
    u8 pad_00C[0x137];
    u8 f_143;
    u8 f_144;
    u8 f_145;
    u8 f_146;
    u8 pad_147[0x6];
    u8 f_14D;
    u8 pad_14E[0x4];
    u8 f_152;
    u8 pad_153[0x1];
    u8 f_154;
} S_auto_fn_8001D5B4_text_0;
extern f32 fn_8015EFD0();
extern void fn_8001E508();
extern u8 lbl_80223560[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D0C[];

s32 fn_8001D5B4(S_auto_fn_8001D5B4_text_0 *arg0, f32 farg0) {
    S_auto_fn_8001D5B4_text_0 *var_r3;
    s32 temp_r30;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    u8 *temp_r7_4;
    u8 temp_r3;
    u8 temp_r7;
    u8 var_r6;
    void *temp_r9;

    var_r3 = arg0;
    M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) = (u8) var_r3;
    if ((u8) var_r3 >= 0x3BU) {
        var_r3 = NULL;
        M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) = 0U;
    }
    temp_r30 = (s32) var_r3 * 0x14;
    temp_r9 = lbl_80223560 + temp_r30;
    M2C_FIELD(lbl_802A2B60, u8 *, 0x13E) = (u8) M2C_FIELD(temp_r9, u8 *, 2);
    M2C_FIELD(lbl_802A2B60, u8 *, 0x140) = (u8) *(lbl_80223560 + temp_r30);
    M2C_FIELD(lbl_802A2B60, u8 *, 0x13D) = (u8) M2C_FIELD(temp_r9, u8 *, 4);
    M2C_FIELD(lbl_802A2B60, u8 *, 0x13F) = (u8) M2C_FIELD(temp_r9, u8 *, 5);
    M2C_FIELD(lbl_802A2B60, u8 *, 0x141) = (u8) M2C_FIELD(temp_r9, u8 *, 1);
    M2C_FIELD(lbl_802A2B60, u8 *, 0x14E) = (u8) M2C_FIELD(temp_r9, u8 *, 3);
    M2C_FIELD(lbl_802A2B60, s16 *, 0x150) = (s16) M2C_FIELD(temp_r9, s16 *, 8);
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) == 0x16) {
        M2C_FIELD(lbl_802A2D0C, f32 *, 8) = fn_8015EFD0(0x71C);
    } else {
        M2C_FIELD(lbl_802A2D0C, f32 *, 8) = fn_8015EFD0(0x4FA);
    }
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13D) == 1) {
        fn_8001E508((s32) lbl_802A2D0C);
    } else {
        var_r6 = 0;
        temp_r7 = M2C_FIELD((lbl_80223560 + temp_r30), u8 *, 6);
        M2C_FIELD(lbl_802A2B60, u8 *, 0x152) = 1U;
        M2C_FIELD(lbl_802A2B60, s8 *, 0x143) = 0;
        M2C_FIELD(lbl_802A2B60, s8 *, 0x144) = 0;
        M2C_FIELD(lbl_802A2B60, s8 *, 0x145) = 0;
        M2C_FIELD(lbl_802A2B60, s8 *, 0x146) = 0;
        if (temp_r7 & (1 << 0)) {
            var_r6 = 0;
        } else if (temp_r7 & (1 * 2)) {
            var_r6 = 1;
        } else if (temp_r7 & (1 * 4)) {
            var_r6 = 2;
        }
        M2C_FIELD(lbl_802A2B60, u8 *, 0x14D) = var_r6;
        if ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 0x14) {
            if ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) < 0x14) {
                if ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 0xA) {
                    goto block_18;
                }
            } else {
block_18:
                M2C_FIELD(lbl_802A2B60, u8 *, 0x154) = (u8) (M2C_FIELD(lbl_802A2B60, u8 *, 0x14D) == 0);
            }
        } else {
            M2C_FIELD(lbl_802A2B60, u8 *, 0x154) = 0U;
        }
    }
    M2C_FIELD(lbl_802A2B60, u8 *, 0x153) = 0U;
    if (M2C_FIELD(lbl_802A2B60, u8 *, 0x152) & (1 << 0)) {
        M2C_FIELD(lbl_802A2B60, s8 *, 0x155) = 0;
        M2C_FIELD(lbl_802A2B60, u8 *, 0x153) = (u8) (M2C_FIELD(lbl_802A2B60, u8 *, 0x153) + 1);
    } else {
        M2C_FIELD(lbl_802A2B60, s8 *, 0x155) = 0;
    }
    temp_r7_2 = lbl_802A2B60 + 1;
    if (M2C_FIELD(lbl_802A2B60, u8 *, 0x152) & (1 * 2)) {
        M2C_FIELD(temp_r7_2, u8 *, 0x155) = (u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x153);
        M2C_FIELD(lbl_802A2B60, u8 *, 0x153) = (u8) (M2C_FIELD(lbl_802A2B60, u8 *, 0x153) + 1);
    } else {
        M2C_FIELD(temp_r7_2, u8 *, 0x155) = 0U;
    }
    temp_r7_3 = temp_r7_2 + 1;
    if (M2C_FIELD(lbl_802A2B60, u8 *, 0x152) & (1 * 4)) {
        M2C_FIELD(temp_r7_3, u8 *, 0x155) = (u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x153);
        M2C_FIELD(lbl_802A2B60, u8 *, 0x153) = (u8) (M2C_FIELD(lbl_802A2B60, u8 *, 0x153) + 1);
    } else {
        M2C_FIELD(temp_r7_3, u8 *, 0x155) = 0U;
    }
    temp_r7_4 = temp_r7_3 + 1;
    if (M2C_FIELD(lbl_802A2B60, u8 *, 0x152) & (1 * 8)) {
        M2C_FIELD(temp_r7_4, u8 *, 0x155) = (u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x153);
        temp_r3 = M2C_FIELD(lbl_802A2B60, u8 *, 0x153);
        M2C_FIELD(lbl_802A2B60, u8 *, 0x153) = (u8) (temp_r3 + 1);
        return (s32) temp_r3;
    }
    M2C_FIELD(temp_r7_4, u8 *, 0x155) = 0U;
    return (s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x152);
}