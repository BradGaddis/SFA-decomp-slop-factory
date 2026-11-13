#include "types.h"

u8 *double2hex_801F8758(M2C_UNK *, s32 *, s32, s32, s32, f64); /* extern */
u8 *float2str_801F7F10(M2C_UNK *, s32 *, s32, s32, s32, f64); /* extern */
u8 *long2str_801F8DA4(s8, M2C_UNK *, s32 *, s32, s32, s32); /* extern */
u8 *longlong2str_801F8A90(s32, s32, M2C_UNK *, s32 *, s32, s32, s32); /* extern */
u8 *parse_format_801F8FFC(s8 *, u32, s32 *);        /* extern */
extern u8 @stringBase0_8021CB18;
extern M2C_UNK @wstringBase0_80385A98;

void __pformatter_801F779C(u32 (*arg0)(s32, u8 *, u8), s32 arg1, u8 *arg2, u32 arg3) {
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
    M2C_UNK *var_r4_2;
    f64 var_f1;
    f64 var_f1_2;
    s32 temp_r5;
    s32 var_r22;
    s32 var_r23;
    s32 var_r27;
    s32 var_r28;
    s8 *temp_r3;
    s8 *temp_ret;
    u32 temp_ret_8;
    u32 temp_ret_9;
    u32 var_r4;
    u8 *temp_ret_10;
    u8 *temp_ret_2;
    u8 *temp_ret_3;
    u8 *temp_ret_4;
    u8 *temp_ret_5;
    u8 *temp_ret_6;
    u8 *temp_ret_7;
    u8 *var_r20;
    u8 *var_r26;
    u8 temp_r0;
    u8 var_r0;
    u8 var_r19;
    u8 var_r25;
    void *temp_r3_2;
    void *temp_r3_3;
    u8 *temp_r3_4;
    void *temp_r3_5;

    var_r22 = saved_reg_r22;
    var_r23 = saved_reg_r23;
    var_r28 = saved_reg_r28;
    var_r26 = arg2;
    var_r27 = 0;
    sp9 = 0x20;
loop_135:
    if ((s8) *var_r26 == 0) {

    } else {
        temp_ret = strchr(var_r26, 0x25);
        temp_r3 = temp_ret;
        if (temp_r3 == NULL) {
            if ((strlen((s32) var_r26, (s32) (u32) (u64) temp_ret) != 0) && (arg0(arg1, var_r26) == 0U)) {
                return;
            }
            return;
        }
        temp_r5 = temp_r3 - var_r26;
        var_r27 += temp_r5;
        if ((temp_r5 != 0) && (arg0(arg1, var_r26) == 0U)) {
            return;
        }
        temp_ret_2 = parse_format_801F8FFC(temp_r3, arg3, &sp6C);
        var_r4 = (u32) (u64) temp_ret_2;
        var_r26 = temp_ret_2;
        if ((s32) sp71 != 0x68) {
            if ((s32) sp71 < 0x68) {
                if ((s32) sp71 != 0x58) {
                    if ((s32) sp71 < 0x58) {
                        switch ((s32) sp71) {       /* switch 1; irregular */
                        case 0x25:                  /* switch 1 */
                            var_r20 = &sp7C;
                            sp7C = 0x25;
                            var_r25 = 1;
                            goto block_111;
                        }
                    } else {
                        switch ((s32) sp71) {       /* switch 2; irregular */
                        case 0x64:                  /* switch 2 */
                            if (sp70 == 3) {
                                var_r28 = *__va_arg(arg3, 1U);
                            } else if (sp70 == 4) {
                                temp_r3_2 = __va_arg(arg3, 2U);
                                var_r22 = M2C_FIELD(temp_r3_2, s32 *, 0);
                                var_r23 = M2C_FIELD(temp_r3_2, s32 *, 4);
                            } else {
                                var_r28 = *__va_arg(arg3, 1U);
                            }
                            if (sp70 == 2) {
                                var_r28 = (s32) (s16) var_r28;
                            }
                            if (sp70 == 1) {
                                var_r28 = (s32) (s8) var_r28;
                            }
                            if (sp70 == 4) {
                                sp5C = sp6C;
                                sp60 = (s32) sp70;
                                sp64 = sp74;
                                sp68 = sp78;
                                temp_ret_3 = longlong2str_801F8A90(var_r22, var_r23, &sp27C, &sp5C, sp74, (s32) sp70, sp6C);
                                var_r4 = (u32) (u64) temp_ret_3;
                                var_r20 = temp_ret_3;
                                if (var_r20 != NULL) {
                                    goto block_53;
                                }
                                goto block_107;
                            }
                            sp4C = sp6C;
                            sp50 = (s32) sp70;
                            sp54 = sp74;
                            sp58 = sp78;
                            temp_ret_4 = long2str_801F8DA4((s8) var_r28, &sp27C, &sp4C, sp74, (s32) sp70, sp6C);
                            var_r4 = (u32) (u64) temp_ret_4;
                            var_r20 = temp_ret_4;
                            if (var_r20 != NULL) {
block_53:
                                var_r25 = &sp27B - var_r20;
                                goto block_111;
                            }
                            goto block_107;
                        case 0x61:                  /* switch 2 */
                        case 0x41:                  /* switch 1 */
                            if (sp70 == 5) {
                                var_f1 = *__va_arg(arg3, 3U);
                            } else {
                                var_f1 = *__va_arg(arg3, 3U);
                            }
                            spC = sp6C;
                            sp10 = (s32) sp70;
                            sp14 = sp74;
                            sp18 = sp78;
                            temp_ret_5 = double2hex_801F8758(&sp27C, &spC, sp74, (s32) sp70, sp6C, var_f1);
                            var_r4 = (u32) (u64) temp_ret_5;
                            var_r20 = temp_ret_5;
                            if (var_r20 != NULL) {
                                var_r25 = &sp27B - var_r20;
                                goto block_111;
                            }
                            goto block_107;
                        case 0x63:                  /* switch 2 */
                            var_r20 = &sp7C;
                            var_r25 = 1;
                            sp7C = (u8) *__va_arg(arg3, 1U);
                            goto block_111;
                        }
                    }
                } else {
                    goto block_54;
                }
            } else {
                switch ((s32) sp71) {               /* switch 3; irregular */
                case 0x78:                          /* switch 3 */
                case 0x75:                          /* switch 3 */
                case 0x6F:                          /* switch 3 */
block_54:
                    if (sp70 == 3) {
                        var_r28 = *__va_arg(arg3, 1U);
                    } else if (sp70 == 4) {
                        temp_r3_3 = __va_arg(arg3, 2U);
                        var_r22 = M2C_FIELD(temp_r3_3, s32 *, 0);
                        var_r23 = M2C_FIELD(temp_r3_3, s32 *, 4);
                    } else {
                        var_r28 = *__va_arg(arg3, 1U);
                    }
                    if (sp70 == 2) {
                        var_r28 = (s32) (u16) var_r28;
                    }
                    if (sp70 == 1) {
                        var_r28 = (s32) (u8) var_r28;
                    }
                    if (sp70 == 4) {
                        sp3C = sp6C;
                        sp40 = (s32) sp70;
                        sp44 = sp74;
                        sp48 = sp78;
                        temp_ret_6 = longlong2str_801F8A90(var_r22, var_r23, &sp27C, &sp3C, sp74, (s32) sp70, sp6C);
                        var_r4 = (u32) (u64) temp_ret_6;
                        var_r20 = temp_ret_6;
                        if (var_r20 != NULL) {
                            goto block_67;
                        }
                        goto block_107;
                    }
                    sp2C = sp6C;
                    sp30 = (s32) sp70;
                    sp34 = sp74;
                    sp38 = sp78;
                    temp_ret_7 = long2str_801F8DA4((s8) var_r28, &sp27C, &sp2C, sp74, (s32) sp70, sp6C);
                    var_r4 = (u32) (u64) temp_ret_7;
                    var_r20 = temp_ret_7;
                    if (var_r20 != NULL) {
block_67:
                        var_r25 = &sp27B - var_r20;
block_111:
                        var_r19 = var_r25;
                        if ((u8) sp6C != 0) {
                            var_r0 = 0x20;
                            if ((u8) sp6C == 2) {
                                var_r0 = 0x30;
                            }
                            sp9 = var_r0;
                            temp_r0 = *var_r20;
                            if ((((s8) temp_r0 == 0x2B) || ((s8) temp_r0 == 0x2D) || ((s8) temp_r0 == 0x20)) && ((s32) sp9 == 0x30)) {
                                if (arg0(arg1, var_r20, 1U) == 0U) {
                                    return;
                                }
                                var_r20 += 1;
                                var_r25 -= 1;
                                goto loop_124;
                            }
loop_124:
                            if ((s32) var_r19 >= sp74) {
                                goto block_125;
                            }
                            if (arg0(arg1, &sp9, 1U) == 0U) {
                                return;
                            }
                            var_r19 += 1;
                            goto loop_124;
                        }
block_125:
                        if (((s32) var_r25 != 0) && (arg0(arg1, var_r20, var_r25) == 0U)) {
                            return;
                        }
                        if ((u8) sp6C == 0) {
loop_133:
                            if ((s32) var_r19 >= sp74) {
                                goto block_134;
                            }
                            sp8 = 0x20;
                            if (arg0(arg1, &sp8, 1U) == 0U) {
                                return;
                            }
                            var_r19 += 1;
                            goto loop_133;
                        }
block_134:
                        var_r27 += var_r19;
                        goto loop_135;
                    }
                    goto block_107;
                case 0x73:                          /* switch 3 */
                    if (sp70 == 6) {
                        var_r4_2 = *__va_arg(arg3, 1U);
                        if (var_r4_2 == NULL) {
                            var_r4_2 = &@wstringBase0_80385A98;
                        }
                        temp_ret_8 = wcstombs((u32) &sp7C, (u32) var_r4_2, 0x200U);
                        var_r4 = (u32) (u64) temp_ret_8;
                        if (temp_ret_8 >= 0) {
                            var_r20 = &sp7C;
                            goto block_84;
                        }
                        goto block_107;
                    }
                    temp_ret_9 = __va_arg(arg3, 1U);
                    var_r4 = (u32) (u64) temp_ret_9;
                    var_r20 = *temp_ret_9;
block_84:
                    if (var_r20 == NULL) {
                        var_r20 = &@stringBase0_8021CB18;
                    }
                    if (unksp6F != 0) {
                        var_r25 = *var_r20;
                        var_r20 += 1;
                        if ((unksp6E != 0) && ((s32) var_r25 > sp78)) {
                            var_r25 = (u8) sp78;
                        }
                    } else if (unksp6E != 0) {
                        var_r25 = (u8) sp78;
                        temp_r3_4 = memchr(var_r20, 0, (s32) var_r25);
                        if (temp_r3_4 != NULL) {
                            var_r25 = temp_r3_4 - var_r20;
                        }
                    } else {
                        var_r25 = strlen((s32) var_r20, (s32) var_r4);
                    }
                    goto block_111;
                case 0x6E:                          /* switch 3 */
                    temp_r3_5 = *__va_arg(arg3, 1U);
                    switch ((s32) sp70) {           /* switch 4; irregular */
                    case 0:                         /* switch 4 */
                        M2C_FIELD(temp_r3_5, s32 *, 0) = var_r27;
                        break;
                    case 2:                         /* switch 4 */
                        M2C_FIELD(temp_r3_5, s32 *, 0) = (s16) var_r27;
                        break;
                    case 3:                         /* switch 4 */
                        M2C_FIELD(temp_r3_5, s32 *, 0) = var_r27;
                        break;
                    case 4:                         /* switch 4 */
                        M2C_FIELD(temp_r3_5, s32 *, 4) = var_r27;
                        M2C_FIELD(temp_r3_5, s32 *, 0) = (s32) (var_r27 >> 0x1F);
                        break;
                    }
                    goto loop_135;
                }
            }
        } else {
        case 0x74:                                  /* switch 3 */
        case 0xFF:                                  /* switch 3 */
block_107:
            if ((strlen((s32) temp_r3, (s32) var_r4) != 0) && (arg0(arg1, (u8 *) temp_r3) == 0U)) {

            }
        }
    }
    /* bug: did not emit code for node #68; contents below: */
    /* bug: did not emit code for node #69; contents below: */
    var_f1_2 = *__va_arg(arg3, 3U);
    /* bug: did not emit code for node #70; contents below: */
    var_f1_2 = *__va_arg(arg3, 3U);
    /* bug: did not emit code for node #71; contents below: */
    sp1C = sp6C;
    sp20 = (s32) sp70;
    sp24 = sp74;
    sp28 = sp78;
    temp_ret_10 = float2str_801F7F10(&sp27C, &sp1C, sp74, (s32) sp70, sp6C, var_f1_2);
    var_r4 = (u32) (u64) temp_ret_10;
    var_r20 = temp_ret_10;
    /* bug: did not emit code for node #72; contents below: */
    var_r25 = &sp27B - var_r20;
}