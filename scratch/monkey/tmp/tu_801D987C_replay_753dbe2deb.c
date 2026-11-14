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

    if ((s32) M2C_FIELD(arg0, s32 *, 0xA3C) != 0) {
        return 1U;
    }
    temp_r11 = M2C_FIELD(arg0, s32 *, 0xFB8);
    temp_r12 = M2C_FIELD(arg0, s32 *, 0xFB4);
    if (temp_r11 == 1) {
        if (temp_r12 == -2) {
            phi_r5_2 = 1U;
        } else if ((s32) M2C_FIELD(arg0, s32 *, 0xFF4) < 0) {
            M2C_FIELD(arg0, s32 *, 0xFF4) = 0;
            phi_r5_2 = 1U;
        } else if (fn_801DF474(arg1, arg2, (u32) M2C_FIELD(arg0, s32 *, 0xFF4), M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8), arg4) != 0) {
            phi_r5_2 = 1U;
        } else {
            phi_r5_2 = 0U;
        }
    } else {
        temp_f2 = (lbl_8021A748 * (f32) arg1) / (f32) arg2;
        temp_f1 = (lbl_8021A748 * (f32) (temp_r12 + ((s32) (temp_r11 * M2C_FIELD(arg0, s32 *, 0xAB4)) / (s32) M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8)))) / (f32) temp_r11;
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA40) != 1) {
            temp_f3 = (f32) M2C_FIELD(arg0, s32 *, 0xABC);
            if ((temp_f1 + temp_f3) < temp_f2) {
                phi_r5_2 = 0U;
            } else if ((temp_f1 - temp_f3) >= temp_f2) {
                phi_r5_2 = 1U;
                if ((M2C_FIELD(arg0, f32 *, 0xFF0) != temp_f2) && (M2C_FIELD(arg0, f32 *, 0xFE8) != temp_f2)) {
                    M2C_FIELD(arg0, f32 *, 0xFE8) = temp_f2;
                    M2C_FIELD(arg0, s32 *, 0xFE4) = (s32) (M2C_FIELD(arg0, s32 *, 0xFE4) + 1);
                }
            } else {
                phi_r4 = 0;
                if (((u32) M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8) == -0x15DCU) && ((s32) M2C_FIELD(arg0, s32 *, 0x920) <= 2) && ((s32) M2C_FIELD(arg0, s32 *, 0xFD4) == 0x3E8)) {
                    phi_r4 = 1;
                }
                if ((s32) M2C_FIELD(arg0, s32 *, 0xFE4) <= (s32) (phi_r4 != 0)) {
                    temp_r5 = M2C_FIELD(arg0, u32 *, 0xFEC);
                    phi_r5 = temp_r5;
                    phi_r5_2 = temp_r5;
                } else if (temp_f1 < temp_f2) {
                    phi_r5 = 0U;
                    phi_r5_2 = 0U;
                } else {
                    phi_r5 = 1U;
                    phi_r5_2 = 1U;
                }
                M2C_FIELD(arg0, s32 *, 0xFE4) = 0;
                M2C_FIELD(arg0, u32 *, 0xFEC) = phi_r5;
                M2C_FIELD(arg0, f32 *, 0xFF0) = temp_f2;
            }
        } else if (temp_f2 <= temp_f1) {
            phi_r5_2 = 1U;
        } else {
            phi_r5_2 = 0U;
        }
    }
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

    if (arg1 == 0) {
        return 0U;
    }
    temp_r10 = M2C_FIELD(arg1, u32 *, 0x18);
    temp_r8 = M2C_FIELD(arg1, u32 *, 0x14);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA3C) != 0) {
        phi_r5_2 = 1U;
    } else {
        temp_r11 = M2C_FIELD(arg0, s32 *, 0xFB8);
        temp_r12 = M2C_FIELD(arg0, s32 *, 0xFB4);
        if (temp_r11 == 1) {
            if (temp_r12 == -2) {
                phi_r5_2 = 1U;
            } else if ((s32) M2C_FIELD(arg0, s32 *, 0xFF4) < 0) {
                M2C_FIELD(arg0, s32 *, 0xFF4) = 0;
                phi_r5_2 = 1U;
            } else if (fn_801DF474(temp_r8, temp_r10, (u32) M2C_FIELD(arg0, s32 *, 0xFF4), M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8)) != 0) {
                phi_r5_2 = 1U;
            } else {
                phi_r5_2 = 0U;
            }
        } else {
            temp_f2 = (lbl_8021A748 * (f32) temp_r8) / (f32) temp_r10;
            temp_f1 = (lbl_8021A748 * (f32) (temp_r12 + ((s32) (temp_r11 * M2C_FIELD(arg0, s32 *, 0xAB4)) / (s32) M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8)))) / (f32) temp_r11;
            if ((s32) M2C_FIELD(arg0, s32 *, 0xA40) != 1) {
                temp_f3 = (f32) M2C_FIELD(arg0, s32 *, 0xABC);
                if ((temp_f1 + temp_f3) < temp_f2) {
                    phi_r5_2 = 0U;
                } else if ((temp_f1 - temp_f3) >= temp_f2) {
                    phi_r5_2 = 1U;
                    if ((M2C_FIELD(arg0, f32 *, 0xFF0) != temp_f2) && (M2C_FIELD(arg0, f32 *, 0xFE8) != temp_f2)) {
                        M2C_FIELD(arg0, f32 *, 0xFE8) = temp_f2;
                        M2C_FIELD(arg0, s32 *, 0xFE4) = (s32) (M2C_FIELD(arg0, s32 *, 0xFE4) + 1);
                    }
                } else {
                    phi_r4 = 0;
                    if (((u32) M2C_FIELD(&lbl_8036C3E8, u32 *, 0x1B8) == -0x15DCU) && ((s32) M2C_FIELD(arg0, s32 *, 0x920) <= 2) && ((s32) M2C_FIELD(arg0, s32 *, 0xFD4) == 0x3E8)) {
                        phi_r4 = 1;
                    }
                    if ((s32) M2C_FIELD(arg0, s32 *, 0xFE4) <= (s32) (phi_r4 != 0)) {
                        temp_r5 = M2C_FIELD(arg0, u32 *, 0xFEC);
                        phi_r5 = temp_r5;
                        phi_r5_2 = temp_r5;
                    } else if (temp_f1 < temp_f2) {
                        phi_r5 = 0U;
                        phi_r5_2 = 0U;
                    } else {
                        phi_r5 = 1U;
                        phi_r5_2 = 1U;
                    }
                    M2C_FIELD(arg0, s32 *, 0xFE4) = 0;
                    M2C_FIELD(arg0, u32 *, 0xFEC) = phi_r5;
                    M2C_FIELD(arg0, f32 *, 0xFF0) = temp_f2;
                }
            } else if (temp_f2 <= temp_f1) {
                phi_r5_2 = 1U;
            } else {
                phi_r5_2 = 0U;
            }
        }
    }
    return phi_r5_2;
}