#include "types.h"

typedef struct S_fn_19_80A0_0 {
    u8 pad_000[0x14];
    s32 f_014;
    u8 pad_018[0xC];
    s32 f_024;
} S_fn_19_80A0_0;
typedef struct S_fn_19_80A0_1 {
    u8 pad_000[0x8];
    u8 f_008;
    u8 pad_009[0x1];
    u8 f_00A;
    u8 f_00B;
    u8 pad_00C[0x9];
    u8 f_015;
    u8 pad_016[0xA];
    s32 f_020;
    s32 f_024;
} S_fn_19_80A0_1;
typedef struct S_fn_19_80A0_2 {
    u8 pad_000[0x4];
    s32 f_004;
    u8 pad_008[0x4];
    u16 f_00C;
    u8 pad_00E[0xE];
    u8 f_01C;
    u8 pad_01D[0x3];
    s32 f_020;
    s32 f_024;
    u8 pad_028[0x20];
    u16 f_048;
    u8 f_04A;
} S_fn_19_80A0_2;
typedef struct S_fn_19_80A0_3 {
    u8 pad_000[0x8];
    u8 f_008;
    u8 pad_009[0xB];
    s32 f_014;
    u8 pad_018[0x8];
    s32 f_020;
    s32 f_024;
    u8 pad_028[0x22];
    u8 f_04A;
} S_fn_19_80A0_3;
typedef struct S_fn_19_80A0_4 {
    u8 pad_000[0x20];
    s32 f_020;
    s32 f_024;
    u8 pad_028[0x22];
    u8 f_04A;
} S_fn_19_80A0_4;
typedef struct S_fn_19_80A0_5 {
    u8 pad_000[0xC];
    u16 f_00C;
    u8 pad_00E[0x2];
    s32 f_010;
    u8 pad_014[0x4];
    s32 f_018;
    u8 pad_01C[0x4];
    s32 f_020;
} S_fn_19_80A0_5;
extern s32 fn_19_8020(u16);
extern u8 lbl_19_bss_18[];
extern u8 lbl_19_data_B3E8[];
extern u8 lbl_19_data_B4E8[];

s32 fn_19_80A0(S_fn_19_80A0_0 *arg0, S_fn_19_80A0_1 *arg1, S_fn_19_80A0_2 *arg2, S_fn_19_80A0_3 *arg3, S_fn_19_80A0_4 *arg4, S_fn_19_80A0_5 *arg5) {
    s32 temp_r3;
    u16 temp_r0;
    u16 temp_r5_3;
    u32 temp_r4;
    u32 temp_r6;
    u32 temp_r8;
    u8 *temp_r4_2;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_4;
    u8 *temp_r6_2;
    u8 *temp_r7;
    u8 *temp_r8_2;
    u8 *var_r3;
    u8 temp_r4_3;

    var_r3 = lbl_19_bss_18;
    if ((s32) (u16) arg0 != 0xA) {
        if ((s32) (u16) arg0 < 0xA) {
            if ((s32) (u16) arg0 != 8) {
                return (s32) lbl_19_bss_18;
            }
            var_r3 = lbl_19_bss_18 + 0xBC;
            temp_r4 = M2C_FIELD(var_r3, u32 *, 0x14);
            temp_r8 = M2C_FIELD(lbl_19_data_B3E8, u8 *, 8) & 0x7F;
            if (temp_r8 != 0) {
                M2C_FIELD(var_r3, s32 *, 0x24) = (s32) (temp_r8 + 1);
            } else {
                M2C_FIELD(var_r3, s32 *, 0x24) = 0;
            }
            if (((u8) M2C_FIELD(lbl_19_bss_18, u8 *, 0xBC) != 0) && (temp_r5 = lbl_19_bss_18 + 0xBC, (((u8) M2C_FIELD(temp_r5, u8 *, 0x4A) == 0) == 0))) {
                M2C_FIELD(var_r3, u32 *, 0x14) = (u32) (((u8) M2C_FIELD(lbl_19_data_B3E8, u8 *, 8) >> 7U) & 1);
                M2C_FIELD(temp_r5, s32 *, 0x20) = (s32) M2C_FIELD(temp_r5, s32 *, 0x24);
            } else if ((u8) M2C_FIELD(lbl_19_bss_18, u8 *, 0xBC) != 0) {
                if (((u8) temp_r4 != 0) && (temp_r6 = ((u8) M2C_FIELD(lbl_19_data_B3E8, u8 *, 8) >> 7U) & 1, ((temp_r6 == 0) != 0))) {
                    temp_r5_2 = lbl_19_bss_18 + 0xBC;
                    M2C_FIELD(var_r3, u32 *, 0x14) = temp_r6;
                    M2C_FIELD(temp_r5_2, s32 *, 0x20) = (s32) M2C_FIELD(temp_r5_2, s32 *, 0x24);
                    M2C_FIELD(temp_r5_2, s8 *, 0x4A) = 0x80;
                } else if ((u8) temp_r4 != 0) {
                    temp_r4_2 = lbl_19_bss_18 + 0xBC;
                    M2C_FIELD(temp_r4_2, s32 *, 0x20) = (s32) M2C_FIELD(temp_r4_2, s32 *, 0x24);
                }
            } else {
                temp_r7 = lbl_19_bss_18 + 0xBC;
                if ((u8) M2C_FIELD(temp_r7, u8 *, 0x4A) != 0) {
                    M2C_FIELD(temp_r7, s32 *, 0x20) = (s32) M2C_FIELD(temp_r7, s32 *, 0x24);
                    M2C_FIELD(var_r3, u32 *, 0x14) = (u32) (((u8) M2C_FIELD(lbl_19_data_B3E8, u8 *, 8) >> 7U) & 1);
                    if (((u8) M2C_FIELD(lbl_19_data_B3E8, u8 *, 0x15) >> 2U) & 1) {
                        M2C_FIELD(lbl_19_bss_18, u8 *, 0xBC) = 1U;
                    }
                }
            }
            if ((temp_r8 == 0) && ((u32) M2C_FIELD(var_r3, u32 *, 0x14) == 0)) {
                M2C_FIELD(lbl_19_bss_18, u8 *, 0xBC) = 0U;
                return (s32) var_r3;
            }
            /* Duplicate return node #34. Try simplifying control flow for better match */
            return (s32) var_r3;
        }
        if ((s32) (u16) arg0 < 0xC) {
            temp_r4_3 = lbl_19_data_B4E8[((u8) M2C_FIELD(lbl_19_data_B3E8, u8 *, 0xB) >> 3U) & 0x1F];
            temp_r5_3 = (M2C_FIELD(lbl_19_data_B3E8, u8 *, 0xA) & ~0x700) | ((M2C_FIELD(lbl_19_data_B3E8, u8 *, 0xB) << 8) & 0x700);
            temp_r8_2 = lbl_19_bss_18 + 0xBC;
            M2C_FIELD(lbl_19_bss_18, s32 *, 0x390) = 0;
            M2C_FIELD(temp_r8_2, u16 *, 0xC) = temp_r5_3;
            M2C_FIELD(temp_r8_2, s32 *, 0x18) = (s32) temp_r4_3;
            M2C_FIELD(temp_r8_2, s32 *, 0x10) = (s32) (temp_r4_3 * 4);
            if (((u8) M2C_FIELD(lbl_19_bss_18, u8 *, 0xBC) == 0) || ((u32) M2C_FIELD(temp_r8_2, u32 *, 0x20) == 0U)) {
                temp_r5_4 = lbl_19_bss_18 + 0xBC;
                M2C_FIELD(temp_r5_4, s32 *, 4) = 0;
                M2C_FIELD(temp_r5_4, s16 *, 0x48) = 0;
                M2C_FIELD(temp_r5_4, s8 *, 0x1C) = (s8) (((s32) (0x7F - M2C_FIELD(lbl_19_bss_18, s32 *, 0x384)) >> 3) + 0x10);
                M2C_FIELD((lbl_19_bss_18 + 0xBC), s32 *, 8) = fn_19_8020(M2C_FIELD(temp_r8_2, u16 *, 0xC));
            } else {
                M2C_FIELD((lbl_19_bss_18 + 0xBC), s32 *, 8) = fn_19_8020(temp_r5_3);
            }
            temp_r6_2 = lbl_19_bss_18 + 0xBC;
            var_r3 = M2C_FIELD(temp_r6_2, u8 **, 0x24);
            M2C_FIELD(temp_r6_2, s8 *, 0x4A) = 0x3C;
            M2C_FIELD(temp_r6_2, s32 *, 0x14) = (s32) (((u8) M2C_FIELD(lbl_19_data_B3E8, u8 *, 8) >> 7U) & 1);
            M2C_FIELD(temp_r6_2, u8 **, 0x20) = var_r3;
            if ((((u8) M2C_FIELD(lbl_19_data_B3E8, u8 *, 0x15) >> 2U) & 1) && (M2C_FIELD(lbl_19_data_B3E8, u8 *, 8) & 0x7F)) {
                if ((u8) M2C_FIELD(lbl_19_bss_18, u8 *, 0xBC) == 0) {
                    M2C_FIELD(lbl_19_bss_18, u8 *, 0xBC) = 1U;
                    return (s32) var_r3;
                }
                /* Duplicate return node #34. Try simplifying control flow for better match */
                return (s32) var_r3;
            }
            M2C_FIELD(lbl_19_bss_18, u8 *, 0xBC) = 0U;
            /* Duplicate return node #34. Try simplifying control flow for better match */
            return (s32) var_r3;
        }
        return (s32) var_r3;
    }
    temp_r0 = (M2C_FIELD(lbl_19_data_B3E8, u8 *, 0xA) & ~0x700) | ((M2C_FIELD(lbl_19_data_B3E8, u8 *, 0xB) << 8) & 0x700);
    M2C_FIELD((lbl_19_bss_18 + 0xBC), u16 *, 0xC) = temp_r0;
    temp_r3 = fn_19_8020(temp_r0);
    M2C_FIELD((lbl_19_bss_18 + 0xBC), s32 *, 8) = temp_r3;
    return temp_r3;
}
