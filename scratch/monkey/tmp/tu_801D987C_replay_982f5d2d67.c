#include "types.h"

__declspec(section ".data") extern f32 lbl_8021A748;
__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

u32 fn_801D987C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    s32 temp_r11;
    s32 temp_r12;
    u32 temp_r5;
    s32 phi_r4;
    u32 phi_r5;
    u32 phi_r5_2;

    if ((s32) M2C_FIELD(arg0, s32 *, 0xA3C) == 0) {
        goto block_2;
    }
    return 1U;
block_2:
    temp_r11 = M2C_FIELD(arg0, s32 *, 0xFB8);
    temp_r12 = M2C_FIELD(arg0, s32 *, 0xFB4);
    if (temp_r11 != 1) {
        goto block_10;
    }
    if (temp_r12 != -2) {
        goto block_5;
    }
    phi_r5_2 = 1U;
    goto block_30;
block_5:
    if ((s32) M2C_FIELD(arg0, s32 *, 0xFF4) >= 0) {
        goto block_7;
    }
    M2C_FIELD(arg0, s32 *, 0xFF4) = 0;
    phi_r5_2 = 1U;
    goto block_30;
block_7:
    if (fn_801DF474(arg1, arg2, (u32) M2C_FIELD(arg0, s32 *, 0xFF4), M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8), arg4) == 0) {
        goto block_9;
    }
    phi_r5_2 = 1U;
    goto block_30;
block_9:
    phi_r5_2 = 0U;
    goto block_30;
block_10:
    temp_f2 = (lbl_8021A748 * (f32) arg1) / (f32) arg2;
    temp_f1 = (lbl_8021A748 * (f32) (temp_r12 + ((s32) (temp_r11 * M2C_FIELD(arg0, s32 *, 0xAB4)) / (s32) M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8)))) / (f32) temp_r11;
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA40) == 1) {
        goto block_27;
    }
    temp_f3 = (f32) M2C_FIELD(arg0, s32 *, 0xABC);
    if (!((temp_f1 + temp_f3) < temp_f2)) {
        goto block_13;
    }
    phi_r5_2 = 0U;
    goto block_30;
block_13:
    if (!((temp_f1 - temp_f3) >= temp_f2)) {
        goto block_17;
    }
    phi_r5_2 = 1U;
    if (M2C_FIELD(arg0, f32 *, 0xFF0) == temp_f2) {
        goto block_30;
    }
    if (M2C_FIELD(arg0, f32 *, 0xFE8) == temp_f2) {
        goto block_30;
    }
    M2C_FIELD(arg0, f32 *, 0xFE8) = temp_f2;
    M2C_FIELD(arg0, s32 *, 0xFE4) = (s32) (M2C_FIELD(arg0, s32 *, 0xFE4) + 1);
    goto block_30;
block_17:
    phi_r4 = 0;
    if ((u32) M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8) != -0x15DCU) {
        goto block_21;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x920) > 2) {
        goto block_21;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0xFD4) != 0x3E8) {
        goto block_21;
    }
    phi_r4 = 1;
block_21:
    if ((s32) M2C_FIELD(arg0, s32 *, 0xFE4) > (s32) (phi_r4 != 0)) {
        goto block_23;
    }
    temp_r5 = M2C_FIELD(arg0, u32 *, 0xFEC);
    phi_r5 = temp_r5;
    phi_r5_2 = temp_r5;
    goto block_26;
block_23:
    if (!(temp_f1 < temp_f2)) {
        goto block_25;
    }
    phi_r5 = 0U;
    phi_r5_2 = 0U;
    goto block_26;
block_25:
    phi_r5 = 1U;
    phi_r5_2 = 1U;
block_26:
    M2C_FIELD(arg0, s32 *, 0xFE4) = 0;
    M2C_FIELD(arg0, u32 *, 0xFEC) = phi_r5;
    M2C_FIELD(arg0, f32 *, 0xFF0) = temp_f2;
    goto block_30;
block_27:
    if (!(temp_f2 <= temp_f1)) {
        goto block_29;
    }
    phi_r5_2 = 1U;
    goto block_30;
block_29:
    phi_r5_2 = 0U;
block_30:
    return phi_r5_2;
}

u32 fn_801D9AB4(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    s32 temp_r11;
    s32 temp_r12;
    u32 temp_r10;
    u32 temp_r5;
    u32 temp_r8;
    s32 phi_r4;
    u32 phi_r5;
    u32 phi_r5_2;

    if (arg1 != 0) {
        goto block_2;
    }
    return 0U;
block_2:
    temp_r10 = M2C_FIELD(arg1, u32 *, 0x18);
    temp_r8 = M2C_FIELD(arg1, u32 *, 0x14);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA3C) == 0) {
        goto block_4;
    }
    phi_r5_2 = 1U;
    goto block_32;
block_4:
    temp_r11 = M2C_FIELD(arg0, s32 *, 0xFB8);
    temp_r12 = M2C_FIELD(arg0, s32 *, 0xFB4);
    if (temp_r11 != 1) {
        goto block_12;
    }
    if (temp_r12 != -2) {
        goto block_7;
    }
    phi_r5_2 = 1U;
    goto block_32;
block_7:
    if ((s32) M2C_FIELD(arg0, s32 *, 0xFF4) >= 0) {
        goto block_9;
    }
    M2C_FIELD(arg0, s32 *, 0xFF4) = 0;
    phi_r5_2 = 1U;
    goto block_32;
block_9:
    if (fn_801DF474(temp_r8, temp_r10, (u32) M2C_FIELD(arg0, s32 *, 0xFF4), M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8)) == 0) {
        goto block_11;
    }
    phi_r5_2 = 1U;
    goto block_32;
block_11:
    phi_r5_2 = 0U;
    goto block_32;
block_12:
    temp_f2 = (lbl_8021A748 * (f32) temp_r8) / (f32) temp_r10;
    temp_f1 = (lbl_8021A748 * (f32) (temp_r12 + ((s32) (temp_r11 * M2C_FIELD(arg0, s32 *, 0xAB4)) / (s32) M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8)))) / (f32) temp_r11;
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA40) == 1) {
        goto block_29;
    }
    temp_f3 = (f32) M2C_FIELD(arg0, s32 *, 0xABC);
    if (!((temp_f1 + temp_f3) < temp_f2)) {
        goto block_15;
    }
    phi_r5_2 = 0U;
    goto block_32;
block_15:
    if (!((temp_f1 - temp_f3) >= temp_f2)) {
        goto block_19;
    }
    phi_r5_2 = 1U;
    if (M2C_FIELD(arg0, f32 *, 0xFF0) == temp_f2) {
        goto block_32;
    }
    if (M2C_FIELD(arg0, f32 *, 0xFE8) == temp_f2) {
        goto block_32;
    }
    M2C_FIELD(arg0, f32 *, 0xFE8) = temp_f2;
    M2C_FIELD(arg0, s32 *, 0xFE4) = (s32) (M2C_FIELD(arg0, s32 *, 0xFE4) + 1);
    goto block_32;
block_19:
    phi_r4 = 0;
    if ((u32) M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8) != -0x15DCU) {
        goto block_23;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x920) > 2) {
        goto block_23;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0xFD4) != 0x3E8) {
        goto block_23;
    }
    phi_r4 = 1;
block_23:
    if ((s32) M2C_FIELD(arg0, s32 *, 0xFE4) > (s32) (phi_r4 != 0)) {
        goto block_25;
    }
    temp_r5 = M2C_FIELD(arg0, u32 *, 0xFEC);
    phi_r5 = temp_r5;
    phi_r5_2 = temp_r5;
    goto block_28;
block_25:
    if (!(temp_f1 < temp_f2)) {
        goto block_27;
    }
    phi_r5 = 0U;
    phi_r5_2 = 0U;
    goto block_28;
block_27:
    phi_r5 = 1U;
    phi_r5_2 = 1U;
block_28:
    M2C_FIELD(arg0, s32 *, 0xFE4) = 0;
    M2C_FIELD(arg0, u32 *, 0xFEC) = phi_r5;
    M2C_FIELD(arg0, f32 *, 0xFF0) = temp_f2;
    goto block_32;
block_29:
    if (!(temp_f2 <= temp_f1)) {
        goto block_31;
    }
    phi_r5_2 = 1U;
    goto block_32;
block_31:
    phi_r5_2 = 0U;
block_32:
    return phi_r5_2;
}