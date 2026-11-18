#include "types.h"

extern s32 fn_8_2B64();                        /* extern */
extern f32 fn_8_2DA58();           /* extern */
extern f32 fn_8_37880();                /* extern */
extern M2C_UNK fn_8_3B7D8(); /* extern */
extern f32 fn_8_4A0E0();              /* extern */
u8 *fn_8_4AB4(M2C_UNK);                           /* extern */
extern M2C_UNK fn_8_4AFDC(); /* extern */
extern M2C_UNK fn_8_7634();                /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u8 *lbl_8_bss_24;
extern u8 *lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1BD8;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_AB1;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B2C;

s32 fn_8_45238(u8 *arg0, u8 *arg1, u8 *arg2) {
    u32 sp18;
    u32 __attribute__((aligned(16))) sp38;
    u32 spC;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s8 sp44;
    s32 sp40;
    M2C_UNK *sp3C;
    s32 sp34;
    M2C_UNK *sp30;
    M2C_UNK *sp2C;
    u8 **sp28;
    M2C_UNK *sp24;
    u8 **sp20;
    M2C_UNK sp1C;
    u8 sp14;
    M2C_UNK sp10;
    u8 sp8;
    M2C_UNK **temp_r27;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_8;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_9;
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_2;
    M2C_UNK *var_r28;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_ret;
    f32 var_f1;
    s32 temp_cr0_eq;
    s32 temp_r30_2;
    s32 temp_r3_2;
    s32 temp_ret_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r7;
    s32 var_r8;
    u32 temp_r30;
    u32 temp_r3_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_ret_3;
    u32 var_ctr;
    u8 **temp_r3_7;
    u8 *temp_r29;
    u8 *temp_r3_4;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    temp_r5 = M2C_FIELD(arg2, M2C_UNK **, 4);
    sp2C = temp_r5;
    sp28 = M2C_FIELD(arg2, u8 ***, 0);
    if (temp_r5 != 0) {
        *temp_r5 += 1;
    }
    temp_ret = fn_8_2DA58(arg0, arg1, &sp28);
    temp_f1 = temp_ret;
    var_r4 = sp2C;
    if (var_r4 != 0) {
        temp_r0 = (int *)(*var_r4 - 1);
        *var_r4 = (int)(temp_r0);
        if (temp_r0 == 0) {
            if (sp2C != 0) {
                temp_r3 = sp2C - 0x10;
                if ((s32) temp_r3 & 0xF) {
                    var_r4 = (M2C_UNK *) (u32) (u64) fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1);
                } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                    var_r4 = (M2C_UNK *) (u32) (u64) fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1);
                } else if ((u32)(sp2C) >= (u32) lbl_8_bss_10) {
                    if ((u32)(sp2C) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                        goto block_11;
                    }
                    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK ***, 4);
                    if (temp_r4 != 0) {
                        *temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
                    }
                    temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
                    if (temp_r4_2 != 0) {
                        M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3) {
                        lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3, M2C_UNK **, 0));
                    }
                    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
                    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3 + var_r6)) {
                        var_r4 = (int *)(&lbl_8_bss_1C);
                        lbl_8_bss_18 = (unsigned int)(temp_r3);
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
                        }
                        M2C_FIELD(temp_r3, M2C_UNK ***, 4) = 0;
                        var_r4 = (int *)(&lbl_8_bss_28);
                        M2C_FIELD(temp_r3, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                        lbl_8_bss_28 = (unsigned char *)(temp_r3);
                    } else {
                        M2C_FIELD(temp_r3, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7 * 4)));
                        var_r4 = (M2C_UNK *) lbl_8_bss_24;
                        var_r4[M2C_FIELD(temp_r3, u32 *, 8)] = (int)(temp_r3);
                    }
                } else {
block_11:
                    var_r4 = (M2C_UNK *) (u32) (u64) fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1);
                }
            }
            if (sp28 != 0) {
                var_r4 = (M2C_UNK *) (u32) M2C_FIELD(*sp28, u64 (*)(M2C_UNK), 8)(1);
            }
        }
        sp2C = 0;
        sp28 = 0;
    }
    if ((*( u8 *)(u8 *)&(temp_ret)) != 0) {
        return 1;
    }
    if ((s32) M2C_FIELD(arg1, s32 *, 4) == -1) {
        var_r28 = M2C_FIELD(M2C_FIELD(arg1, u8 **, 0xC), M2C_UNK **, 8);
        if (var_r28 == 0) {
            var_r28 = &lbl_8_rodata_AB1;
        }
    } else {
        temp_ret_2 = fn_8_2B64(M2C_FIELD(M2C_FIELD(arg1, u8 **, 0), s32 *, 4), 7);
        var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_2;
        var_r28 = (int *)(temp_ret_2);
    }
    sp34 = 0;
    temp_ret_3 = strlen((s32) var_r28, (s32) var_r4);
    temp_f1_2 = (*( f32 *)(u8 *)&(temp_ret_3));
    var_r7 = (int)(lbl_8_bss_24);
    temp_r30 = temp_ret_3;
    var_r6_2 = 0;
    var_r8 = lbl_8_bss_30;
    var_ctr = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 > 0U) {
        do {
            var_r3 = (int *)(*(u32 *)var_r7);
            var_r5 = 0;
loop_39:
            if (var_r3 != 0) {
                var_r3 = (int *)(*var_r3);
                var_r5 += 1;
                goto loop_39;
            }
            var_r7 += 4;
            temp_r3_2 = 1 << (var_r8 + 1);
            var_r8 += 1;
            var_r6_2 += (temp_r3_2 + 0x10) * var_r5;
            var_ctr -= 1;
        } while (var_ctr != 0U);
    }
    if ((u32)(temp_r30) > (u32)((u8 *) (var_r6_2 + (lbl_8_bss_1C - 1)))) {
        fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B2C, temp_f1_2);
        abort();
    }
    sp14 = sp18;
    fn_8_4AFDC(&sp30, (s32) var_r28, var_r28 + temp_r30, &sp1C, &sp14);
    sp3C = &lbl_8_data_1334;
    temp_r27 = &sp3C + 0x1C;
    sp3C = &lbl_8_data_128C;
    sp40 = 0;
    sp3C = &lbl_8_data_1D68;
    sp44 = 1;
    sp48 = 0;
    sp4C = -1;
    sp50 = 0;
    sp54 = 0;
    M2C_FIELD(temp_r27, s32 *, 4) = sp34;
    fn_8_3B7D8(&sp10, temp_r27, -1, 1, &lbl_8_data_1D68, 0);
    sp8 = spC;
    fn_8_4AFDC(temp_r27, sp38, sp38 + sp30, &sp10, &sp8);
    temp_r30_2 = M2C_FIELD(sp3C, s32 (*)(M2C_UNK **), 0x60)(&sp3C);
    temp_f1_3 = fn_8_37880(&sp3C, -1);
    temp_cr0_eq = (u32) sp38 == 0U;
    if (temp_cr0_eq == 0) {
        if (temp_cr0_eq == 0) {
            temp_r3_3 = sp38 - 0x10;
            if (temp_r3_3 & 0xF) {
                fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_3);
            } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_3);
            } else if ((u32) sp38 >= (u32) lbl_8_bss_10) {
                if ((u32) sp38 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                    goto block_51;
                }
                temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                if (temp_r4_3 != 0) {
                    *temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                }
                temp_r4_4 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                if (temp_r4_4 != 0) {
                    M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                }
                if ((u32)((M2C_UNK *) lbl_8_bss_2C) == (u32)(temp_r3_3)) {
                    lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_3, M2C_UNK **, 0));
                }
                temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
                var_r6_3 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                    var_r6_3 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if (lbl_8_bss_18 == (u32) ((unsigned int)(temp_r3_3 + var_r6_3))) {
                    lbl_8_bss_18 = (unsigned int)(temp_r3_3);
                    lbl_8_bss_1C += var_r6_3;
                } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                    if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                        M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = (M2C_UNK *) temp_r3_3;
                    }
                    M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = 0;
                    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                    lbl_8_bss_28 = (unsigned char *)(temp_r3_3);
                } else {
                    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (M2C_UNK *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
                    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
                }
            } else {
block_51:
                fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_3);
            }
        }
    }
    temp_r3_4 = fn_8_4AB4(8);
    if (temp_r3_4 != 0) {
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_4, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_1BD8;
    }
    fn_8_7634(&sp20, temp_r3_4);
    var_f1 = fn_8_4A0E0(arg0 + 0x18, temp_r30_2 + 1, &sp20);
    if (sp24 != 0) {
        temp_r0_2 = (int *)(*sp24 - 1);
        *sp24 = (int)(temp_r0_2);
        if (temp_r0_2 == 0) {
            if (sp24 != 0) {
                temp_r3_5 = sp24 - 0x10;
                if ((s32) temp_r3_5 & 0xF) {
                    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
                    var_f1 = (*( f32 *)(u8 *)&__m2c_bw1);
                } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
                    var_f1 = (*( f32 *)(u8 *)&__m2c_bw2);
                } else if ((u32)(sp24) >= (u32) lbl_8_bss_10) {
                    if ((u32)(sp24) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                        goto block_78;
                    }
                    temp_r4_5 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                    if (temp_r4_5 != 0) {
                        *temp_r4_5 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                    }
                    temp_r4_6 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                    if (temp_r4_6 != 0) {
                        M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_5) {
                        lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_5, M2C_UNK **, 0));
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_5, u32 *, 8);
                    var_r6_4 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        var_r6_4 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_5 + var_r6_4)) {
                        lbl_8_bss_18 = (unsigned int)(temp_r3_5);
                        lbl_8_bss_1C += var_r6_4;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
                        }
                        M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = 0;
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                        lbl_8_bss_28 = (unsigned char *)(temp_r3_5);
                    } else {
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_3 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = (unsigned char)(temp_r3_5);
                    }
                } else {
block_78:
                    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
                    var_f1 = (*( f32 *)(u8 *)&__m2c_bw3);
                }
            }
            if (sp20 != 0) {
                var_f1 = M2C_FIELD(*sp20, f32 (*)(M2C_UNK), 8)(1);
            }
        }
        sp24 = 0;
        sp20 = 0;
    }
    temp_r29 = (unsigned char *)(M2C_FIELD(arg0, s32 *, 0x20) + (temp_r30_2 * 8));
    if (temp_r29 != arg2) {
        temp_r4_7 = M2C_FIELD(temp_r29, M2C_UNK **, 4);
        if (temp_r4_7 != 0) {
            temp_r0_3 = (int *)(*temp_r4_7 - 1);
            *temp_r4_7 = (int)(temp_r0_3);
            if (temp_r0_3 == 0) {
                temp_r5_2 = M2C_FIELD(temp_r29, M2C_UNK **, 4);
                if (temp_r5_2 != 0) {
                    temp_r3_6 = temp_r5_2 - 0x10;
                    if ((s32) temp_r3_6 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
                    } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
                    } else if ((u32)(temp_r5_2) >= (u32) lbl_8_bss_10) {
                        if ((u32)(temp_r5_2) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                            goto block_107;
                        }
                        temp_r4_8 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                        if (temp_r4_8 != 0) {
                            *temp_r4_8 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                        }
                        temp_r4_9 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                        if (temp_r4_9 != 0) {
                            M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_6) {
                            lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_6, M2C_UNK **, 0));
                        }
                        temp_r7_4 = M2C_FIELD(temp_r3_6, u32 *, 8);
                        var_r6_5 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                            var_r6_5 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_6 + var_r6_5)) {
                            lbl_8_bss_18 = (unsigned int)(temp_r3_6);
                            lbl_8_bss_1C += var_r6_5;
                        } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
                            }
                            M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = 0;
                            M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                            lbl_8_bss_28 = (unsigned char *)(temp_r3_6);
                        } else {
                            M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_4 * 4)));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = (unsigned char)(temp_r3_6);
                        }
                    } else {
block_107:
                        fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
                    }
                }
                temp_r3_7 = M2C_FIELD(temp_r29, u8 ***, 0);
                if (temp_r3_7 != 0) {
                    M2C_FIELD(*temp_r3_7, M2C_UNK (*)(M2C_UNK), 8)(1);
                }
            }
            M2C_FIELD(temp_r29, M2C_UNK **, 4) = 0;
            M2C_FIELD(temp_r29, u8 ***, 0) = 0;
        }
        M2C_FIELD(temp_r29, u8 ***, 0) = (u8 **) M2C_FIELD(arg2, u8 ***, 0);
        M2C_FIELD(temp_r29, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(arg2, M2C_UNK **, 4);
        temp_r4_10 = M2C_FIELD(temp_r29, M2C_UNK **, 4);
        if (temp_r4_10 != 0) {
            *temp_r4_10 += 1;
        }
    }
    return 1;
}
