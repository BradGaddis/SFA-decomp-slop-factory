#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021A6D0;

extern void *memcpy(...);
u32 fn_801D3580(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 spA4;
    s32 spA0;
    s32 sp9C;
    s32 sp98;
    s32 sp94;
    s32 sp68;
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    u32 temp_r4_6;
    s32 sp6C;
    s32 sp90;
    s32 sp64;
    s32 temp_r17_5;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp38;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    M2C_UNK sp1C;
    s32 sp18;
    u32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r0_2;
    s32 temp_r17_3;
    s32 sp60;
    s32 temp_r18_2;
    s32 temp_r19;
    s32 temp_r22;
    s32 temp_r23;
    s32 temp_r3;
    s32 temp_r3_10;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_8;
    s32 temp_r3_9;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r7;
    s32 temp_r9;
    s32 var_r0;
    s32 var_r19;
    s32 var_r25;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    u32 temp_r0;
    u32 temp_r17_2;
    u32 temp_r17_4;
    u32 temp_r18;
    u32 temp_r19_2;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r4_2;
    u32 temp_r4_5;
    s32 sp70;
    u32 temp_r7_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0_2;
    u32 var_r17;
    u32 var_r17_2;
    u32 var_r20;
    u32 var_r21;
    u32 var_r22;
    u32 var_r3;
    void *temp_r17;
    void *temp_r17_6;
    void *temp_r17_7;
    void *temp_r18_3;
    void *temp_r18_4;
    u8 *temp_r24;
    void *temp_r27;
    void *temp_r29;
    u8 *temp_r30;
    void *temp_r3_3;
    u8 *var_r18;

    u8 *sp40;
    u8 *sp3C;
    temp_r30 = M2C_FIELD(arg0, void **, 0x1FB8);
    temp_r27 = M2C_FIELD(temp_r30, void **, 0);
    temp_r29 = temp_r30 + 0x8C;
    M2C_FIELD(temp_r30, s32 *, 0xF90) = 0;
    fn_801B72B4(temp_r27, M2C_FIELD(temp_r30, s32 *, 0xF8C), M2C_FIELD(temp_r30, s32 *, 0xF88));
    temp_r17_2 = fn_801A9744((s32) arg2, 0, 1);
    M2C_FIELD(arg4, M2C_UNK *, 0) = fn_801B6B44((u32) temp_r27, arg2, ((s32)0));
  temp_r19 = fn_801A9744((s32) arg2, 0, 1) - temp_r17_2;
     temp_r0 = M2C_FIELD(arg4, M2C_UNK *, 0);
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        var_r17 = 0;
        break;
    case -2:
        if (temp_r19 > 0) {
            var_r17 = 0;
        } else {
            var_r17 = fn_801CEB3C((s32) arg0, -2);
        }
        break;
    case -3:
        if (temp_r19 > 0) {
            var_r17 = 0;
        } else {
            var_r17 = fn_801CEB3C((s32) arg0, -3);
        }
        break;
    default:
    case -1:
        var_r17 = fn_801CEB3C((s32) arg0, -0xFFF0FC);
        break;
    }
    fn_801CCAD8((s32) arg0, M2C_FIELD(arg0, s32 *, 0x1FC0), temp_r19);
    M2C_FIELD(arg0, s32 *, 0x9A4) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A4) + temp_r19);
    M2C_FIELD(arg0, s32 *, 0x9A0) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A0) + (temp_r19 >> 0x1F) + M2C_CARRY);
    if ((s32) var_r17 != 0) {
        return var_r17;
    }
    if ((s32) M2C_FIELD(arg4, M2C_UNK *, 0) == -2) {
        return 0U;
    }
    temp_r3 = fn_801B54CC((s32) temp_r27, (s32) temp_r29);
    M2C_FIELD(arg4, M2C_UNK *, 0) = (u32) temp_r3;
    if (temp_r3 != 0) {
        return fn_801CEB3C((s32) arg0, -0xFFF0FB);
    }
    temp_r17_3 = arg3 & 0x40;
    if (temp_r17_3 != 0) {
        temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x90C);
        if (temp_r3_2 > 0) {
            if (temp_r3_2 == (s32) M2C_FIELD(temp_r30, s32 *, 0x8C)) {
                if ((s32) M2C_FIELD(arg0, s32 *, 0x910) != (s32) M2C_FIELD(temp_r29, s32 *, 4)) {
                    goto block_24;
                }
                goto block_25;
            }
block_24:
            M2C_FIELD(arg4, M2C_UNK *, 0) = -2U;
            return 0U;
        }
block_25:
        temp_r19_2 = fn_801D946C((void *) arg0, 0x5F);
        fn_801D946C((void *) arg0, 0x5F);
        if (temp_r19_2 != 0) {
            if (((s32 (*)(s32, s32)) temp_r19_2)(M2C_FIELD(temp_r30, s32 *, 0x8C), M2C_FIELD(temp_r29, s32 *, 4)) != 0) {
                M2C_FIELD(arg4, M2C_UNK *, 0) = -2U;
                return 0U;
            }
            goto block_28;
        }
        goto block_28;
    }
block_28:
    temp_r4 = M2C_FIELD(temp_r29, s32 *, 0x18);
    if (temp_r4 == 1) {
        M2C_FIELD(temp_r30, s32 *, 0x174) = 0;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x38) == 3) {
        temp_r3_3 = M2C_FIELD(temp_r30, void **, 0x164);
        if (temp_r3_3 != NULL) {
            temp_r3_4 = M2C_FIELD(temp_r3_3, s32 *, 0x6C);
            if (temp_r4 == 2) {
                if ((s32) M2C_FIELD(temp_r29, s32 *, 0x14) < temp_r3_4) {
                    if (temp_r3_4 < 0x200) {
                        M2C_FIELD(temp_r30, s32 *, 0x174) = 1;
                    }
                }
            } else if (temp_r4 == 3) {
                if ((s32) M2C_FIELD(temp_r29, s32 *, 0x14) >= temp_r3_4) {
                    M2C_FIELD(temp_r30, s32 *, 0x174) = 1;
                }
            }
        }
    }
    fn_801B7290(temp_r27, NULL, temp_r30 + 0xF90);
    temp_r3_5 = M2C_FIELD(temp_r29, s32 *, 0x30);
    if ((s32) M2C_FIELD(temp_r30, s32 *, 0x10C) != temp_r3_5) {
        M2C_FIELD(temp_r30, s32 *, 0x10C) = temp_r3_5;
        M2C_FIELD(temp_r30, s32 *, 0x110) = 1;
    } else {
        M2C_FIELD(temp_r30, s32 *, 0x110) = 0;
    }
    if (temp_r17_3 != 0) {
        temp_r17_4 = fn_801D946C((void *) arg0, 0x4D);
        temp_r18 = fn_801D946C((void *) arg0, 0x4E);
        if (temp_r17_4 != 0) {
            temp_r3_6 = fn_801B46BC(M2C_FIELD(arg1, u32 *, 0), M2C_FIELD(arg1, u32 *, 4), 1U);
            if (temp_r3_6 != 0) {
                temp_r4_2 = M2C_FIELD(arg1, u32 *, 0);
                ((M2C_UNK (*)(u32, u32, s32)) temp_r17_4)(temp_r18, temp_r4_2, (temp_r3_6 + 4) - temp_r4_2);
            }
        }
    }
    temp_r3_7 = fn_801B46BC(M2C_FIELD(arg1, u32 *, 0), M2C_FIELD(arg1, u32 *, 4), 4U);
    temp_r17_5 = M2C_FIELD(temp_r30, s32 *, 0x110);
    temp_r24 = M2C_FIELD(arg0, void **, 0x1FB8);
    var_r20 = -1U;
    var_r22 = -1U;
    var_r25 = -1;
    var_r19 = -1;
    if (temp_r3_7 != 0) {
        fn_801D8854(arg0, (u32) M2C_FIELD(arg0, s32 *, 0x1FC0), temp_r3_7);
        temp_r5 = sp38 ^ 0x80000000;
        if (-((temp_r5 - temp_r5) - !M2C_CARRY) == 0) {
            temp_r5_2 = M2C_FIELD(arg0, s32 *, 0xE78) ^ 0x80000000;
            temp_r22 = M2C_FIELD(temp_r29, s32 *, 0x14);
            temp_r23 = *((u8 *)&lbl_8021A6D0 + (M2C_FIELD(temp_r29, s32 *, 0x10) * 4));
            if (-((temp_r5_2 - temp_r5_2) - (M2C_CARRY == 0)) != 0) {
                temp_r7 = temp_r22 >> 0x1F;
                temp_ret = __div2i(MULTU_HI(0x055D4A80, temp_r22) + (0 * temp_r22) + (0x055D4A80 * temp_r7), 0x055D4A80 * temp_r22, (u32) (temp_r23 >> 0x1F), (u32) temp_r23, (u32) temp_r7, 0x055D4A80U, ((s32)0), ((s32)0));
                var_r6 = (int) (sp3C - (u32) (u64) temp_ret);
                var_r5 = (sp38 - temp_ret) - !M2C_CARRY;
                temp_r3_8 = 0 ^ 0x80000000;
                if (-((temp_r3_8 - temp_r3_8) - !M2C_CARRY) != 0) {

                } else {
                    var_r6 = 0;
                    var_r5 = 0;
                }
                M2C_FIELD(arg0, s32 *, 0xE7C) = var_r6;
                M2C_FIELD(arg0, s32 *, 0xE78) = var_r5;
            }
            temp_r4_3 = 0 ^ 0x80000000;
            var_r20 = (unsigned int) (sp3C - M2C_FIELD(arg0, s32 *, 0xE7C));
            var_r21 = (sp38 - M2C_FIELD(arg0, s32 *, 0xE78)) - !M2C_CARRY;
            if (-((temp_r4_3 - temp_r4_3) - !M2C_CARRY) != 0) {

            } else {
                var_r20 = 0;
                var_r21 = 0;
            }
            if (memcmp(temp_r24 + 0x128, &sp38, 4) != 0) {
                M2C_FIELD(temp_r24, f64 *, 0x128) = (*( f64 *)(void *)&(sp38));
                M2C_FIELD(temp_r24, f64 *, 0x130) = (double)(u32) (sp40);
                M2C_FIELD(temp_r24, s32 *, 0x11C) = 0;
                M2C_FIELD(temp_r24, s32 *, 0x118) = temp_r22;
                if ((s32) M2C_FIELD(temp_r29, s32 *, 0x18) == 3) {
                    M2C_FIELD(temp_r24, s32 *, 0x120) = 1;
                } else {
                    M2C_FIELD(temp_r24, s32 *, 0x120) = 0;
                }
                var_r19 = sp38;
                var_r25 = (int) (sp3C);
            } else {
                if (temp_r17_5 != 0) {
                    M2C_FIELD(temp_r24, s32 *, 0x11C) = (s32) (M2C_FIELD(temp_r24, s32 *, 0x120) + M2C_FIELD(temp_r24, s32 *, 0x11C) + 1);
                    M2C_FIELD(temp_r24, s32 *, 0x120) = 0;
                    M2C_FIELD(temp_r24, s32 *, 0x118) = 0;
                }
                temp_r3_9 = M2C_FIELD(temp_r24, s32 *, 0x120);
                temp_r5_3 = temp_r22 - M2C_FIELD(temp_r24, s32 *, 0x118);
                var_r0 = temp_r5_3;
                if (temp_r3_9 > temp_r5_3) {
                    var_r0 = temp_r3_9;
                }
                M2C_FIELD(temp_r24, s32 *, 0x120) = var_r0;
                temp_r9 = M2C_FIELD(temp_r24, s32 *, 0x11C) + temp_r5_3;
                temp_r7_2 = 0 * temp_r9;
                temp_ret_2 = __div2i(MULTU_HI(0x055D4A80, temp_r9) + temp_r7_2 + (0x055D4A80 * (temp_r9 >> 0x1F)), 0x055D4A80 * temp_r9, (u32) (temp_r23 >> 0x1F), (u32) temp_r23, temp_r7_2, 0x055D4A80U, (u32) temp_r9, ((s32)0));
                var_r20 += (u32) (u64) temp_ret_2;
                var_r21 = var_r21 + temp_ret_2 + M2C_CARRY;
                temp_r3_10 = 0 ^ 0x80000000;
                if (-((temp_r3_10 - temp_r3_10) - !M2C_CARRY) != 0) {

                } else {
                    var_r20 = 0;
                    var_r21 = 0;
                }
            }
            var_r22 = var_r21;
        }
    }
    M2C_FIELD(temp_r30, s32 *, 0x101C) = var_r25;
    M2C_FIELD(temp_r30, s32 *, 0x1018) = var_r19;
    if (!(arg3 & M2C_FIELD(temp_r30, s32 *, 0x78))) {
        return 0U;
    }
    fn_801D30B0(arg0, (u32) temp_r29, (u32) M2C_FIELD(temp_r30, s32 *, 0x110));
    temp_r18_2 = M2C_FIELD(temp_r30, s32 *, 0x110);
    var_r17_2 = fn_801D946C((void *) arg0, 0x34);
    if (var_r17_2 == 0) {
        var_r5_2 = 0;
        temp_r4_4 = var_r22 ^ 0x80000000;
        if (-((temp_r4_4 - temp_r4_4) - !M2C_CARRY) != 0) {
            if ((s32) M2C_FIELD(temp_r29, s32 *, 0x30) != 0) {
                if ((s8) M2C_FIELD(temp_r29, u8 *, 0x57) == 0) {
                    if (temp_r18_2 != 0) {
                        if ((s32) M2C_FIELD(arg0, s32 *, 0xD90) == 0) {

                        } else {
                            sp48 = M2C_FIELD(arg0, s32 *, 0xD44);
                            sp4C = M2C_FIELD(arg0, s32 *, 0xD48);
                            sp50 = M2C_FIELD(arg0, s32 *, 0xD4C);
                            sp54 = M2C_FIELD(arg0, s32 *, 0xD50);
                            sp58 = M2C_FIELD(arg0, s32 *, 0xD54);
                            sp5C = M2C_FIELD(arg0, s32 *, 0xD58);
                            sp60 = M2C_FIELD(arg0, s32 *, 0xD5C);
                            sp64 = M2C_FIELD(arg0, s32 *, 0xD60);
                            fn_801DA1CC((s32) &sp48, (s32) &sp8, (s32) &sp10);
                            fn_801DA1CC(arg0 + 0xD90 + 4, (s32) &spC, (s32) &sp10);
                            temp_r0_2 = sp10 * fn_801D946C((void *) arg0, 0x35);
                            if (sp8 <= spC) {
                                var_r5_2 = 1;
                            } else if (sp8 >= (s32) (spC + temp_r0_2)) {
                                var_r5_2 = 1;
                            } else {
                                var_r5_2 = 0;
                            }
                        }
                        if (var_r5_2 != 0) {
                            goto block_84;
                        }
                    }
                } else {
                    goto block_84;
                }
            } else {
                goto block_84;
            }
        } else {
block_84:
            fn_801D950C((s32) arg0, 0x34, 1);
            var_r17_2 = 1;
        }
    }
    if ((s32) var_r17_2 == 1) {
        fn_801D2E60(arg0, (u32) temp_r29, var_r22, var_r20, (u32) temp_r18_2, ((s32)0));
    }
    temp_r17_6 = (void *) (arg0 + 0xD64);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xD64) == 0) {
        sp88 = M2C_FIELD(arg0, s32 *, 0xD44);
        sp8C = M2C_FIELD(arg0, s32 *, 0xD48);
        sp90 = M2C_FIELD(arg0, s32 *, 0xD4C);
        sp94 = M2C_FIELD(arg0, s32 *, 0xD50);
        sp98 = M2C_FIELD(arg0, s32 *, 0xD54);
        sp9C = M2C_FIELD(arg0, s32 *, 0xD58);
        spA0 = M2C_FIELD(arg0, s32 *, 0xD5C);
        spA4 = M2C_FIELD(arg0, s32 *, 0xD60);
        spA0 = 0;
        fn_801DA1CC((s32) &sp88, (s32) &sp2C, (s32) &sp30);
        M2C_FIELD(temp_r17_6, s32 *, 4) = sp88;
        M2C_FIELD(temp_r17_6, s32 *, 8) = sp8C;
        M2C_FIELD(temp_r17_6, s32 *, 0xC) = sp90;
        M2C_FIELD(temp_r17_6, s32 *, 0x10) = sp94;
        M2C_FIELD(temp_r17_6, s32 *, 0x14) = sp98;
        M2C_FIELD(temp_r17_6, s32 *, 0x18) = sp9C;
        M2C_FIELD(temp_r17_6, s32 *, 0x1C) = spA0;
        M2C_FIELD(temp_r17_6, s32 *, 0x20) = spA4;
        M2C_FIELD(temp_r17_6, s32 *, 0x24) = sp2C;
        M2C_FIELD(temp_r17_6, s32 *, 0x28) = sp30;
        M2C_FIELD(arg0, s32 *, 0xD64) = 1;
    }
    temp_r18_3 = (void *) (arg0 + 0xD90);
    temp_r17_7 = (void *) (arg0 + 0xDE8);
    sp68 = M2C_FIELD(arg0, s32 *, 0xD44);
    sp6C = M2C_FIELD(arg0, s32 *, 0xD48);
    sp70 = M2C_FIELD(arg0, s32 *, 0xD4C);
    sp74 = M2C_FIELD(arg0, s32 *, 0xD50);
    sp78 = M2C_FIELD(arg0, s32 *, 0xD54);
    sp7C = M2C_FIELD(arg0, s32 *, 0xD58);
    sp80 = M2C_FIELD(arg0, s32 *, 0xD5C);
    sp84 = M2C_FIELD(arg0, s32 *, 0xD60);
    fn_801DA1CC((s32) &sp68, (s32) &sp24, (s32) &sp28);
    M2C_FIELD(temp_r17_7, s32 *, 4) = sp68;
    M2C_FIELD(temp_r17_7, s32 *, 8) = sp6C;
    M2C_FIELD(temp_r17_7, s32 *, 0xC) = sp70;
    M2C_FIELD(temp_r17_7, s32 *, 0x10) = sp74;
    M2C_FIELD(temp_r17_7, s32 *, 0x14) = sp78;
    M2C_FIELD(temp_r17_7, s32 *, 0x18) = sp7C;
    M2C_FIELD(temp_r17_7, s32 *, 0x1C) = sp80;
    M2C_FIELD(temp_r17_7, s32 *, 0x20) = sp84;
    M2C_FIELD(temp_r17_7, s32 *, 0x24) = (s32) (sp24 - M2C_FIELD(arg0, s32 *, 0xD88));
    M2C_FIELD(temp_r17_7, s32 *, 0x28) = sp28;
    M2C_FIELD(arg0, s32 *, 0xDE8) = 1;
    if ((s32) M2C_FIELD(temp_r18_3, s32 *, 0x24) <= (s32) M2C_FIELD(temp_r17_7, s32 *, 0x24)) {
        M2C_STRUCT_COPY(temp_r18_3, temp_r17_7, 0x2C);
    }
    temp_r17 = (void *) (arg0 + 0x90C);
    temp_r18_4 = M2C_FIELD(arg0, void **, 0x1FB8);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x91C) != 0) {
        return 0U;
    }
    if (fn_801B546C(temp_r27, &sp14) != 0) {
        return fn_801CEB3C((s32) arg0, -0xFFF0EA);
    }
    fn_801B53A4(temp_r27, &sp18, &sp1C, &sp20);
    if (fn_801D946C((void *) arg0, 0x3C) == 0) {
        M2C_FIELD(temp_r18_4, u32 *, 0x114) = 0U;
    } else {
        /* add `extern f32 fn_801CCBF0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_801CCBF0((s32) arg0, 1);
        if (sp20 == -1) {
            sp20 = sp18;
        }
        if (sp20 < (s32) var_r3) {
            var_r3 = (u32) sp20;
        }
        M2C_FIELD(temp_r18_4, u32 *, 0x114) = var_r3;
    }
    temp_r4_5 = M2C_FIELD(arg0, u32 *, 0x34C8);
    if (temp_r4_5 == 0U) {
        var_r18 = NULL;
    } else if ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1FB8), s32 *, 0x88) > 0) {
        var_r18 = NULL;
    } else {
        var_r18 = (unsigned char *) (temp_r4_5 + 0xAD0);
    }
    if (var_r18 != NULL) {
        if ((s32) M2C_FIELD(var_r18, s32 *, 0) == 0) {
            temp_r4_6 = M2C_FIELD(arg1, u32 *, 4);
            var_r0_2 = 0x200;
            if ((s32) temp_r4_6 < 0x200) {
                var_r0_2 = temp_r4_6;
            }
            M2C_FIELD((var_r18 + 0x38), u32 *, 0x200) = var_r0_2;
            fn_801B0C68();
            if ((u32) (sp14 + 0xFFFD0000) == 0xFFFF) {
                M2C_FIELD(var_r18, s32 *, 4) = 0;
                M2C_FIELD(var_r18, s32 *, 8) = 0;
            } else {
                M2C_FIELD(var_r18, s32 *, 4) = (s32) (sp14 * 0x32);
                M2C_FIELD(var_r18, s32 *, 8) = 1;
            }
            M2C_FIELD(var_r18, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0xD64);
            M2C_FIELD(var_r18, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0xD68);
            M2C_FIELD(var_r18, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0xD6C);
            M2C_FIELD(var_r18, s32 *, 0x18) = (s32) M2C_FIELD(arg0, s32 *, 0xD70);
            M2C_FIELD(var_r18, s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0xD74);
            M2C_FIELD(var_r18, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0xD78);
            M2C_FIELD(var_r18, s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0xD7C);
            M2C_FIELD(var_r18, s32 *, 0x28) = (s32) M2C_FIELD(arg0, s32 *, 0xD80);
            M2C_FIELD(var_r18, s32 *, 0x2C) = (s32) M2C_FIELD(arg0, s32 *, 0xD84);
            M2C_FIELD(var_r18, s32 *, 0x30) = (s32) M2C_FIELD(arg0, s32 *, 0xD88);
            M2C_FIELD(var_r18, s32 *, 0x34) = (s32) M2C_FIELD(arg0, s32 *, 0xD8C);
            M2C_FIELD(var_r18, s32 *, 0) = 1;
        }
    }
    M2C_FIELD(arg0, s32 *, 0x90C) = (s32) M2C_FIELD(temp_r30, s32 *, 0x8C);
    M2C_FIELD(temp_r17, s32 *, 4) = (s32) M2C_FIELD(temp_r29, s32 *, 4);
    M2C_FIELD(temp_r17, s32 *, 8) = (s32) M2C_FIELD(temp_r29, s32 *, 8);
    M2C_FIELD(temp_r17, s32 *, 0xC) = (s32) M2C_FIELD(temp_r29, s32 *, 0xC);
    M2C_FIELD(temp_r17, s32 *, 0x14) = (s32) M2C_FIELD(temp_r29, s32 *, 0x10);
    M2C_FIELD(temp_r17, u32 *, 0x10) = sp14;
    M2C_FIELD(temp_r17, s32 *, 0x20) = sp18;
    return fn_801D2754(arg0, (u32) temp_r17, sp14, (u32) sp18, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
}
