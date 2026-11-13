#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029BD9C;
extern s32 lbl_80385BDC;
extern s32 lbl_80385BE4;
extern s32 lbl_80385C18;
extern s32 lbl_80385C20;
extern s32 lbl_80385C24;
extern s32 lbl_80385C28;

u32 fn_80018B30(u32 arg0) {
    M2C_UNK sp8;
    M2C_UNK *var_r10;
    M2C_UNK *var_r10_2;
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r28;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r30;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r8;
    s32 var_r8_2;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 var_ctr;
    u32 var_ctr_3;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;
    void *temp_r9_5;
    void *temp_r9_6;

    f32 __m2c_bw1;
    u8 *sp2C;
    u8 *sp40;
    u8 *sp24;
    __typeof__(fn_8001A598((s32) arg0, &sp8)) __m2c_bw2;
    __typeof__(fn_8001B220(lbl_80385C20, temp_r28, (u32) sp24 + (sp2C + 0xFFCE0000), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw3;
    __typeof__(fn_8001B220(lbl_80385C20, temp_r28 + sp24, sp2C, lbl_80385BDC, sp24, ((s32)0), ((s32)0))) __m2c_bw4;
    __typeof__(fn_8018D11C((s32) (u16) M2C_FIELD(&lbl_8029BD9C, s32 *, 0), 3)) __m2c_bw5;
    if ((s32) lbl_80385C18 <= 0) {
        return -1U;
    }
    var_r30 = 0;
    __m2c_bw2 = (fn_8001A598((s32) arg0, &sp8));
    __m2c_bw1 = (fn_8001747C((*( f32 *)(void *)&__m2c_bw2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if ((u32) sp40 == 3) {
        if ((s32) lbl_80385C24 != 0) {
            temp_r28 = lbl_80385BDC + lbl_80385BE4;
            if ((s32) ((u32) sp24 + sp2C) > 0x320000) {
                fn_8001B220(lbl_80385C20, temp_r28 + (u32) sp24, 0x320000 - (u32) sp24, lbl_80385BDC, sp24, ((s32)0), ((s32)0));
                __m2c_bw3 = (fn_8001B220(lbl_80385C20, temp_r28, (u32) sp24 + (sp2C + 0xFFCE0000), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                var_f1 = (*( f32 *)(void *)&__m2c_bw3);
            } else {
                __m2c_bw4 = (fn_8001B220(lbl_80385C20, temp_r28 + sp24, sp2C, lbl_80385BDC, sp24, ((s32)0), ((s32)0)));
                var_f1 = (*( f32 *)(void *)&__m2c_bw4);
            }
            temp_r0 = lbl_80385C24 - (u32) sp2C;
            lbl_80385C20 += (int) sp2C;
            lbl_80385C24 = temp_r0;
            if (temp_r0 <= 0) {
                __m2c_bw5 = (fn_8018D11C((s32) (u16) M2C_FIELD(&lbl_8029BD9C, s32 *, 0), 3));
                var_f1 = (*( f32 *)(void *)&__m2c_bw5);
                var_r8 = 0;
                lbl_80385C24 = 0;
                if ((s32) lbl_80385C18 > 0) {
                    temp_r4 = lbl_80385C18 - 1;
                    var_r10 = &lbl_8029BD9C;
                    var_r3 = temp_r4;
                    if (temp_r4 > 0) {
                        temp_r0_2 = (u32) temp_r4 >> 1U;
                        var_ctr = temp_r0_2;
                        if (temp_r0_2 != 0) {
                            do {
                                temp_r5 = (var_r8 + 1) * 0x1C;
                                temp_r6 = var_r8 + 2;
                                var_r8 += 2;
                                temp_r9 = (u8 *)&lbl_8029BD9C + temp_r5;
                                M2C_FIELD(var_r10, s32 *, 0) = (s32) M2C_FIELD(temp_r9, s32 *, 0);
                                M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9, s32 *, 4);
                                M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9, s32 *, 8);
                                M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9, s32 *, 0xC);
                                M2C_FIELD(var_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9, s32 *, 0x10);
                                M2C_FIELD(var_r10, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9, s32 *, 0x14);
                                temp_r9_2 = (u8 *)&lbl_8029BD9C + (temp_r6 * 0x1C);
                                M2C_FIELD(var_r10, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9, s32 *, 0x18);
                                M2C_FIELD(var_r10, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0);
                                M2C_FIELD(var_r10, s32 *, 0x20) = (s32) M2C_FIELD(temp_r9_2, s32 *, 4);
                                M2C_FIELD(var_r10, s32 *, 0x24) = (s32) M2C_FIELD(temp_r9_2, s32 *, 8);
                                M2C_FIELD(var_r10, s32 *, 0x28) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0xC);
                                M2C_FIELD(var_r10, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x10);
                                M2C_FIELD(var_r10, s32 *, 0x30) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x14);
                                M2C_FIELD(var_r10, s32 *, 0x34) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x18);
                                var_r10 += 0x38;
                                var_ctr -= 1;
                            } while (var_ctr != 0);
                            var_r3 &= 1;
                            if (var_r3 != 0) {
                                goto block_13;
                            }
                        } else {
block_13:
                            var_ctr_2 = var_r3;
                            do {
                                temp_r6_2 = var_r8 + 1;
                                var_r8 += 1;
                                temp_r9_3 = (u8 *)&lbl_8029BD9C + (temp_r6_2 * 0x1C);
                                M2C_FIELD(var_r10, s32 *, 0) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0);
                                M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9_3, s32 *, 4);
                                M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9_3, s32 *, 8);
                                M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0xC);
                                M2C_FIELD(var_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x10);
                                M2C_FIELD(var_r10, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x14);
                                M2C_FIELD(var_r10, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x18);
                                var_r10 += 0x1C;
                                var_ctr_2 -= 1;
                            } while (var_ctr_2 != 0);
                        }
                    }
                    lbl_80385C18 = temp_r4;
                }
            }
        }
    } else {
        var_r30 = -1;
        lbl_80385C28 = 0x20;
    }
    if (var_r30 != 0) {
        fn_8001A658(M2C_FIELD(&lbl_8029BD9C, s32 *, 0x18), (s32) (u32) (u64) fn_8001747C(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        if ((s32) lbl_80385C18 > 0) {
            temp_r4_2 = lbl_80385C18 - 1;
            var_r8_2 = 0;
            var_r10_2 = &lbl_8029BD9C;
            var_r3_2 = temp_r4_2;
            if (temp_r4_2 > 0) {
                temp_r0_3 = (u32) temp_r4_2 >> 1U;
                var_ctr_3 = temp_r0_3;
                if (temp_r0_3 != 0) {
                    do {
                        temp_r5_2 = (var_r8_2 + 1) * 0x1C;
                        temp_r6_3 = var_r8_2 + 2;
                        var_r8_2 += 2;
                        temp_r9_4 = (u8 *)&lbl_8029BD9C + temp_r5_2;
                        M2C_FIELD(var_r10_2, s32 *, 0) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0);
                        M2C_FIELD(var_r10_2, s32 *, 4) = (s32) M2C_FIELD(temp_r9_4, s32 *, 4);
                        M2C_FIELD(var_r10_2, s32 *, 8) = (s32) M2C_FIELD(temp_r9_4, s32 *, 8);
                        M2C_FIELD(var_r10_2, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0xC);
                        M2C_FIELD(var_r10_2, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0x10);
                        M2C_FIELD(var_r10_2, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0x14);
                        temp_r9_5 = (u8 *)&lbl_8029BD9C + (temp_r6_3 * 0x1C);
                        M2C_FIELD(var_r10_2, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0x18);
                        M2C_FIELD(var_r10_2, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0);
                        M2C_FIELD(var_r10_2, s32 *, 0x20) = (s32) M2C_FIELD(temp_r9_5, s32 *, 4);
                        M2C_FIELD(var_r10_2, s32 *, 0x24) = (s32) M2C_FIELD(temp_r9_5, s32 *, 8);
                        M2C_FIELD(var_r10_2, s32 *, 0x28) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0xC);
                        M2C_FIELD(var_r10_2, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0x10);
                        M2C_FIELD(var_r10_2, s32 *, 0x30) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0x14);
                        M2C_FIELD(var_r10_2, s32 *, 0x34) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0x18);
                        var_r10_2 += 0x38;
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                    var_r3_2 &= 1;
                    if (var_r3_2 != 0) {
                        goto block_23;
                    }
                } else {
block_23:
                    var_ctr_4 = var_r3_2;
                    do {
                        temp_r6_4 = var_r8_2 + 1;
                        var_r8_2 += 1;
                        temp_r9_6 = (u8 *)&lbl_8029BD9C + (temp_r6_4 * 0x1C);
                        M2C_FIELD(var_r10_2, s32 *, 0) = (s32) M2C_FIELD(temp_r9_6, s32 *, 0);
                        M2C_FIELD(var_r10_2, s32 *, 4) = (s32) M2C_FIELD(temp_r9_6, s32 *, 4);
                        M2C_FIELD(var_r10_2, s32 *, 8) = (s32) M2C_FIELD(temp_r9_6, s32 *, 8);
                        M2C_FIELD(var_r10_2, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9_6, s32 *, 0xC);
                        M2C_FIELD(var_r10_2, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9_6, s32 *, 0x10);
                        M2C_FIELD(var_r10_2, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9_6, s32 *, 0x14);
                        M2C_FIELD(var_r10_2, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9_6, s32 *, 0x18);
                        var_r10_2 += 0x1C;
                        var_ctr_4 -= 1;
                    } while (var_ctr_4 != 0);
                }
            }
            lbl_80385C18 = temp_r4_2;
        }
    }
    return (u32) var_r30;
}
