#include "types.h"

extern M2C_UNK fn_11_35DFC();                    /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1638;
__declspec(section ".data") extern f32 lbl_11_rodata_163C;
extern M2C_UNK lbl_802A65C0;
extern void *lbl_80386450;

void fn_11_3CB28(u8 *arg0, f32 *arg1) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 var_f27;
    f32 var_f27_2;
    f32 var_f28;
    s16 *var_r25;
    s16 *var_r26_2;
    s16 *var_r26_3;
    s16 *var_r28;
    s16 *var_r29;
    s16 *var_r3;
    s16 *var_r3_10;
    s16 *var_r3_2;
    s16 *var_r3_3;
    s16 *var_r3_4;
    s16 *var_r3_5;
    s16 *var_r3_7;
    s16 *var_r3_8;
    s16 *var_r3_9;
    s16 *var_r4;
    s16 *var_r4_2;
    s16 *var_r4_3;
    s16 temp_r0;
    s16 temp_r0_10;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_7;
    s16 temp_r0_8;
    s16 temp_r0_9;
    s16 var_ctr;
    s16 var_ctr_10;
    s16 var_ctr_2;
    s16 var_ctr_3;
    s16 var_ctr_4;
    s16 var_ctr_5;
    s16 var_ctr_6;
    s16 var_ctr_7;
    s16 var_ctr_8;
    s16 var_ctr_9;
    s16 var_r0;
    s16 var_r5;
    s32 temp_cr0_eq;
    s32 temp_r28;
    s32 var_r25_2;
    s32 var_r25_3;
    s32 var_r26;
    s32 var_r27;
    s32 var_r27_2;
    s32 var_r27_3;
    s32 var_r28_4;
    s32 var_r3_6;
    s32 var_r5_2;
    s32 var_r5_3;
    u8 *var_r28_2;
    u8 *var_r28_3;

    fn_801269FC(NULL, &arg_sp30);
    temp_cr0_eq = arg0 == NULL;
    if (temp_cr0_eq != 0) {
        M2C_FIELD(arg1, f32 *, 0) = arg_sp30;
        M2C_FIELD(arg1, f32 *, 4) = arg_sp34;
        M2C_FIELD(arg1, f32 *, 8) = arg_sp38;
        return;
    }
    if (temp_cr0_eq != 0) {
        var_r4 = NULL;
    } else {
        temp_r0 = M2C_FIELD(arg0, s16 *, 2);
        var_r4 = (short *) (arg0 + 0x20);
        var_ctr = temp_r0;
        if (temp_r0 > 0) {
loop_5:
            if ((var_r4 != NULL) && ((s16) *var_r4 == 0xA)) {

            } else {
                var_r4 += 0x20;
                var_ctr -= 1;
                if (var_ctr == 0) {
                    goto block_9;
                }
                goto loop_5;
            }
        } else {
block_9:
            var_r4 = NULL;
        }
    }
    var_r5 = M2C_FIELD(var_r4, s16 *, 2);
    var_r29 = var_r4;
    if ((((void *) lbl_80386450 == NULL) || ((s32) (M2C_FIELD(lbl_80386450, u8 *, 0xC4) & 0xF0) != 0x40)) && (var_r5 == 4)) {
        var_r5 = 0;
    }
    switch (var_r5) {                               /* irregular */
    case 4:
        var_f28 = lbl_11_rodata_1638;
        temp_f31 = M2C_FIELD(&lbl_802A65C0, f32 *, 0);
        temp_f30 = M2C_FIELD(&lbl_802A65C0, f32 *, 4);
        var_r25 = var_r29;
        temp_f29 = M2C_FIELD(&lbl_802A65C0, f32 *, 8);
        temp_f27 = lbl_11_rodata_163C;
        var_r27 = -1;
loop_23:
        var_r26 = 0;
        var_r28 = var_r29;
loop_29:
        if (var_r26 < 0xA) {
            if ((s16) M2C_FIELD(var_r28, s16 *, 4) != 0) {
                fn_11_35DFC(&arg_sp20);
                temp_f2 = arg_sp20 - temp_f31;
                temp_f1 = arg_sp24 - temp_f30;
                arg_sp10 = temp_f2;
                arg_sp14 = temp_f1;
                arg_sp18 = arg_sp28 - temp_f29;
                __m2c_bw1 = (fn_8015ECE4(temp_f1, temp_f2));
                if (!((*( f32 *)(void *)&__m2c_bw1) < temp_f27)) {
                    temp_f4 = arg_sp20 - arg_sp30;
                    temp_f2_2 = arg_sp24 - arg_sp34;
                    arg_sp10 = temp_f4;
                    arg_sp14 = temp_f2_2;
                    arg_sp18 = arg_sp28 - arg_sp38;
                    __m2c_bw2 = (fn_8015ECE4(arg_sp28, temp_f2_2, arg_sp24, temp_f4));
                    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
                    if (temp_f1_2 < var_f28) {
                        var_f28 = temp_f1_2;
                        var_r27 = var_r26;
                        var_r25 = var_r29;
                    }
                }
                var_r28 += 2;
                var_r26 += 1;
                goto loop_29;
            }
        }
        if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) != 0) {
            if (arg0 == NULL) {
                var_r3 = NULL;
            } else {
                temp_r0_2 = M2C_FIELD(arg0, s16 *, 2);
                var_r3 = (short *) (arg0 + 0x20);
                var_ctr_2 = temp_r0_2;
                if (temp_r0_2 > 0) {
loop_34:
                    if ((var_r3 != var_r29) && ((s16) *var_r3 == 0xA)) {

                    } else {
                        var_r3 += 0x20;
                        var_ctr_2 -= 1;
                        if (var_ctr_2 == 0) {
                            goto block_38;
                        }
                        goto loop_34;
                    }
                } else {
block_38:
                    var_r3 = NULL;
                }
            }
            if (var_r3 != NULL) {
                var_r29 = var_r3;
                goto loop_23;
            }
        }
        if (var_r27 >= 0) {
            fn_11_35DFC(arg1, M2C_FIELD((var_r25 + (var_r27 * 2)), s16 *, 4));
            return;
        }
        fn_11_35DFC(arg1, M2C_FIELD(var_r29, s16 *, 4));
        return;
    case 0:
        fn_11_35DFC(&arg_sp20, M2C_FIELD(var_r29, s16 *, 4));
        temp_f4_2 = arg_sp20 - arg_sp30;
        temp_f2_3 = arg_sp24 - arg_sp34;
        arg_sp10 = temp_f4_2;
        arg_sp14 = temp_f2_3;
        arg_sp18 = arg_sp28 - arg_sp38;
        __m2c_bw3 = (fn_8015ECE4(arg_sp28, temp_f2_3, arg_sp24, temp_f4_2));
        var_f27 = (*( f32 *)(void *)&__m2c_bw3);
        var_r26_2 = var_r29;
        var_r27_2 = 0;
        var_r25_2 = 1;
loop_45:
        var_r28_2 = (unsigned char *) (var_r29 + (var_r25_2 * 2));
loop_50:
        if (var_r25_2 < 0xA) {
            if ((s16) M2C_FIELD(var_r28_2, s16 *, 4) != 0) {
                fn_11_35DFC(&arg_sp20);
                temp_f4_3 = arg_sp20 - arg_sp30;
                temp_f2_4 = arg_sp24 - arg_sp34;
                arg_sp10 = temp_f4_3;
                arg_sp14 = temp_f2_4;
                arg_sp18 = arg_sp28 - arg_sp38;
                __m2c_bw4 = (fn_8015ECE4(arg_sp28, temp_f2_4, arg_sp24, temp_f4_3));
                temp_f1_3 = (*( f32 *)(void *)&__m2c_bw4);
                if (temp_f1_3 < var_f27) {
                    var_f27 = temp_f1_3;
                    var_r27_2 = var_r25_2;
                    var_r26_2 = var_r29;
                }
                var_r28_2 += 2;
                var_r25_2 += 1;
                goto loop_50;
            }
        }
        if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) != 0) {
            if (arg0 == NULL) {
                var_r3_2 = NULL;
            } else {
                temp_r0_3 = M2C_FIELD(arg0, s16 *, 2);
                var_r3_2 = (short *) (arg0 + 0x20);
                var_ctr_3 = temp_r0_3;
                if (temp_r0_3 > 0) {
loop_55:
                    if ((var_r3_2 != var_r29) && ((s16) *var_r3_2 == 0xA)) {

                    } else {
                        var_r3_2 += 0x20;
                        var_ctr_3 -= 1;
                        if (var_ctr_3 == 0) {
                            goto block_59;
                        }
                        goto loop_55;
                    }
                } else {
block_59:
                    var_r3_2 = NULL;
                }
            }
            if (var_r3_2 != NULL) {
                var_r29 = var_r3_2;
                var_r25_2 = 0;
                goto loop_45;
            }
        }
        fn_11_35DFC(arg1, M2C_FIELD((var_r26_2 + (var_r27_2 * 2)), s16 *, 4));
        return;
    case 1:
        fn_11_35DFC(&arg_sp20, M2C_FIELD(var_r29, s16 *, 4));
        temp_f4_4 = arg_sp20 - arg_sp30;
        temp_f2_5 = arg_sp24 - arg_sp34;
        arg_sp10 = temp_f4_4;
        arg_sp14 = temp_f2_5;
        arg_sp18 = arg_sp28 - arg_sp38;
        __m2c_bw5 = (fn_8015ECE4(arg_sp28, temp_f2_5, arg_sp24, temp_f4_4));
        var_f27_2 = (*( f32 *)(void *)&__m2c_bw5);
        var_r26_3 = var_r29;
        var_r27_3 = 0;
        var_r25_3 = 1;
loop_64:
        var_r28_3 = (unsigned char *) (var_r29 + (var_r25_3 * 2));
loop_69:
        if (var_r25_3 < 0xA) {
            if ((s16) M2C_FIELD(var_r28_3, s16 *, 4) != 0) {
                fn_11_35DFC(&arg_sp20);
                temp_f4_5 = arg_sp20 - arg_sp30;
                temp_f2_6 = arg_sp24 - arg_sp34;
                arg_sp10 = temp_f4_5;
                arg_sp14 = temp_f2_6;
                arg_sp18 = arg_sp28 - arg_sp38;
                __m2c_bw6 = (fn_8015ECE4(arg_sp28, temp_f2_6, arg_sp24, temp_f4_5));
                temp_f1_4 = (*( f32 *)(void *)&__m2c_bw6);
                if (temp_f1_4 > var_f27_2) {
                    var_f27_2 = temp_f1_4;
                    var_r27_3 = var_r25_3;
                    var_r26_3 = var_r29;
                }
                var_r28_3 += 2;
                var_r25_3 += 1;
                goto loop_69;
            }
        }
        if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) != 0) {
            if (arg0 == NULL) {
                var_r3_3 = NULL;
            } else {
                temp_r0_4 = M2C_FIELD(arg0, s16 *, 2);
                var_r3_3 = (short *) (arg0 + 0x20);
                var_ctr_4 = temp_r0_4;
                if (temp_r0_4 > 0) {
loop_74:
                    if ((var_r3_3 != var_r29) && ((s16) *var_r3_3 == 0xA)) {

                    } else {
                        var_r3_3 += 0x20;
                        var_ctr_4 -= 1;
                        if (var_ctr_4 == 0) {
                            goto block_78;
                        }
                        goto loop_74;
                    }
                } else {
block_78:
                    var_r3_3 = NULL;
                }
            }
            if (var_r3_3 != NULL) {
                var_r29 = var_r3_3;
                var_r25_3 = 0;
                goto loop_64;
            }
        }
        fn_11_35DFC(arg1, M2C_FIELD((var_r26_3 + (var_r27_3 * 2)), s16 *, 4));
        return;
    case 2:
        var_r5_2 = 0;
        var_r4_2 = var_r29;
loop_83:
        if ((s16) M2C_FIELD(var_r4_2, s16 *, 0x18) != 0x3FF) {
            var_r5_2 = 1;
        }
        if ((s32) M2C_FIELD(var_r4_2, s32 *, 0x1C) != 0) {
            if (arg0 == NULL) {
                var_r3_4 = NULL;
            } else {
                temp_r0_5 = M2C_FIELD(arg0, s16 *, 2);
                var_r3_4 = (short *) (arg0 + 0x20);
                var_ctr_5 = temp_r0_5;
                if (temp_r0_5 > 0) {
loop_89:
                    if ((var_r3_4 != var_r4_2) && ((s16) *var_r3_4 == 0xA)) {

                    } else {
                        var_r3_4 += 0x20;
                        var_ctr_5 -= 1;
                        if (var_ctr_5 == 0) {
                            goto block_93;
                        }
                        goto loop_89;
                    }
                } else {
block_93:
                    var_r3_4 = NULL;
                }
            }
            var_r4_2 = var_r3_4;
            if (var_r3_4 != NULL) {
                goto loop_83;
            }
        }
        if (var_r5_2 == 0) {
            var_r3_5 = NULL;
            M2C_FIELD(var_r29, s16 *, 0x18) = 0;
            if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) != 0) {
                if (arg0 == NULL) {

                } else {
                    temp_r0_6 = M2C_FIELD(arg0, s16 *, 2);
                    var_r3_5 = (short *) (arg0 + 0x20);
                    var_ctr_6 = temp_r0_6;
                    if (temp_r0_6 > 0) {
loop_100:
                        if ((var_r3_5 != var_r29) && ((s16) *var_r3_5 == 0xA)) {

                        } else {
                            var_r3_5 += 0x20;
                            var_ctr_6 -= 1;
                            if (var_ctr_6 == 0) {
                                goto block_104;
                            }
                            goto loop_100;
                        }
                    } else {
block_104:
                        var_r3_5 = NULL;
                    }
                }
                if (var_r3_5 != NULL) {
                    goto loop_106;
                }
            } else {
                return;
            }
        } else {
loop_106:
            if ((s16) M2C_FIELD(var_r29, s16 *, 0x18) != 0x3FF) {
                var_r3_6 = fn_80015AB8(0) % 10;
loop_108:
                temp_r28 = 1 << var_r3_6;
                if (M2C_FIELD(var_r29, s16 *, 0x18) & temp_r28) {
                    var_r3_6 -= 1;
                    if (var_r3_6 < 0) {
                        var_r3_6 = 9;
                    }
                    goto loop_108;
                }
                fn_11_35DFC(arg1, M2C_FIELD((var_r29 + (var_r3_6 * 2)), s16 *, 4));
                M2C_FIELD(var_r29, s16 *, 0x18) = (s16) (M2C_FIELD(var_r29, s16 *, 0x18) | temp_r28);
                return;
            }
            if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) != 0) {
                if (arg0 == NULL) {
                    var_r3_7 = NULL;
                } else {
                    temp_r0_7 = M2C_FIELD(arg0, s16 *, 2);
                    var_r3_7 = (short *) (arg0 + 0x20);
                    var_ctr_7 = temp_r0_7;
                    if (temp_r0_7 > 0) {
loop_116:
                        if ((var_r3_7 != var_r29) && ((s16) *var_r3_7 == 0xA)) {

                        } else {
                            var_r3_7 += 0x20;
                            var_ctr_7 -= 1;
                            if (var_ctr_7 == 0) {
                                goto block_120;
                            }
                            goto loop_116;
                        }
                    } else {
block_120:
                        var_r3_7 = NULL;
                    }
                }
                if (var_r3_7 != NULL) {
                    var_r29 = var_r3_7;
                    goto loop_106;
                }
                goto block_123;
            }
block_123:
            fn_11_35DFC(arg1, M2C_FIELD((var_r29 + ((fn_80015AB8(0) % 10) * 2)), s16 *, 4));
            return;
        }
        break;
    case 3:
        var_r5_3 = 0;
        var_r4_3 = var_r29;
loop_125:
        if ((s16) M2C_FIELD(var_r4_3, s16 *, 0x18) != 0x3FF) {
            var_r5_3 = 1;
        }
        if ((s32) M2C_FIELD(var_r4_3, s32 *, 0x1C) != 0) {
            if (arg0 == NULL) {
                var_r3_8 = NULL;
            } else {
                temp_r0_8 = M2C_FIELD(arg0, s16 *, 2);
                var_r3_8 = (short *) (arg0 + 0x20);
                var_ctr_8 = temp_r0_8;
                if (temp_r0_8 > 0) {
loop_131:
                    if ((var_r3_8 != var_r4_3) && ((s16) *var_r3_8 == 0xA)) {

                    } else {
                        var_r3_8 += 0x20;
                        var_ctr_8 -= 1;
                        if (var_ctr_8 == 0) {
                            goto block_135;
                        }
                        goto loop_131;
                    }
                } else {
block_135:
                    var_r3_8 = NULL;
                }
            }
            var_r4_3 = var_r3_8;
            if (var_r3_8 != NULL) {
                goto loop_125;
            }
        }
        if (var_r5_3 == 0) {
            var_r3_9 = NULL;
            M2C_FIELD(var_r29, s16 *, 0x18) = 0;
            if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) != 0) {
                if (arg0 == NULL) {

                } else {
                    temp_r0_9 = M2C_FIELD(arg0, s16 *, 2);
                    var_r3_9 = (short *) (arg0 + 0x20);
                    var_ctr_9 = temp_r0_9;
                    if (temp_r0_9 > 0) {
loop_142:
                        if ((var_r3_9 != var_r29) && ((s16) *var_r3_9 == 0xA)) {

                        } else {
                            var_r3_9 += 0x20;
                            var_ctr_9 -= 1;
                            if (var_ctr_9 == 0) {
                                goto block_146;
                            }
                            goto loop_142;
                        }
                    } else {
block_146:
                        var_r3_9 = NULL;
                    }
                }
                if (var_r3_9 != NULL) {
                    goto loop_148;
                }
            }
        } else {
loop_148:
            var_r0 = M2C_FIELD(var_r29, s16 *, 0x18);
            if (var_r0 != 0x3FF) {
                var_r28_4 = 0;
loop_151:
                if (var_r0 != 0) {
                    var_r0 = (s16) (var_r0 >> 1);
                    var_r28_4 += 1;
                    goto loop_151;
                }
                fn_11_35DFC(arg1, M2C_FIELD((var_r29 + (var_r28_4 * 2)), s16 *, 4));
                M2C_FIELD(var_r29, s16 *, 0x18) = (s16) (M2C_FIELD(var_r29, s16 *, 0x18) | (1 << var_r28_4));
                return;
            }
            if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) != 0) {
                if (arg0 == NULL) {
                    var_r3_10 = NULL;
                } else {
                    temp_r0_10 = M2C_FIELD(arg0, s16 *, 2);
                    var_r3_10 = (short *) (arg0 + 0x20);
                    var_ctr_10 = temp_r0_10;
                    if (temp_r0_10 > 0) {
loop_157:
                        if ((var_r3_10 != var_r29) && ((s16) *var_r3_10 == 0xA)) {

                        } else {
                            var_r3_10 += 0x20;
                            var_ctr_10 -= 1;
                            if (var_ctr_10 == 0) {
                                goto block_161;
                            }
                            goto loop_157;
                        }
                    } else {
block_161:
                        var_r3_10 = NULL;
                    }
                }
                if (var_r3_10 != NULL) {
                    var_r29 = var_r3_10;
                    goto loop_148;
                }
                goto block_164;
            }
block_164:
            fn_11_35DFC(arg1, M2C_FIELD((var_r29 + ((fn_80015AB8(0) % 10) * 2)), s16 *, 4));
        }
        break;
    }
}
