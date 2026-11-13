#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_13_241C();                               /* extern */
M2C_UNK fn_13_298C(s32);                            /* extern */
M2C_UNK fn_13_CF0(void *, M2C_UNK *);               /* extern */
M2C_UNK fn_80057E9C();                              /* extern */
M2C_UNK fn_800C29C4();                              /* extern */
extern void fn_13_234();
__declspec(section ".data") extern u32 lbl_13_bss_0;
__declspec(section ".data") extern M2C_UNK lbl_13_data_0;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_110;
__declspec(section ".data") extern f32 lbl_13_rodata_128;
__declspec(section ".data") extern f32 lbl_13_rodata_130;
__declspec(section ".data") extern const f32 lbl_13_rodata_134;
__declspec(section ".data") extern f32 lbl_13_rodata_138;
__declspec(section ".data") extern f32 lbl_13_rodata_13C;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2D20;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_13_4B0(void *arg0) {
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 *var_r30;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r3_2;
    s32 var_r0;
    u32 temp_r29;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 temp_r0_7;
    void *temp_r3;
    void *temp_r4;
    void *temp_r4_2;

    fn_8001DCD4();
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14C) != 0) {
        fn_8001D398(7);
        return;
    }
    if ((u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) == 0) {
        M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) = (s32) (M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) + 1);
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        if (((u32) lbl_13_bss_0 != 0U) && (fn_8001AF34() <= 0) && (fn_80059138(0x1000U) != 0)) {
            fn_80057E9C();
        }
        if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
            temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
            if (temp_r0 != 3) {
                if (temp_r0 < 3) {
                    if (temp_r0 != 1) {
                        if (temp_r0 < 1) {
                            if (temp_r0 < 0) {
                                return;
                            }
                            temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x38);
                            if (temp_r0_2 != 1) {
                                if (1 > temp_r0_2) {
                                    if (temp_r0_2 < 0) {
                                        return;
                                    }
                                    fn_8001D398(1);
                                    M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) = 0;
                                    fn_13_CF0(arg0, &lbl_802A2B60);
                                    fn_8003E878(0);
                                    fn_8003E828(0U);
                                    fn_8010C758();
                                    fn_80114454();
                                    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                                    goto block_24;
                                }
                            } else {
block_24:
                                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 3U) {
                                    fn_80107118((s32) &lbl_13_rodata_128, (s32) (u32) (u64) fn_8010712C((u32) M2C_FIELD(&lbl_802A2B60, s16 *, 0x150)));
                                    fn_8003E878(1);
                                    fn_8001D398(4);
                                    fn_8001D398(5);
                                    M2C_FIELD(arg0, s32 *, 0x34) = 1;
                                    M2C_FIELD(arg0, s32 *, 0x38) = 0;
                                }
                            }
                        } else {
                            temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x38);
                            if (temp_r0_3 != 1) {
                                if (temp_r0_3 < 1) {
                                    if (temp_r0_3 < 0) {
                                        return;
                                    }
                                    fn_13_241C();
                                    if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) <= 0) {
                                        fn_8008FD50(6, 2);
                                    }
                                    fn_800C29C4();
                                    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_13_rodata_128;
                                    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                                    goto block_61;
                                }
                                if (temp_r0_3 < 3) {
                                    if (fn_8003DBDC(M2C_FIELD(arg0, void **, 0x48)) != 0U) {
                                        fn_8001E04C();
                                        fn_8003E828(0U);
                                        M2C_FIELD(&lbl_802A2B60, u8 *, 0x173) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x173) | 2);
                                        if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) > 0) {
                                            M2C_FIELD(&lbl_802A2D20, u8 *, 0) = (u8) (M2C_FIELD(&lbl_802A2D20, u8 *, 0) - 1);
                                            M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) = 0U;
                                            fn_80177900(3U);
                                            M2C_FIELD(arg0, s32 *, 0x34) = 3;
                                            M2C_FIELD(arg0, s32 *, 0x38) = 0;
                                            return;
                                        }
                                        M2C_FIELD(&lbl_802A2D20, s8 *, 1) = 1;
                                        M2C_FIELD(arg0, s32 *, 0x34) = 4;
                                        M2C_FIELD(arg0, s32 *, 0x38) = 0;
                                    }
                                }
                            } else {
block_61:
                                M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) + lbl_80385B08);
                                if (M2C_FIELD(arg0, f32 *, 0x3C) > lbl_13_rodata_138) {
                                    temp_r4 = M2C_FIELD(arg0, void **, 0x48);
                                    if (temp_r4 != NULL) {
                                        fn_8003CFD0((u32) &lbl_802B2900, (u32) temp_r4);
                                        M2C_FIELD(arg0, void **, 0x48) = NULL;
                                    }
                                    M2C_FIELD(arg0, void **, 0x48) = (void *) (fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), 0U, 0xFFU, 1U, lbl_13_rodata_13C, ((s32)0), ((s32)0), ((s32)0)));
                                    M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = (u16) (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) | 0x400);
                                    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                                }
                            }
                        }
                    } else {
                        temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x38);
                        if (temp_r0_4 != 1) {
                            if (temp_r0_4 < 1) {
                                if (temp_r0_4 < 0) {
                                    return;
                                }
                                fn_8003E828(1U);
                                lbl_13_bss_0 = 1U;
                                temp_r4_2 = M2C_FIELD(arg0, void **, 0x48);
                                if (temp_r4_2 != NULL) {
                                    fn_8003CFD0((u32) &lbl_802B2900, (u32) temp_r4_2);
                                    M2C_FIELD(arg0, void **, 0x48) = NULL;
                                }
                                M2C_FIELD(arg0, void **, 0x48) = (void *) (fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), 0xFFU, 0U, 1U, lbl_13_rodata_130, ((s32)0), ((s32)0), ((s32)0)));
                                fn_8001D4F8();
                                M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) = 0U;
                                M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0);
                                M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                                goto block_33;
                            }
                        } else {
block_33:
                            temp_r3 = M2C_FIELD(arg0, void **, 0x48);
                            if ((temp_r3 != NULL) && (fn_8003DBDC(temp_r3) != 0U)) {
                                fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(arg0, void **, 0x48));
                                M2C_FIELD(arg0, void **, 0x48) = NULL;
                            }
                            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5) {
                                temp_f1 = M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) + lbl_80385B08;
                                M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = temp_f1;
                                if (temp_f1 > lbl_13_rodata_134) {
                                    M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = (f32) lbl_13_rodata_134;
                                }
                                temp_f1_2 = M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) - lbl_80385B08;
                                M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = temp_f1_2;
                                if (temp_f1_2 < lbl_13_rodata_128) {
                                    M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) lbl_13_rodata_128;
                                }
                                lbl_13_bss_0 = 1U;
                                return;
                            }
                            lbl_13_bss_0 = 0U;
                            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 6U) {
                                if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) != 0) {
                                    M2C_FIELD(arg0, s32 *, 0x34) = 2;
                                    M2C_FIELD(arg0, s32 *, 0x38) = 0;
                                    return;
                                }
                                M2C_FIELD(arg0, s32 *, 0x34) = 5;
                                M2C_FIELD(arg0, s32 *, 0x38) = 0;
                            }
                        }
                    }
                } else if (temp_r0 != 5) {
                    if (temp_r0 < 5) {
                        temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x38);
                        if (temp_r0_5 != 1) {
                            if (temp_r0_5 < 1) {
                                if (temp_r0_5 < 0) {
                                    return;
                                }
                                M2C_FIELD(&lbl_802A2D20, s8 *, 0xAE) = 0;
                                M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = (u16) (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) | 0x400);
                                fn_801143CC();
                                M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                                goto block_89;
                            }
                        } else {
block_89:
                            if (fn_8011442C() == 0) {
                                fn_8001D398(7);
                            }
                        }
                    }
                } else {
                    temp_r0_6 = M2C_FIELD(arg0, s32 *, 0x38);
                    if ((temp_r0_6 != 1) && (temp_r0_6 < 1)) {
                        if (temp_r0_6 < 0) {
                            return;
                        }
                        temp_f1_3 = M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) - lbl_80385B08;
                        M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = temp_f1_3;
                        ((s32)0);
                        if (temp_f1_3 == lbl_13_rodata_128) {
                            M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = (f32) lbl_13_rodata_128;
                            fn_8001D398(7);
                            M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                        }
                    }
                }
            } else {
                temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x38);
                if (temp_r3_2 != 0) {
                    if ((temp_r3_2 >= 0) && (temp_r3_2 < 4)) {
                        M2C_FIELD(arg0, s32 *, 0x38) = (s32) (temp_r3_2 + 1);
                        return;
                    }
                    M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) = 0U;
                    fn_13_298C(M2C_FIELD(&lbl_802A2B60, s32 *, 0x180));
                    var_r4 = &lbl_802A2B60;
                    var_r3 = &lbl_802A2B60;
                    temp_r29 = M2C_FIELD(&lbl_802A2B60, u32 *, 0x17C);
                    if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) >= 0) {
                        fn_8001D458(0, (s32) &lbl_802A2B60, ((s32)0));
                        M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0);
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 2) {
                            var_r0 = 0;
                            var_r30 = (int *) (fn_80055430(M2C_FIELD(&lbl_802A2B60, s32 *, 0x188), 0));
                        } else {
                            var_r30 = (int *) (fn_80055430(M2C_FIELD(&lbl_802A2B60, s32 *, 0x188), 1));
                            temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) var_r30, -1, 0xD0);
                            temp_r3_3 = temp_ret;
                            if (temp_r3_3 != 0) {
                                fn_8002010C(temp_r3_3, 1U, M2C_BITWISE(f32, temp_ret), ((s32)0));
                                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_13_234);
                                M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0x1F96;
                                M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_13_data_0, f32 *, 0);
                                M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_13_data_0, f32 *, 4);
                                M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_13_data_0, f32 *, 8);
                                M2C_FIELD(temp_r3_3, s32 *, 0x90) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 0);
                                M2C_FIELD(temp_r3_3, s32 *, 0x94) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 4);
                                M2C_FIELD(temp_r3_3, s32 *, 0x98) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 8);
                                M2C_FIELD(temp_r3_3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 0xB0) | 0x80);
                                M2C_FIELD(temp_r3_3, s32 **, 0xC0) = var_r30;
                                if (var_r30 != NULL) {
                                    M2C_FIELD(temp_r3_3, s32 *, 0xC4) = (s32) *var_r30;
                                }
                            }
                            var_r0 = 1;
                        }
                        temp_ret_2 = fn_80040EFC(0, fn_80079250(temp_r29, 0U, 0U, (u32) ((u8 *)&lbl_13_rodata_110 + (var_r0 * 0xC)), (u32) &lbl_802A2B50, (u32) var_r30));
                        var_r3 = (int *) (temp_ret_2);
                        var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_2;
                    }
                    fn_800B4028((u32) var_r3, (u32) var_r4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8010C758();
                    fn_80114454();
                    fn_8007323C(1U, M2C_BITWISE(f32, fn_8007323C(0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0));
                    fn_80177900(3U);
                    fn_8001D398(4);
                    fn_8001D398(5);
                    M2C_FIELD(arg0, s32 *, 0x34) = 1;
                    M2C_FIELD(arg0, s32 *, 0x38) = 0;
                    return;
                }
                fn_8003CE84((u32) &lbl_802B2900, (u32) M2C_FIELD(&lbl_802A2B60, s32 *, 0x188));
                fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C));
                fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x190));
                fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x184));
                temp_r0_7 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x173) & ~1;
                M2C_FIELD(&lbl_802A2B60, u8 *, 0x173) = temp_r0_7;
                M2C_FIELD(&lbl_802A2B60, u8 *, 0x173) = (u8) (temp_r0_7 & 0xFFFFFFFD);
                fn_80107118((s32) &lbl_13_rodata_128, (s32) (u32) (u64) fn_8010712C((u32) M2C_FIELD(&lbl_802A2B60, s16 *, 0x150)));
                fn_80073C40();
                M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
            }
        }
    }
}
