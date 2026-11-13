#include "types.h"

extern M2C_UNK @stringBase0_8021CB18;
__declspec(section ".data") extern M2C_UNK lbl_80298858;
extern const f64 lbl_8038B108;

void float2str_801F7F10(u8 *arg0, void *arg1, u32 arg2, u32 arg3, f32 farg0) {
    u8 sp11;
    u8 sp10;
    s16 spE;
    u8 spC;
    s16 spA;
    s8 sp8;
    s16 var_r6;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 var_ctr_2;
    s32 var_r3;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r4_2;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r7_2;
    s8 var_r8;
    u32 temp_r0_10;
    u32 temp_r0_7;
    u32 temp_r0_9;
    u32 temp_r28_3;
    u32 temp_r28_4;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_ctr_6;
    u32 var_r3_5;
    u32 var_r3_6;
    u8 *var_r4;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 temp_r0;
    u8 temp_r0_11;
    u8 temp_r0_12;
    u8 temp_r0_13;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_8;
    u8 var_r3_2;
    void *temp_r28;
    void *temp_r28_2;
    void *temp_r30;
    u8 *var_r30;
    u8 *var_r30_2;

    if ((s32) M2C_FIELD(arg1, s32 *, 0xC) > 0x1FD) {
        return;
    }
    sp8 = 0;
    spA = 0x20;
    fn_801F3ACC((u32) &sp8, (u32) &spC, arg2, arg3);
    var_r5 = &(&sp11)[sp10];
loop_4:
    if (sp10 > 1U) {
        temp_r0 = M2C_FIELD(var_r5, u8 *, -1);
        var_r5 -= 1;
        if ((s32) temp_r0 == 0x30) {
            sp10 -= 1;
            spE += 1;
            goto loop_4;
        }
    }
    switch ((s32) sp11) {                           /* switch 1; irregular */
    case 0x30:                                      /* switch 1 */
        spE = 0;
    default:                                        /* switch 1 */
        var_r30 = arg0 - 1;
        temp_r0_2 = M2C_FIELD(arg1, u8 *, 5);
        spE = (sp10 + spE) - 1;
        M2C_FIELD(arg0, s8 *, -1) = 0;
        switch ((s32) temp_r0_2) {                  /* switch 2; irregular */
        case 0x67:                                  /* switch 2 */
        case 0x47:                                  /* switch 2 */
            temp_r4 = M2C_FIELD(arg1, s32 *, 0xC);
            if ((s32) sp10 > temp_r4) {
                fn_801F862C((u32) &spC, (u32) temp_r4);
            }
            if ((spE < -4) || (temp_r3 = M2C_FIELD(arg1, s32 *, 0xC), ((spE < temp_r3) == 0))) {
                if ((u8) M2C_FIELD(arg1, u8 *, 3) != 0) {
                    M2C_FIELD(arg1, s32 *, 0xC) = (s32) (M2C_FIELD(arg1, s32 *, 0xC) - 1);
                } else {
                    M2C_FIELD(arg1, s32 *, 0xC) = (s32) (sp10 - 1);
                }
                if ((u8) M2C_FIELD(arg1, u8 *, 5) == 0x67) {
                    M2C_FIELD(arg1, u8 *, 5) = 0x65U;
                } else {
                    M2C_FIELD(arg1, u8 *, 5) = 0x45U;
                }
            case 0x65:                              /* switch 2 */
            case 0x45:                              /* switch 2 */
                temp_r4_2 = M2C_FIELD(arg1, s32 *, 0xC) + 1;
                if ((s32) sp10 > temp_r4_2) {
                    fn_801F862C((u32) &spC, (u32) temp_r4_2);
                }
                var_r6 = spE;
                var_r8 = 0x2B;
                if (var_r6 < 0) {
                    var_r6 = -var_r6;
                    var_r8 = 0x2D;
                }
                var_r7 = 0;
loop_60:
                if (var_r6 != 0) {
block_59:
                    var_r7 += 1;
                    temp_r4_3 = var_r6 % 10;
                    var_r6 = (s16) (var_r6 / 10);
                    M2C_FIELD(var_r30, s8 *, -1) = (s8) (temp_r4_3 + 0x30);
                    var_r30 -= 1;
                    goto loop_60;
                }
                if (var_r7 < 2) {
                    goto block_59;
                }
                M2C_FIELD(var_r30, s8 *, -1) = var_r8;
                temp_r3_2 = M2C_FIELD(arg1, s32 *, 0xC);
                var_r30_2 = var_r30 - 2;
                M2C_FIELD(var_r30, u8 *, -2) = (u8) M2C_FIELD(arg1, u8 *, 5);
                if ((s32) (temp_r3_2 + (arg0 - var_r30_2)) > 0x1FD) {
                    return;
                }
                if ((s32) sp10 < (s32) (temp_r3_2 + 1)) {
                    var_r3 = (temp_r3_2 + 2) - sp10;
loop_67:
                    var_r3 -= 1;
                    if (var_r3 != 0) {
                        var_r30_2 -= 1;
                        M2C_FIELD(var_r30_2, s8 *, -1) = 0x30;
                        goto loop_67;
                    }
                }
                var_r3_2 = sp10;
                var_r4 = &(&sp11)[var_r3_2];
loop_70:
                var_r3_2 -= 1;
                if (var_r3_2 != 0) {
                    temp_r0_3 = M2C_FIELD(var_r4, u8 *, -1);
                    var_r4 -= 1;
                    var_r30_2 -= 1;
                    M2C_FIELD(var_r30_2, u8 *, -1) = temp_r0_3;
                    goto loop_70;
                }
                if (((s32) M2C_FIELD(arg1, s32 *, 0xC) != 0) || ((u8) M2C_FIELD(arg1, u8 *, 3) != 0)) {
                    var_r30_2 -= 1;
                    M2C_FIELD(var_r30_2, u8 *, -1) = 0x2EU;
                }
                temp_r30 = var_r30_2 - 1;
                M2C_FIELD(var_r30_2, u8 *, -1) = sp11;
                if ((s8) spC != 0) {
                    M2C_FIELD(temp_r30, s8 *, -1) = 0x2D;
                } else {
                    temp_r0_4 = M2C_FIELD(arg1, u8 *, 1);
                    if (temp_r0_4 == 1) {
                        M2C_FIELD(temp_r30, s8 *, -1) = 0x2B;
                    } else if (temp_r0_4 == 2) {
                        M2C_FIELD(temp_r30, s8 *, -1) = 0x20;
                    }
                }
            } else {
                if ((u8) M2C_FIELD(arg1, u8 *, 3) != 0) {
                    M2C_FIELD(arg1, s32 *, 0xC) = (s32) (temp_r3 - (spE + 1));
                } else {
                    temp_r0_5 = sp10 - (spE + 1);
                    M2C_FIELD(arg1, s32 *, 0xC) = temp_r0_5;
                    if (temp_r0_5 < 0) {
                        M2C_FIELD(arg1, s32 *, 0xC) = 0;
                    }
                }
            case 0x66:                              /* switch 2 */
            case 0x46:                              /* switch 2 */
                var_r7_2 = (sp10 - spE) - 1;
                if (var_r7_2 < 0) {
                    var_r7_2 = 0;
                }
                temp_r0_6 = M2C_FIELD(arg1, s32 *, 0xC);
                if (var_r7_2 > temp_r0_6) {
                    fn_801F862C((u32) &spC, sp10 - (var_r7_2 - temp_r0_6));
                    var_r7_2 = (sp10 - spE) - 1;
                    if (var_r7_2 < 0) {
                        var_r7_2 = 0;
                    }
                }
                var_r6_2 = spE + 1;
                if (var_r6_2 < 0) {
                    var_r6_2 = 0;
                }
                if ((s32) (var_r6_2 + var_r7_2) > 0x1FD) {
                    return;
                }
                var_r3_3 = M2C_FIELD(arg1, s32 *, 0xC) - var_r7_2;
                var_r5_2 = &(&sp11)[sp10];
                if (var_r3_3 > 0) {
                    temp_r0_7 = (u32) var_r3_3 >> 3U;
                    var_ctr = temp_r0_7;
                    if (temp_r0_7 != 0) {
                        do {
                            M2C_FIELD(var_r30, s8 *, -1) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -2) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -3) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -4) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -5) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -6) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -7) = 0x30;
                            var_r30 -= 8;
                            M2C_FIELD(var_r30, s8 *, -8) = 0x30;
                            var_ctr -= 1;
                        } while (var_ctr != 0);
                        var_r3_3 &= 7;
                        if (var_r3_3 != 0) {
                            goto block_93;
                        }
                    } else {
block_93:
                        var_ctr_2 = var_r3_3;
                        do {
                            var_r30 -= 1;
                            M2C_FIELD(var_r30, s8 *, -1) = 0x30;
                            var_ctr_2 -= 1;
                        } while (var_ctr_2 != 0);
                    }
                }
                var_r3_4 = 0;
loop_97:
                if ((var_r3_4 < var_r7_2) && (var_r3_4 < (s32) sp10)) {
                    temp_r0_8 = M2C_FIELD(var_r5_2, u8 *, -1);
                    var_r5_2 -= 1;
                    var_r3_4 += 1;
                    var_r30 -= 1;
                    M2C_FIELD(var_r30, u8 *, -1) = temp_r0_8;
                    goto loop_97;
                }
                var_r3_5 = var_r7_2 - var_r3_4;
                if (var_r3_4 < var_r7_2) {
                    temp_r0_9 = var_r3_5 >> 3U;
                    var_ctr_3 = temp_r0_9;
                    if (temp_r0_9 != 0) {
                        do {
                            M2C_FIELD(var_r30, s8 *, -1) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -2) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -3) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -4) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -5) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -6) = 0x30;
                            M2C_FIELD(var_r30, s8 *, -7) = 0x30;
                            var_r30 -= 8;
                            M2C_FIELD(var_r30, s8 *, -8) = 0x30;
                            var_ctr_3 -= 1;
                        } while (var_ctr_3 != 0);
                        var_r3_5 &= 7;
                        if (var_r3_5 != 0) {
                            goto block_103;
                        }
                    } else {
block_103:
                        var_ctr_4 = var_r3_5;
                        do {
                            var_r30 -= 1;
                            M2C_FIELD(var_r30, s8 *, -1) = 0x30;
                            var_ctr_4 -= 1;
                        } while (var_ctr_4 != 0);
                    }
                }
                if (((s32) M2C_FIELD(arg1, s32 *, 0xC) != 0) || ((u8) M2C_FIELD(arg1, u8 *, 3) != 0)) {
                    var_r30 -= 1;
                    M2C_FIELD(var_r30, s8 *, -1) = 0x2E;
                }
                if (var_r6_2 != 0) {
                    var_r4_2 = 0;
loop_111:
                    if (var_r4_2 < (s32) (var_r6_2 - sp10)) {
                        var_r30 -= 1;
                        M2C_FIELD(var_r30, s8 *, -1) = 0x30;
                        var_r4_2 += 1;
                        goto loop_111;
                    }
                    var_r3_6 = var_r6_2 - var_r4_2;
                    if (var_r4_2 < var_r6_2) {
                        temp_r0_10 = var_r3_6 >> 3U;
                        var_ctr_5 = temp_r0_10;
                        if (temp_r0_10 != 0) {
                            do {
                                M2C_FIELD(var_r30, u8 *, -1) = (u8) M2C_FIELD(var_r5_2, u8 *, -1);
                                M2C_FIELD(var_r30, u8 *, -2) = (u8) M2C_FIELD(var_r5_2, u8 *, -2);
                                M2C_FIELD(var_r30, u8 *, -3) = (u8) M2C_FIELD(var_r5_2, u8 *, -3);
                                M2C_FIELD(var_r30, u8 *, -4) = (u8) M2C_FIELD(var_r5_2, u8 *, -4);
                                M2C_FIELD(var_r30, u8 *, -5) = (u8) M2C_FIELD(var_r5_2, u8 *, -5);
                                M2C_FIELD(var_r30, u8 *, -6) = (u8) M2C_FIELD(var_r5_2, u8 *, -6);
                                M2C_FIELD(var_r30, u8 *, -7) = (u8) M2C_FIELD(var_r5_2, u8 *, -7);
                                temp_r0_11 = M2C_FIELD(var_r5_2, u8 *, -8);
                                var_r5_2 -= 8;
                                var_r30 -= 8;
                                M2C_FIELD(var_r30, u8 *, -8) = temp_r0_11;
                                var_ctr_5 -= 1;
                            } while (var_ctr_5 != 0);
                            var_r3_6 &= 7;
                            if (var_r3_6 != 0) {
                                goto block_116;
                            }
                        } else {
block_116:
                            var_ctr_6 = var_r3_6;
                            do {
                                temp_r0_12 = M2C_FIELD(var_r5_2, u8 *, -1);
                                var_r5_2 -= 1;
                                var_r30 -= 1;
                                M2C_FIELD(var_r30, u8 *, -1) = temp_r0_12;
                                var_ctr_6 -= 1;
                            } while (var_ctr_6 != 0);
                        }
                    }
                } else {
                    var_r30 -= 1;
                    M2C_FIELD(var_r30, s8 *, -1) = 0x30;
                }
                if ((s8) spC != 0) {
                    M2C_FIELD(var_r30, s8 *, -1) = 0x2D;
                } else {
                    temp_r0_13 = M2C_FIELD(arg1, u8 *, 1);
                    if (temp_r0_13 == 1) {
                        M2C_FIELD(var_r30, s8 *, -1) = 0x2B;
                    } else if (temp_r0_13 == 2) {
                        M2C_FIELD(var_r30, s8 *, -1) = 0x20;
                    }
                }
                return;
            }
            break;
        }
        break;
    case 0x49:                                      /* switch 1 */
        if (farg0 < (f32) lbl_8038B108) {
            temp_r28 = arg0 - 5;
            if (*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80) {
                fn_801FA8E4((u32) temp_r28, (u32) (&@stringBase0_8021CB18 + 1), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4((u32) temp_r28, (u32) (&@stringBase0_8021CB18 + 6), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
            }
        } else {
            temp_r28_2 = arg0 - 4;
            if (*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80) {
                fn_801FA8E4((u32) temp_r28_2, (u32) (&@stringBase0_8021CB18 + 0xB), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4((u32) temp_r28_2, (u32) (&@stringBase0_8021CB18 + 0xF), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
            }
        }
        return;
    case 0x4E:                                      /* switch 1 */
        if ((s8) spC != 0) {
            temp_r28_3 = arg0 - 5;
            if (*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80) {
                fn_801FA8E4(temp_r28_3, (u32) (&@stringBase0_8021CB18 + 0x13), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4(temp_r28_3, (u32) (&@stringBase0_8021CB18 + 0x18), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
            }
        } else {
            temp_r28_4 = arg0 - 4;
            if (*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80) {
                fn_801FA8E4(temp_r28_4, (u32) (&@stringBase0_8021CB18 + 0x1D), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4(temp_r28_4, (u32) (&@stringBase0_8021CB18 + 0x21), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
            }
        }
        return;
    }
}