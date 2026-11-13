#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213CF0;
__declspec(section ".data") extern M2C_UNK lbl_802D270C;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern u8 *lbl_803861D8;
extern M2C_UNK *lbl_803861DC;
extern void *lbl_803861E0;
extern const f32 lbl_803894F0;
extern const f32 lbl_803894F4;
extern const f64 lbl_80389510;
extern const f64 lbl_80389518;
extern const f32 lbl_80389520;
extern f32 lbl_80389524;

u32 fn_800DA6DC(u32 arg0, u32 arg1) {
    s32 sp10;
    f32 spC;
    f32 sp8;
    M2C_UNK *var_r0;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5;
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f1;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    f64 var_f0;
    f64 var_f0_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 temp_ret_9;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r3_2;
    u8 temp_r6;
    void *temp_r31;
    void *temp_r3;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r4;
    void *temp_r4_2;
    u8 *temp_r5;

    __typeof__(fn_8015D484(0x4000U, (u32) temp_r4, (u32) var_r5, var_f1, ((s32)0), ((s32)0), ((s32)0), temp_f5, temp_f6, temp_f7, temp_f8)) __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    __typeof__(fn_8015D2A4(0x4000U, (u32) temp_r4, (u32) var_r5, var_f1, ((s32)0), ((s32)0), ((s32)0), temp_f5, temp_f6, temp_f7, temp_f8)) __m2c_bw4;
    f32 __m2c_bw5;
    if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x72) == 0) {
        var_r3 = &lbl_802FA0B0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) M2C_FIELD(&lbl_802FA2B0, f32 *, 0);
        var_f1 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 4) = (f32) M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 8) = (f32) M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) = (f32) lbl_803894F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = (f32) M2C_FIELD(&lbl_802FA2B0, f32 *, 4);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = (f32) M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) = (f32) lbl_803894F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = (f32) M2C_FIELD(&lbl_802FA2B0, f32 *, 8);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = var_f1;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) = (f32) lbl_803894F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = (f32) lbl_803894F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) = (f32) lbl_803894F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = (f32) lbl_803894F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x3C) = (f32) lbl_803894F4;
    } else {
        temp_r5 = lbl_803861D8 + 0x6C;
        temp_r3 = M2C_FIELD(lbl_803861D8, void **, 0x6C);
        temp_r6 = M2C_FIELD(temp_r3, u8 *, 7);
        temp_r4 = temp_r5 + M2C_FIELD(temp_r3, u8 *, 8);
        if (temp_r6 != 0) {
            var_r0 = (int *) (temp_r5 + temp_r6);
        } else {
            var_r0 = NULL;
        }
        var_r5 = var_r0;
        if (var_r0 == NULL) {
            var_r5 = &lbl_802D270C;
        }
        temp_f13 = M2C_FIELD(var_r5, f32 *, 0x20);
        temp_f12 = M2C_FIELD(var_r5, f32 *, 0x1C);
        temp_f11 = M2C_FIELD(var_r5, f32 *, 0x18);
        temp_f10 = M2C_FIELD(var_r5, f32 *, 0x14);
        temp_f9 = M2C_FIELD(var_r5, f32 *, 0x10);
        temp_f8 = M2C_FIELD(var_r5, f32 *, 0xC);
        temp_f7 = M2C_FIELD(var_r5, f32 *, 8);
        temp_f6 = M2C_FIELD(var_r5, f32 *, 4);
        temp_f5 = M2C_FIELD(var_r5, f32 *, 0);
        var_f1 = lbl_803894F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = temp_f5;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 4) = temp_f6;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 8) = temp_f7;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) = var_f1;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = temp_f8;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = temp_f9;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = temp_f10;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) = var_f1;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = temp_f11;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) = temp_f12;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = temp_f13;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) = var_f1;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = var_f1;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) = var_f1;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = var_f1;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x3C) = (f32) lbl_803894F4;
        temp_r0 = M2C_FIELD(lbl_803861E0, u8 *, 0x72);
        if ((s32) temp_r0 != 3) {
            if ((s32) temp_r0 < 3) {
                if ((s32) temp_r0 != 1) {
                    if ((s32) temp_r0 < 1) {

                    } else {
                        __m2c_bw1 = (fn_8015D484(0x4000U, (u32) temp_r4, (u32) var_r5, var_f1, ((s32)0), ((s32)0), ((s32)0), temp_f5, temp_f6, temp_f7, temp_f8));
                        var_f1 = (*( f32 *)(void *)&__m2c_bw1);
                    }
                }
            } else if ((s32) temp_r0 != 5) {
                if ((s32) temp_r0 < 5) {
                    temp_r3_2 = M2C_FIELD(lbl_803861DC, u8 *, 0x50);
                    if (temp_r3_2 != 0) {
                        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x77) != 0) {
                            temp_r3_3 = (void *) (arg0 + temp_r3_2);
                            var_f30 = M2C_FIELD(temp_r3_3, f32 *, 0);
                            var_f31 = M2C_FIELD(temp_r3_3, f32 *, 4);
                            var_f29 = M2C_FIELD(temp_r3_3, f32 *, 8);
                        } else {
                            temp_r3_4 = (void *) (arg0 + temp_r3_2);
                            temp_f0 = M2C_FIELD(temp_r3_4, f32 *, 4);
                            temp_f3 = M2C_FIELD(temp_r3_4, f32 *, 0);
                            temp_f4 = M2C_FIELD(temp_r3_4, f32 *, 8);
                            var_f30 = (temp_f7 * temp_f4) + ((temp_f5 * temp_f3) + (temp_f6 * temp_f0));
                            var_f31 = (temp_f10 * temp_f4) + ((temp_f8 * temp_f3) + (temp_f9 * temp_f0));
                            var_f29 = (temp_f13 * temp_f4) + ((temp_f11 * temp_f3) + (temp_f12 * temp_f0));
                        }
                        temp_ret = fn_8015F1BC(var_f30, var_f29, ((s32)0));
                        fn_8015D484(temp_ret, (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        temp_f2 = (var_f30 * var_f30) + (var_f29 * var_f29);
                        if (lbl_803894F0 == temp_f2) {
                            var_f0 = lbl_80389518;
                        } else {
                            var_f0 = (f64) temp_f2 * __frsqrte(temp_f2);
                        }
                        temp_ret_2 = fn_8015F1BC(-var_f31, (f32) var_f0, ((s32)0));
                        __m2c_bw2 = (fn_8015D2A4(temp_ret_2, (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                        var_f1 = (*( f32 *)(void *)&__m2c_bw2);
                    }
                }
            } else {
                temp_f1 = M2C_FIELD(arg1, f32 *, 4) - M2C_FIELD(temp_r4, f32 *, 4);
                temp_f29 = M2C_FIELD(arg1, f32 *, 0) - M2C_FIELD(temp_r4, f32 *, 0);
                temp_f3_2 = M2C_FIELD(arg1, f32 *, 8) - M2C_FIELD(temp_r4, f32 *, 8);
                temp_f30 = (temp_f3_2 * temp_f13) + ((temp_f29 * temp_f11) + (temp_f1 * temp_f12));
                temp_f29_2 = (temp_f3_2 * temp_f7) + ((temp_f29 * temp_f5) + (temp_f1 * temp_f6));
                temp_ret_3 = fn_8015F1BC(temp_f29_2, temp_f30, temp_f3_2);
                fn_8015D484(temp_ret_3, (u32) (u64) temp_ret_3, ((s32)0), (*( f32 *)(void *)&(temp_ret_3)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_f2_2 = (temp_f29_2 * temp_f29_2) + (temp_f30 * temp_f30);
                if (lbl_803894F0 == temp_f2_2) {
                    var_f0_2 = lbl_80389518;
                } else {
                    var_f0_2 = (f64) temp_f2_2 * __frsqrte(temp_f2_2);
                }
                temp_ret_4 = fn_8015F1BC(-((temp_f3_2 * temp_f10) + ((temp_f29 * temp_f8) + (temp_f1 * temp_f9))), (f32) var_f0_2, ((s32)0));
                __m2c_bw3 = (fn_8015D2A4(temp_ret_4, (u32) (u64) temp_ret_4, ((s32)0), (*( f32 *)(void *)&(temp_ret_4)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                var_f1 = (*( f32 *)(void *)&__m2c_bw3);
            }
        } else {
            __m2c_bw4 = (fn_8015D2A4(0x4000U, (u32) temp_r4, (u32) var_r5, var_f1, ((s32)0), ((s32)0), ((s32)0), temp_f5, temp_f6, temp_f7, temp_f8));
            var_f1 = (*( f32 *)(void *)&__m2c_bw4);
        }
        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x71) == 3) {
            sp8 = M2C_FIELD(&lbl_80213CF0, f32 *, 0);
            spC = M2C_FIELD(&lbl_80213CF0, f32 *, 4);
            sp10 = M2C_FIELD(&lbl_80213CF0, s32 *, 8);
            fn_8015CD34();
            temp_ret_5 = fn_800D7534(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015E050(temp_ret_5, (u32) (u64) temp_ret_5, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_5)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015EAE8(&sp8, &sp8);
            fn_8015CD98();
            fn_8015D2A4(0x4000U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_ret_6 = fn_8015F1BC(-sp8, spC, ((s32)0));
            __m2c_bw5 = (fn_8015D484(temp_ret_6, (u32) (u64) temp_ret_6, ((s32)0), (*( f32 *)(void *)&(temp_ret_6)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw5);
        }
        var_r3 = (M2C_UNK *) M2C_FIELD(lbl_803861E0, u8 *, 0x78);
        if (var_r3 != NULL) {
            temp_f1_2 = lbl_80389520 * (f32)(u32) var_r3;
            temp_ret_7 = fn_800DA2AC(arg0, (u32) (s32) (temp_f1_2 / lbl_80389524), arg1, ((s32)0), temp_f1_2, (f32) lbl_80389510, lbl_80389520, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_f1 = (*( f32 *)(void *)&(temp_ret_7));
            var_r3 = (int *) (temp_ret_7);
        }
    }
    var_r4 = lbl_803861DC;
    temp_r0_2 = M2C_FIELD(var_r4, u8 *, 0x52);
    if (temp_r0_2 != 0) {
        temp_r31 = (void *) (arg0 + temp_r0_2);
        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x73) == 2) {
            temp_r0_3 = M2C_FIELD(var_r4, u8 *, 0x50);
            if (temp_r0_3 != 0) {
                temp_r4_2 = (void *) (arg0 + temp_r0_3);
                temp_f4_2 = M2C_FIELD(temp_r4_2, f32 *, 4);
                temp_f5_2 = M2C_FIELD(temp_r4_2, f32 *, 0);
                temp_f4_3 = M2C_FIELD(temp_r4_2, f32 *, 8);
                temp_f3_3 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * temp_f4_3) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * temp_f5_2) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) * temp_f4_2));
                temp_ret_8 = fn_8015F1BC(-temp_f3_3, (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * temp_f4_3) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) * temp_f5_2) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * temp_f4_2)), temp_f3_3);
                M2C_FIELD(temp_r31, s16 *, 0) = temp_ret_8;
                temp_ret_9 = fn_8015D660(M2C_FIELD(temp_r31, s16 *, 0) + M2C_FIELD(temp_r31, s16 *, 2), (u32) (u64) temp_ret_8, ((s32)0), (*( f32 *)(void *)&(temp_ret_8)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_f1 = (*( f32 *)(void *)&(temp_ret_9));
                var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_9;
            } else {
                goto block_37;
            }
        } else {
block_37:
            if ((M2C_FIELD(temp_r31, s16 *, 0) + M2C_FIELD(temp_r31, s16 *, 2)) != 0) {
                temp_f6_2 = M2C_FIELD(temp_r31, f32 *, 4);
                temp_f7_2 = M2C_FIELD(temp_r31, f32 *, 8);
                temp_f9_2 = -temp_f6_2;
                temp_f8_2 = M2C_FIELD(&lbl_802FA0B0, f32 *, 4);
                temp_f10_2 = M2C_FIELD(&lbl_802FA0B0, f32 *, 8);
                M2C_FIELD(&lbl_802FA0B0, f32 *, 4) = (f32) ((temp_f7_2 * temp_f8_2) + (temp_f6_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14)));
                temp_f3_4 = (temp_f9_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0)) + (temp_f7_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10));
                var_f1 = (temp_f9_2 * temp_f8_2) + (temp_f7_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14));
                M2C_FIELD(&lbl_802FA0B0, f32 *, 8) = (f32) ((temp_f7_2 * temp_f10_2) + (temp_f6_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18)));
                M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) ((temp_f7_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0)) + (temp_f6_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10)));
                M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = temp_f3_4;
                M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = var_f1;
                M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = (f32) ((temp_f9_2 * temp_f10_2) + (temp_f7_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18)));
            }
        }
        var_r3 = lbl_803861DC;
        if (M2C_FIELD(var_r3, s32 *, 0x1C) & 2) {
            var_r3 = (int *) (fn_8015D2A4((u32) M2C_FIELD(temp_r31, s16 *, 2), (u32) var_r4, ((s32)0), var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        }
    }
    return (u32) var_r3;
}
