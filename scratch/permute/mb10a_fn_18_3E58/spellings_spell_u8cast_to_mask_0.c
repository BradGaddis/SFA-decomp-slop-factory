#include "types.h"

extern void fn_18_47A4();                            /* extern */
extern M2C_UNK fn_18_49F0(); /* extern */
extern void fn_18_47F0();
extern void fn_18_49B4();
extern void fn_18_51D0();
extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
__declspec(section ".data") extern M2C_UNK lbl_18_data_14;
__declspec(section ".data") extern f32 lbl_18_rodata_118;
__declspec(section ".data") extern f32 lbl_18_rodata_140;
__declspec(section ".data") extern f32 lbl_18_rodata_144;
__declspec(section ".data") extern f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_90;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_8003D75C;
void fn_18_3E58(s32 arg0) {
    f32 temp_f3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r29;
    s32 temp_r3_6;
    s8 temp_r28;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    void *temp_r4;
    s8 phi_r28;
    void *phi_r30;
    s32 phi_r29;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x170);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
        if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0) >= 0) {
            M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0);
        } else {
            M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
            M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = NULL;
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
        }
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0xC);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x10);
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
        if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) >= 0) {
            if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) == 0x20D) {
                M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3, 0U, temp_r3 + 0x40, 0x1002U);
            } else {
                M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3, 0U, temp_r3 + 0x40, 0x19FFU);
                M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2000);
            }
            M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
        } else {
            M2C_FIELD(temp_r3, s16 *, 0xDC) = -1;
        }
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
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
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_18_47F0);
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = fn_18_47A4;
        temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x100);
        temp_r3_2 = temp_ret_2;
        if (temp_r3_2 != 0) {
            fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
            M2C_FIELD(temp_r3_2, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
            if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x3C) >= 0) {
                M2C_FIELD(temp_r3_2, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x3C);
            } else {
                M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0;
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = NULL;
                M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
            }
            M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x44);
            M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x48);
            M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x4C);
            M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
            M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
            if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x40) >= 0) {
                if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x40) == 0x20D) {
                    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x40), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x1002U);
                } else {
                    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x40), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x19FFU);
                    M2C_FIELD(temp_r3_2, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0xC8) | 0x2000);
                }
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
            } else {
                M2C_FIELD(temp_r3_2, s16 *, 0xDC) = -1;
            }
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
            M2C_FIELD(temp_r3_2, s8 *, 0xCC) = 0x11;
        }
        temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x100);
        temp_r3_3 = temp_ret_3;
        if (temp_r3_3 != 0) {
            fn_8002010C(temp_r3_3, 4U, (*( f32 *)(void *)&(temp_ret_3)), ((s32)0));
            M2C_FIELD(temp_r3_3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
            if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x64) >= 0) {
                M2C_FIELD(temp_r3_3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x64);
            } else {
                M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = NULL;
                M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) & 0xFFFE);
            }
            M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x6C);
            M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x70);
            M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x74);
            M2C_FIELD(temp_r3_3, s32 *, 0x98) = 0;
            M2C_FIELD(temp_r3_3, s32 *, 0x94) = 0;
            M2C_FIELD(temp_r3_3, s32 *, 0x90) = 0;
            M2C_FIELD(temp_r3_3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 0xB0) | 0x80);
            if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x68) >= 0) {
                if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x68) == 0x20D) {
                    M2C_FIELD(temp_r3_3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x68), temp_r3_3, 0U, temp_r3_3 + 0x40, 0x1002U);
                } else {
                    M2C_FIELD(temp_r3_3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x68), temp_r3_3, 0U, temp_r3_3 + 0x40, 0x19FFU);
                    M2C_FIELD(temp_r3_3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 0xC8) | 0x2000);
                }
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
            } else {
                M2C_FIELD(temp_r3_3, s16 *, 0xDC) = -1;
            }
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
            M2C_FIELD(temp_r3_3, s8 *, 0xCC) = 0x11;
        }
        temp_ret_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x100);
        temp_r3_4 = temp_ret_4;
        if (temp_r3_4 != 0) {
            fn_8002010C(temp_r3_4, 4U, (*( f32 *)(void *)&(temp_ret_4)), ((s32)0));
            M2C_FIELD(temp_r3_4, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
            M2C_FIELD(temp_r3_4, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
            if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x50) >= 0) {
                M2C_FIELD(temp_r3_4, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x50);
            } else {
                M2C_FIELD(temp_r3_4, s32 *, 0xA8) = 0;
                M2C_FIELD(temp_r3_4, M2C_UNK **, 0x2C) = NULL;
                M2C_FIELD(temp_r3_4, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_4, u16 *, 6) & 0xFFFE);
            }
            M2C_FIELD(temp_r3_4, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x58);
            M2C_FIELD(temp_r3_4, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x5C);
            M2C_FIELD(temp_r3_4, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x60);
            M2C_FIELD(temp_r3_4, s32 *, 0x98) = 0;
            M2C_FIELD(temp_r3_4, s32 *, 0x94) = 0;
            M2C_FIELD(temp_r3_4, s32 *, 0x90) = 0;
            M2C_FIELD(temp_r3_4, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_4, u8 *, 0xB0) | 0x80);
            if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x54) >= 0) {
                if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x54) == 0x20D) {
                    M2C_FIELD(temp_r3_4, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x54), temp_r3_4, 0U, temp_r3_4 + 0x40, 0x1002U);
                } else {
                    M2C_FIELD(temp_r3_4, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x54), temp_r3_4, 0U, temp_r3_4 + 0x40, 0x19FFU);
                    M2C_FIELD(temp_r3_4, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_4, u16 *, 0xC8) | 0x2000);
                }
                M2C_FIELD(temp_r3_4, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
            } else {
                M2C_FIELD(temp_r3_4, s16 *, 0xDC) = -1;
            }
            M2C_FIELD(temp_r3_4, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
            M2C_FIELD(temp_r3_4, s8 *, 0xCC) = 0x11;
        }
        if (temp_r3_4 != 0) {
            M2C_FIELD(temp_r3_4, M2C_UNK **, 0x20) = (int *) (&fn_18_49B4);
        }
        phi_r28 = 0;
        do {
            phi_r30 = NULL;
            if ((s32) (phi_r28 + 0xD) < 0x13) {
                temp_ret_5 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x110);
                temp_r3_5 = temp_ret_5;
                phi_r30 = (void *) temp_r3_5;
                if (temp_r3_5 != 0) {
                    fn_8002010C(temp_r3_5, 4U, (*( f32 *)(void *)&(temp_ret_5)), ((s32)0));
                    temp_r0 = phi_r28 + 0xD;
                    M2C_FIELD(temp_r3_5, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
                    M2C_FIELD(temp_r3_5, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
                    if (temp_r0 < 0x13) {
                        temp_r4 = (u8 *)&lbl_18_data_14 + (temp_r0 * 0x14);
                        temp_r0_2 = M2C_FIELD(temp_r4, s32 *, 0);
                        if (temp_r0_2 >= 0) {
                            M2C_FIELD(temp_r3_5, s32 *, 0xA8) = temp_r0_2;
                        } else {
                            M2C_FIELD(temp_r3_5, s32 *, 0xA8) = 0;
                            M2C_FIELD(temp_r3_5, M2C_UNK **, 0x2C) = NULL;
                            M2C_FIELD(temp_r3_5, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_5, u16 *, 6) & 0xFFFE);
                        }
                        M2C_FIELD(temp_r3_5, f32 *, 0x80) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
                        M2C_FIELD(temp_r3_5, f32 *, 0x84) = (f32) M2C_FIELD(temp_r4, f32 *, 0xC);
                        M2C_FIELD(temp_r3_5, f32 *, 0x88) = (f32) M2C_FIELD(temp_r4, f32 *, 0x10);
                        M2C_FIELD(temp_r3_5, s32 *, 0x98) = 0;
                        M2C_FIELD(temp_r3_5, s32 *, 0x94) = 0;
                        M2C_FIELD(temp_r3_5, s32 *, 0x90) = 0;
                        M2C_FIELD(temp_r3_5, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_5, u8 *, 0xB0) | 0x80);
                        temp_r3_6 = M2C_FIELD(temp_r4, s32 *, 4);
                        if (temp_r3_6 >= 0) {
                            if (temp_r3_6 == 0x20D) {
                                M2C_FIELD(temp_r3_5, s16 *, 0xDC) = fn_80067D2C((u32) temp_r3_6, temp_r3_5, 0U, temp_r3_5 + 0x40, 0x1002U);
                            } else {
                                M2C_FIELD(temp_r3_5, s16 *, 0xDC) = fn_80067D2C((u32) temp_r3_6, temp_r3_5, 0U, temp_r3_5 + 0x40, 0x19FFU);
                                M2C_FIELD(temp_r3_5, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_5, u16 *, 0xC8) | 0x2000);
                            }
                            M2C_FIELD(temp_r3_5, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
                        } else {
                            M2C_FIELD(temp_r3_5, s16 *, 0xDC) = -1;
                        }
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
                        M2C_FIELD(temp_r3_5, s8 *, 0xCC) = 0x11;
                    }
                }
            }
            if (phi_r30 != NULL) {
                M2C_FIELD(phi_r30, s32 *, 0x90) = 0xE38;
                M2C_FIELD(phi_r30, s32 *, 0x100) = (s32) M2C_FIELD(M2C_FIELD(phi_r30, void **, 0x10), s32 *, 0x10);
                M2C_FIELD(phi_r30, s8 *, 0x104) = phi_r28;
                M2C_FIELD(phi_r30, M2C_UNK **, 0x20) = (int *) (&fn_18_51D0);
            }
            temp_r28 = phi_r28 + 1;
            phi_r28 = temp_r28;
        } while (temp_r28 < 6);
        phi_r29 = 0;
        do {
            temp_ret_6 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x120);
            temp_r3_7 = temp_ret_6;
            if (temp_r3_7 != 0) {
                fn_8002010C(temp_r3_7, 4U, (*( f32 *)(void *)&(temp_ret_6)), ((s32)0));
                M2C_FIELD(temp_r3_7, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
                M2C_FIELD(temp_r3_7, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
                if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0) >= 0) {
                    M2C_FIELD(temp_r3_7, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0);
                } else {
                    M2C_FIELD(temp_r3_7, s32 *, 0xA8) = 0;
                    M2C_FIELD(temp_r3_7, M2C_UNK **, 0x2C) = NULL;
                    M2C_FIELD(temp_r3_7, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_7, u16 *, 6) & 0xFFFE);
                }
                M2C_FIELD(temp_r3_7, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 8);
                M2C_FIELD(temp_r3_7, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0xC);
                M2C_FIELD(temp_r3_7, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x10);
                M2C_FIELD(temp_r3_7, s32 *, 0x98) = 0;
                M2C_FIELD(temp_r3_7, s32 *, 0x94) = 0;
                M2C_FIELD(temp_r3_7, s32 *, 0x90) = 0;
                M2C_FIELD(temp_r3_7, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_7, u8 *, 0xB0) | 0x80);
                if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) >= 0) {
                    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) == 0x20D) {
                        M2C_FIELD(temp_r3_7, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3_7, 0U, temp_r3_7 + 0x40, 0x1002U);
                    } else {
                        M2C_FIELD(temp_r3_7, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3_7, 0U, temp_r3_7 + 0x40, 0x19FFU);
                        M2C_FIELD(temp_r3_7, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_7, u16 *, 0xC8) | 0x2000);
                    }
                    M2C_FIELD(temp_r3_7, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
                } else {
                    M2C_FIELD(temp_r3_7, s16 *, 0xDC) = -1;
                }
                M2C_FIELD(temp_r3_7, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
                M2C_FIELD(temp_r3_7, s8 *, 0xCC) = 0x11;
            }
            if (temp_r3_7 != 0) {
                if (phi_r29 == 0) {
                    fn_18_49F0(temp_r3_7, 9, (phi_r29 & 0xFF), 0, 0, lbl_18_rodata_74);
                } else {
                    temp_f3 = lbl_18_rodata_90 * (lbl_18_rodata_140 * (f32) (phi_r29 - 1));
                    M2C_FIELD(temp_r3_7, s32 *, 0x94) = (s32) (temp_f3 / lbl_18_rodata_118);
                    fn_18_49F0(temp_r3_7, 0xA, (u8) phi_r29, 0, 0x2000, lbl_18_rodata_144 * (f32) phi_r29, temp_f3);
                }
            }
            temp_r29 = phi_r29 + 1;
            phi_r29 = temp_r29;
        } while (temp_r29 < 8);
    }
}
