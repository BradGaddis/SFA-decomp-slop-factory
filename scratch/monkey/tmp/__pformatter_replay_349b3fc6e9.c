#include "types.h"

u8 *double2hex_801F8758(M2C_UNK *, s32 *, s32, s32, s32, f64); /* extern */
u8 *float2str_801F7F10(M2C_UNK *, s32 *, s32, s32, s32, f64); /* extern */
u8 *long2str_801F8DA4(s8, M2C_UNK *, s32 *, s32, s32, s32); /* extern */
u8 *longlong2str_801F8A90(s32, s32, M2C_UNK *, s32 *, s32, s32, s32); /* extern */
u8 *parse_format_801F8FFC(s8 *, u32, s32 *);        /* extern */
extern u8 @stringBase0_8021CB18;
extern M2C_UNK @wstringBase0_80385A98;

s32 __pformatter_801F779C(u32 (*arg0)(s32, u8 *, s32), s32 arg1, u8 *arg2, u32 arg3) {
    M2C_UNK sp27C;
    M2C_UNK sp27B;
    u8 sp7C;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u8 sp9;
    u8 sp8;
    s32 temp_r19;
    s32 temp_r19_2;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r23;
    s32 temp_r23_2;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r25_3;
    s32 temp_r25_5;
    s32 temp_r25_6;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r28_3;
    s32 temp_r28_4;
    s32 temp_r3_12;
    s32 temp_r5;
    s8 *temp_r3_2;
    s8 *temp_ret;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_ret_8;
    u32 temp_ret_9;
    u8 *temp_r20;
    u8 *temp_r20_2;
    u8 *temp_r3_10;
    u8 *temp_r3_14;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_9;
    u8 *temp_ret_10;
    u8 *temp_ret_2;
    u8 *temp_ret_3;
    u8 *temp_ret_4;
    u8 *temp_ret_5;
    u8 *temp_ret_6;
    u8 *temp_ret_7;
    u8 temp_r0;
    u8 temp_r25_4;
    u8 *temp_r3_11;
    void *temp_r3_13;
    void *temp_r3_4;
    void *temp_r3_8;
    u8 *phi_r26;
    f64 phi_f1;
    f64 phi_f1_2;
    s32 phi_r27;
    u32 phi_r4;
    u8 *phi_r20;
    u8 *phi_r20_2;
    s32 phi_r4_2;
    s32 phi_r22;
    s32 phi_r23;
    s8 phi_r28;
    s32 phi_r22_2;
    s32 phi_r23_2;
    s8 phi_r28_2;
    u8 phi_r0;
    u8 *phi_r20_3;
    s32 phi_r19;
    s32 phi_r25;
    u8 *phi_r20_4;
    s32 phi_r19_2;
    s32 phi_r4_3;
    s32 phi_r27_2;
    s32 phi_r19_3;
    s8 phi_r28_3;
    s16 phi_r28_4;
    u8 phi_r28_5;
    u16 phi_r28_6;
    s32 phi_r25_2;
    u8 *phi_r20_5;
    u8 *phi_r20_6;

    sp9 = 0x20;
    phi_r26 = arg2;
    phi_r27 = 0;
    phi_r22 = saved_reg_r22;
    phi_r23 = saved_reg_r23;
    phi_r28 = saved_reg_r28;
    phi_r22_2 = saved_reg_r22;
    phi_r23_2 = saved_reg_r23;
    phi_r28_2 = saved_reg_r28;
    phi_r27_2 = 0;
    phi_r28_3 = saved_reg_r28;
    phi_r28_4 = (s16) saved_reg_r28;
    phi_r28_5 = (u8) saved_reg_r28;
    phi_r28_6 = (u16) saved_reg_r28;
loop_135:
    if ((s8) *phi_r26 == 0) {
        goto block_136;
    }
    temp_ret = strchr(phi_r26, 0x25);
    temp_r3_2 = temp_ret;
    if (temp_r3_2 == NULL) {
        temp_r3_3 = strlen((s32) phi_r26, (s32) (u32) (u64) temp_ret);
        phi_r27_2 = phi_r27 + temp_r3_3;
        if ((temp_r3_3 != 0) && (arg0(arg1, phi_r26) == 0U)) {
            return -1;
        }
block_136:
        return phi_r27_2;
    }
    temp_r5 = temp_r3_2 - phi_r26;
    temp_r27 = phi_r27 + temp_r5;
    phi_r27 = temp_r27;
    phi_r27_2 = temp_r27;
    if ((temp_r5 != 0) && (arg0(arg1, phi_r26) == 0U)) {
        return -1;
    }
    temp_ret_2 = parse_format_801F8FFC(temp_r3_2, arg3, &sp6C);
    phi_r26 = temp_ret_2;
    phi_r4_3 = (s32) (u32) (u64) temp_ret_2;
    if ((s32) sp71 != 0x68) {
        if ((s32) sp71 < 0x68) {
            if ((s32) sp71 != 0x58) {
                if ((s32) sp71 < 0x58) {
                    switch ((s32) sp71) {           /* switch 1; irregular */
                    case 0x25:                      /* switch 1 */
                        sp7C = 0x25;
                        phi_r20_3 = &sp7C;
                        phi_r25 = 1;
                        phi_r20_4 = &sp7C;
                        phi_r25_2 = 1;
                        goto block_111;
                    }
                } else {
                    switch ((s32) sp71) {           /* switch 2; irregular */
                    case 0x64:                      /* switch 2 */
                        if (sp70 == 3) {
                            temp_r28 = *__va_arg(arg3, 1U);
                            phi_r28 = (s8) temp_r28;
                            phi_r28 = (s8) temp_r28;
                            phi_r28_2 = (s8) temp_r28;
                            phi_r28_3 = (s8) temp_r28;
                            phi_r28_3 = (s8) temp_r28;
                            phi_r28_4 = (s16) temp_r28;
                            phi_r28_4 = (s16) temp_r28;
                            phi_r28_5 = (u8) temp_r28;
                            phi_r28_6 = (u16) temp_r28;
                        } else if (sp70 == 4) {
                            temp_r3_4 = __va_arg(arg3, 2U);
                            temp_r22 = M2C_FIELD(temp_r3_4, s32 *, 0);
                            temp_r23 = M2C_FIELD(temp_r3_4, s32 *, 4);
                            phi_r22 = temp_r22;
                            phi_r22 = temp_r22;
                            phi_r23 = temp_r23;
                            phi_r23 = temp_r23;
                            phi_r22_2 = temp_r22;
                            phi_r23_2 = temp_r23;
                        } else {
                            temp_r28_2 = *__va_arg(arg3, 1U);
                            phi_r28 = (s8) temp_r28_2;
                            phi_r28 = (s8) temp_r28_2;
                            phi_r28_2 = (s8) temp_r28_2;
                            phi_r28_3 = (s8) temp_r28_2;
                            phi_r28_3 = (s8) temp_r28_2;
                            phi_r28_4 = (s16) temp_r28_2;
                            phi_r28_4 = (s16) temp_r28_2;
                            phi_r28_5 = (u8) temp_r28_2;
                            phi_r28_6 = (u16) temp_r28_2;
                        }
                        if (sp70 == 2) {
                            phi_r28 = (s8) phi_r28_4;
                            phi_r28 = (s8) phi_r28_4;
                            phi_r28_2 = (s8) phi_r28_4;
                            phi_r28_3 = (s8) phi_r28_4;
                            phi_r28_3 = (s8) phi_r28_4;
                            phi_r28_4 = phi_r28_4;
                            phi_r28_5 = (u8) phi_r28_4;
                            phi_r28_6 = (u16) phi_r28_4;
                        }
                        if (sp70 == 1) {
                            phi_r28 = phi_r28_3;
                            phi_r28 = phi_r28_3;
                            phi_r28_2 = phi_r28_3;
                            phi_r28_3 = phi_r28_3;
                            phi_r28_4 = (s16) phi_r28_3;
                            phi_r28_5 = (u8) phi_r28_3;
                            phi_r28_6 = (u16) phi_r28_3;
                        }
                        if (sp70 == 4) {
                            sp5C = sp6C;
                            sp60 = (s32) sp70;
                            sp64 = sp74;
                            sp68 = sp78;
                            temp_ret_3 = longlong2str_801F8A90(phi_r22, phi_r23, &sp27C, &sp5C, sp74, (s32) sp70, sp6C);
                            temp_r3_5 = temp_ret_3;
                            phi_r20_3 = temp_r3_5;
                            phi_r20_4 = temp_r3_5;
                            phi_r4_3 = (s32) (u32) (u64) temp_ret_3;
                            phi_r20_6 = temp_r3_5;
                            if (temp_r3_5 != NULL) {
                                goto block_53;
                            }
                            goto block_107;
                        }
                        sp4C = sp6C;
                        sp50 = (s32) sp70;
                        sp54 = sp74;
                        sp58 = sp78;
                        temp_ret_4 = long2str_801F8DA4(phi_r28, &sp27C, &sp4C, sp74, (s32) sp70, sp6C);
                        temp_r3_6 = temp_ret_4;
                        phi_r20_3 = temp_r3_6;
                        phi_r20_4 = temp_r3_6;
                        phi_r4_3 = (s32) (u32) (u64) temp_ret_4;
                        phi_r20_6 = temp_r3_6;
                        if (temp_r3_6 != NULL) {
block_53:
                            temp_r25 = &sp27B - phi_r20_6;
                            phi_r25 = temp_r25;
                            phi_r25_2 = temp_r25;
                            goto block_111;
                        }
                        goto block_107;
                    case 0x61:                      /* switch 2 */
                    case 0x41:                      /* switch 1 */
                        if (sp70 == 5) {
                            phi_f1_2 = *__va_arg(arg3, 3U);
                        } else {
                            phi_f1_2 = *__va_arg(arg3, 3U);
                        }
                        spC = sp6C;
                        sp10 = (s32) sp70;
                        sp14 = sp74;
                        sp18 = sp78;
                        temp_ret_5 = double2hex_801F8758(&sp27C, &spC, sp74, (s32) sp70, sp6C, phi_f1_2);
                        temp_r3_7 = temp_ret_5;
                        phi_r20_3 = temp_r3_7;
                        phi_r20_4 = temp_r3_7;
                        phi_r4_3 = (s32) (u32) (u64) temp_ret_5;
                        if (temp_r3_7 != NULL) {
                            temp_r25_2 = &sp27B - temp_r3_7;
                            phi_r25 = temp_r25_2;
                            phi_r25_2 = temp_r25_2;
                            goto block_111;
                        }
                        goto block_107;
                    case 0x63:                      /* switch 2 */
                        sp7C = (u8) *__va_arg(arg3, 1U);
                        phi_r20_3 = &sp7C;
                        phi_r25 = 1;
                        phi_r20_4 = &sp7C;
                        phi_r25_2 = 1;
                        goto block_111;
                    }
                }
            } else {
                goto block_54;
            }
        } else {
            switch ((s32) sp71) {                   /* switch 3; irregular */
            case 0x78:                              /* switch 3 */
            case 0x75:                              /* switch 3 */
            case 0x6F:                              /* switch 3 */
block_54:
                if (sp70 == 3) {
                    temp_r28_3 = *__va_arg(arg3, 1U);
                    phi_r28 = (s8) temp_r28_3;
                    phi_r28_2 = (s8) temp_r28_3;
                    phi_r28_2 = (s8) temp_r28_3;
                    phi_r28_3 = (s8) temp_r28_3;
                    phi_r28_4 = (s16) temp_r28_3;
                    phi_r28_5 = (u8) temp_r28_3;
                    phi_r28_5 = (u8) temp_r28_3;
                    phi_r28_6 = (u16) temp_r28_3;
                    phi_r28_6 = (u16) temp_r28_3;
                } else if (sp70 == 4) {
                    temp_r3_8 = __va_arg(arg3, 2U);
                    temp_r22_2 = M2C_FIELD(temp_r3_8, s32 *, 0);
                    temp_r23_2 = M2C_FIELD(temp_r3_8, s32 *, 4);
                    phi_r22 = temp_r22_2;
                    phi_r23 = temp_r23_2;
                    phi_r22_2 = temp_r22_2;
                    phi_r22_2 = temp_r22_2;
                    phi_r23_2 = temp_r23_2;
                    phi_r23_2 = temp_r23_2;
                } else {
                    temp_r28_4 = *__va_arg(arg3, 1U);
                    phi_r28 = (s8) temp_r28_4;
                    phi_r28_2 = (s8) temp_r28_4;
                    phi_r28_2 = (s8) temp_r28_4;
                    phi_r28_3 = (s8) temp_r28_4;
                    phi_r28_4 = (s16) temp_r28_4;
                    phi_r28_5 = (u8) temp_r28_4;
                    phi_r28_5 = (u8) temp_r28_4;
                    phi_r28_6 = (u16) temp_r28_4;
                    phi_r28_6 = (u16) temp_r28_4;
                }
                if (sp70 == 2) {
                    phi_r28 = (s8) phi_r28_6;
                    phi_r28_2 = (s8) phi_r28_6;
                    phi_r28_2 = (s8) phi_r28_6;
                    phi_r28_3 = (s8) phi_r28_6;
                    phi_r28_4 = (s16) phi_r28_6;
                    phi_r28_5 = (u8) phi_r28_6;
                    phi_r28_5 = (u8) phi_r28_6;
                    phi_r28_6 = phi_r28_6;
                }
                if (sp70 == 1) {
                    phi_r28 = (s8) phi_r28_5;
                    phi_r28_2 = (s8) phi_r28_5;
                    phi_r28_2 = (s8) phi_r28_5;
                    phi_r28_3 = (s8) phi_r28_5;
                    phi_r28_4 = (s16) phi_r28_5;
                    phi_r28_5 = phi_r28_5;
                    phi_r28_6 = (u16) phi_r28_5;
                }
                if (sp70 == 4) {
                    sp3C = sp6C;
                    sp40 = (s32) sp70;
                    sp44 = sp74;
                    sp48 = sp78;
                    temp_ret_6 = longlong2str_801F8A90(phi_r22_2, phi_r23_2, &sp27C, &sp3C, sp74, (s32) sp70, sp6C);
                    temp_r3_9 = temp_ret_6;
                    phi_r20_3 = temp_r3_9;
                    phi_r20_4 = temp_r3_9;
                    phi_r4_3 = (s32) (u32) (u64) temp_ret_6;
                    phi_r20_5 = temp_r3_9;
                    if (temp_r3_9 != NULL) {
                        goto block_67;
                    }
                    goto block_107;
                }
                sp2C = sp6C;
                sp30 = (s32) sp70;
                sp34 = sp74;
                sp38 = sp78;
                temp_ret_7 = long2str_801F8DA4(phi_r28_2, &sp27C, &sp2C, sp74, (s32) sp70, sp6C);
                temp_r3_10 = temp_ret_7;
                phi_r20_3 = temp_r3_10;
                phi_r20_4 = temp_r3_10;
                phi_r4_3 = (s32) (u32) (u64) temp_ret_7;
                phi_r20_5 = temp_r3_10;
                if (temp_r3_10 != NULL) {
block_67:
                    temp_r25_3 = &sp27B - phi_r20_5;
                    phi_r25 = temp_r25_3;
                    phi_r25_2 = temp_r25_3;
block_111:
                    phi_r19 = phi_r25_2;
                    phi_r19_2 = phi_r25_2;
                    phi_r19_3 = phi_r25_2;
                    if ((u8) sp6C != 0) {
                        phi_r0 = 0x20U;
                        if ((u8) sp6C == 2) {
                            phi_r0 = 0x30U;
                        }
                        sp9 = phi_r0;
                        temp_r0 = *phi_r20_3;
                        if ((((s8) temp_r0 == 0x2B) || ((s8) temp_r0 == 0x2D) || ((s8) temp_r0 == 0x20)) && ((s32) sp9 == 0x30)) {
                            if (arg0(arg1, phi_r20_3, 1) == 0U) {
                                return -1;
                            }
                            phi_r25 = phi_r25_2 - 1;
                            phi_r20_4 = phi_r20_3 + 1;
                            goto loop_124;
                        }
loop_124:
                        if (phi_r19 >= sp74) {
                            goto block_125;
                        }
                        if (arg0(arg1, &sp9, 1) == 0U) {
                            return -1;
                        }
                        temp_r19 = phi_r19 + 1;
                        phi_r19 = temp_r19;
                        phi_r19_2 = temp_r19;
                        phi_r19_3 = temp_r19;
                        goto loop_124;
                    }
block_125:
                    if ((phi_r25 != 0) && (arg0(arg1, phi_r20_4, phi_r25) == 0U)) {
                        return -1;
                    }
                    if ((u8) sp6C == 0) {
loop_133:
                        if (phi_r19_2 >= sp74) {
                            goto block_134;
                        }
                        sp8 = 0x20;
                        if (arg0(arg1, &sp8, 1) == 0U) {
                            return -1;
                        }
                        temp_r19_2 = phi_r19_2 + 1;
                        phi_r19_2 = temp_r19_2;
                        phi_r19_3 = temp_r19_2;
                        goto loop_133;
                    }
block_134:
                    temp_r27_2 = temp_r27 + phi_r19_3;
                    phi_r27 = temp_r27_2;
                    phi_r27_2 = temp_r27_2;
                    goto loop_135;
                }
                goto block_107;
            case 0x73:                              /* switch 3 */
                if (sp70 == 6) {
                    temp_r4 = *__va_arg(arg3, 1U);
                    phi_r4 = temp_r4;
                    if (temp_r4 == 0) {
                        phi_r4 = (u32) &@wstringBase0_80385A98;
                    }
                    temp_ret_8 = wcstombs((u32) &sp7C, phi_r4, 0x200U);
                    temp_r4_2 = (u32) (u64) temp_ret_8;
                    phi_r4_2 = (s32) temp_r4_2;
                    phi_r4_3 = (s32) temp_r4_2;
                    if (temp_ret_8 >= 0) {
                        phi_r20 = &sp7C;
                        phi_r20_2 = &sp7C;
                        phi_r20_3 = &sp7C;
                        phi_r20_4 = &sp7C;
                        goto block_84;
                    }
                    goto block_107;
                }
                temp_ret_9 = __va_arg(arg3, 1U);
                temp_r20 = *temp_ret_9;
                phi_r20 = temp_r20;
                phi_r20_2 = temp_r20;
                phi_r4_2 = (s32) (u32) (u64) temp_ret_9;
                phi_r20_3 = temp_r20;
                phi_r20_4 = temp_r20;
block_84:
                if (phi_r20 == NULL) {
                    phi_r20_2 = &@stringBase0_8021CB18;
                    phi_r20_3 = &@stringBase0_8021CB18;
                    phi_r20_4 = &@stringBase0_8021CB18;
                }
                if (unksp6F != 0) {
                    temp_r25_4 = *phi_r20_2;
                    temp_r20_2 = phi_r20_2 + 1;
                    phi_r20_3 = temp_r20_2;
                    phi_r25 = (s32) temp_r25_4;
                    phi_r20_4 = temp_r20_2;
                    phi_r25_2 = (s32) temp_r25_4;
                    if ((unksp6E != 0) && ((s32) temp_r25_4 > sp78)) {
                        phi_r25 = sp78;
                        phi_r25_2 = sp78;
                    }
                } else if (unksp6E != 0) {
                    temp_r3_11 = memchr(phi_r20_2, 0, sp78);
                    phi_r25 = sp78;
                    phi_r25_2 = sp78;
                    if (temp_r3_11 != NULL) {
                        temp_r25_5 = temp_r3_11 - phi_r20_2;
                        phi_r25 = temp_r25_5;
                        phi_r25_2 = temp_r25_5;
                    }
                } else {
                    temp_r3_12 = strlen((s32) phi_r20_2, phi_r4_2);
                    phi_r25 = temp_r3_12;
                    phi_r25_2 = temp_r3_12;
                }
                goto block_111;
            case 0x6E:                              /* switch 3 */
                temp_r3_13 = *__va_arg(arg3, 1U);
                switch ((s32) sp70) {               /* switch 4; irregular */
                case 0:                             /* switch 4 */
                    M2C_FIELD(temp_r3_13, s32 *, 0) = temp_r27;
                    break;
                case 2:                             /* switch 4 */
                    M2C_FIELD(temp_r3_13, s32 *, 0) = (s16) temp_r27;
                    break;
                case 3:                             /* switch 4 */
                    M2C_FIELD(temp_r3_13, s32 *, 0) = temp_r27;
                    break;
                case 4:                             /* switch 4 */
                    M2C_FIELD(temp_r3_13, s32 *, 4) = temp_r27;
                    M2C_FIELD(temp_r3_13, s32 *, 0) = (s32) (temp_r27 >> 0x1F);
                    break;
                }
                goto loop_135;
            }
        }
    } else {
    case 0x74:                                      /* switch 3 */
    case 0xFF:                                      /* switch 3 */
block_107:
        temp_r3 = strlen((s32) temp_r3_2, phi_r4_3);
        if ((temp_r3 != 0) && (arg0(arg1, (u8 *) temp_r3_2) == 0U)) {
            return -1;
        }
        return temp_r27 + temp_r3;
    }
    /* bug: did not emit code for node #68; contents below: */
    /* bug: did not emit code for node #69; contents below: */
    phi_f1 = *__va_arg(arg3, 3U);
    /* bug: did not emit code for node #70; contents below: */
    phi_f1 = *__va_arg(arg3, 3U);
    /* bug: did not emit code for node #71; contents below: */
    sp1C = sp6C;
    sp20 = (s32) sp70;
    sp24 = sp74;
    sp28 = sp78;
    temp_ret_10 = float2str_801F7F10(&sp27C, &sp1C, sp74, (s32) sp70, sp6C, phi_f1);
    temp_r3_14 = temp_ret_10;
    phi_r20_3 = temp_r3_14;
    phi_r20_4 = temp_r3_14;
    phi_r4_3 = (s32) (u32) (u64) temp_ret_10;
    /* bug: did not emit code for node #72; contents below: */
    temp_r25_6 = &sp27B - temp_r3_14;
    phi_r25 = temp_r25_6;
    phi_r25_2 = temp_r25_6;
}