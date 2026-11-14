#include "types.h"










#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK __va_arg(M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F6CC4(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801FA020(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801FAB00(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801FBCBC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801FC0C8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 saved_reg_lr;

__declspec(section ".data") extern M2C_UNK lbl_80298858;

extern "C" u32 fn_801F9674(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0) {
    s32 sp1C;
    u8 sp18;
    s32 sp14;
    s32 __attribute__((aligned(16))) sp10;
    M2C_UNK spC;
    u32 saved_reg_r19;
    u32 saved_reg_r20;
    u32 saved_reg_r21;
    u32 saved_reg_r23;
    u32 saved_reg_r24;
    u32 saved_reg_r25;
    u32 sp1B;
    u32 sp1A;
    u32 sp19;
    u8 sp8;                                         /* compiler-managed */
    f32 temp_ret_3;
    f32 var_f1;
    f64 temp_f1;
                    goto block_84;
    u32 var_r24;
    s32 temp_cr0_eq_3;
    s32 temp_cr0_eq_4;
    s32 var_r27;
    s8 temp_r3_2;
    s8 temp_r3_3;
    s8 temp_r3_4;
    s8 temp_r3_6;
    s8 temp_r3_7;
    s8 var_r29;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 var_r0;
    u32 var_r17;
    u32 var_r17_2;
    u32 var_r19;
    u32 var_r20;
    u32 var_r21;
    u32 var_r22;
    u32 var_r23;
    s32 temp_cr0_eq_2;
    u32 var_r25;
    u32 var_r26;
    u32 var_r28;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3;
    u8 temp_r3_5;

    var_r19 = saved_reg_r19;
    var_r20 = saved_reg_r20;
    var_r21 = saved_reg_r21;
    var_r23 = saved_reg_r23;
    var_r24 = saved_reg_r24;
    var_r25 = saved_reg_r25;
    var_r26 = arg2;
    var_r29 = 0;
    var_r28 = 0;
    var_r27 = 0;
loop_190:
    temp_r0 = M2C_FIELD(var_r26, M2C_UNK *, 0);
    if ((s8) temp_r0 != 0) {
        if (*((u8 *)&lbl_80298858 + (u8) (s8) temp_r0) & 6) {
            do {
                temp_r0_2 = M2C_FIELD(var_r26, u8 *, 1);
                var_r26 += 1;
            } while (*((u8 *)&lbl_80298858 + temp_r0_2) & 6);
loop_6:
  temp_r3 = ((u8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
   sp8 = temp_r3;
            if (*((u8 *)&lbl_80298858 + temp_r3) & 6) {
                var_r29 += 1;
                goto loop_6;
            }
            ((M2C_UNK (*)(u32, s8, M2C_UNK)) arg0)(arg1, (s8) temp_r3, 1);
            goto loop_190;
        }
        if ((s8) temp_r0 != 0x25) {
            temp_r3_2 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
            sp8 = temp_r3_2;
            if ((s32) (u8) (s8) temp_r0 != temp_r3_2) {
                ((M2C_UNK (*)(u32, s8, M2C_UNK)) arg0)(arg1, (s8) (temp_r3_2 & 0xFF), 1);
            } else {
                var_r29 += 1;
                var_r26 += 1;
                goto loop_190;
            }
        } else {
            temp_ret = fn_801FA020(var_r26, (u32) &sp18, M2C_ERROR(/* Read from unset register $r5 */));
            var_f1 = M2C_BITWISE(f32, temp_ret);
            var_r26 = temp_ret;
            if ((!sp18) && (sp1B != 0x25)) {
                temp_ret_2 = __va_arg(arg3, 1U);
                var_f1 = M2C_BITWISE(f32, temp_ret_2);
                var_r22 = M2C_FIELD(temp_ret_2, M2C_UNK *, 0);
            } else {
                var_r22 = 0;
            }
            if ((sp1B == 0x6E) || (temp_ret_3 = ((f32 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 2), var_f1 = temp_ret_3, ((M2C_BITWISE(s32, temp_ret_3) == 0) != 0))) {
                switch ((s32) sp1B) {               /* switch 1; irregular */
                case 0x64:                          /* switch 1 */
                    var_r17 = 0xA;
block_52:
                    if (sp1A == 4) {
                        temp_ret_4 = fn_801FBCBC(var_r17, (u32) sp1C, arg0, arg1, (u32) &sp14, (u32) &sp10, (u32) &spC);
                        var_r24 = (u32) (u64) temp_ret_4;
                        var_r23 = temp_ret_4;
                    }
                    if (sp1A != 4) {
                        var_r25 = fn_801FC0C8(var_r17, (u32) sp1C, arg0, arg1, (u32) &sp14, (u32) &sp10, (u32) &spC);
                    }
                    if (sp14 != 0) {
                        var_r29 += sp14;
                        if (sp1A == 4) {
                            if (sp10 != 0) {
                                var_r20 = 0 - var_r24;
                                var_r0 = -(s32) var_r23 - !M2C_CARRY;
                            } else {
                                var_r20 = var_r24;
                                var_r0 = var_r23;
                            }
                            var_r19 = var_r0;
                        } else {
                            var_r3 = var_r25;
                            if (sp10 != 0) {
                                var_r3 = (u32) -(s32) var_r25;
                            }
                            var_r21 = var_r3;
                        }
                        if (var_r22 != 0) {
                            switch ((s32) sp1A) {   /* switch 2; irregular */
                            case 0:                 /* switch 2 */
                                M2C_FIELD(var_r22, s8 *, 0) = var_r21;
                                break;
                            case 1:                 /* switch 2 */
                                M2C_FIELD(var_r22, s8 *, 0) = (s8) var_r21;
                                break;
                            case 2:                 /* switch 2 */
                                M2C_FIELD(var_r22, s8 *, 0) = (s16) var_r21;
                                break;
                            case 3:                 /* switch 2 */
                                M2C_FIELD(var_r22, s8 *, 0) = var_r21;
                                break;
                            case 4:                 /* switch 2 */
                                M2C_FIELD(var_r22, u32 *, 4) = var_r20;
                                M2C_FIELD(var_r22, s8 *, 0) = var_r19;
                                break;
                            }
                            var_r28 += 1;
                        }
                        var_r27 += 1;
                        goto loop_190;
                    }
                    break;
                case 0x69:                          /* switch 1 */
                    var_r17 = 0;
                    goto block_52;
                case 0x6F:                          /* switch 1 */
                    var_r17_2 = 8;
block_84:
                    if (sp1A == 4) {
                        temp_ret_5 = fn_801FBCBC(var_r17_2, (u32) sp1C, arg0, arg1, (u32) &sp14, (u32) &sp10, (u32) &spC);
                        var_r24 = (u32) (u64) temp_ret_5;
                        var_r23 = temp_ret_5;
                    }
                    if (sp1A != 4) {
                        var_r25 = fn_801FC0C8(var_r17_2, (u32) sp1C, arg0, arg1, (u32) &sp14, (u32) &sp10, (u32) &spC);
                    }
                    if (sp14 != 0) {
                        var_r29 += sp14;
                        if (sp10 != 0) {
                            if (sp1A == 4) {
                                var_r24 = 0 - var_r24;
                                var_r23 = -(s32) var_r23 - !M2C_CARRY;
                            } else {
                                var_r25 = (u32) -(s32) var_r25;
                            }
                        }
                        if (var_r22 != 0) {
                            switch ((s32) sp1A) {   /* switch 3; irregular */
                            case 0:                 /* switch 3 */
                                M2C_FIELD(var_r22, s8 *, 0) = var_r25;
                                break;
                            case 1:                 /* switch 3 */
                                M2C_FIELD(var_r22, s8 *, 0) = (s8) var_r25;
                                break;
                            case 2:                 /* switch 3 */
                                M2C_FIELD(var_r22, s8 *, 0) = (s16) var_r25;
                                break;
                            case 3:                 /* switch 3 */
                                M2C_FIELD(var_r22, s8 *, 0) = var_r25;
                                break;
                            case 4:                 /* switch 3 */
                                M2C_FIELD(var_r22, u32 *, 4) = var_r24;
                                M2C_FIELD(var_r22, s8 *, 0) = var_r23;
                                break;
                            }
                            var_r28 += 1;
                        }
                        var_r27 += 1;
                        goto loop_190;
                    }
                    break;
                case 0x75:                          /* switch 1 */
                    var_r17_2 = 0xA;
    s32 temp_cr0_eq;
                case 0x78:                          /* switch 1 */
                case 0x58:                          /* switch 1 */
                    var_r17_2 = 0x10;
                    goto block_84;
                default:                            /* switch 1 */
                    temp_f1 = M2C_BITWISE(f64, fn_801FAB00((u32) sp1C, arg0, arg1, (u32) &sp14, (u32) &spC, var_f1));
                    if (sp14 != 0) {
                        var_r29 += sp14;
                        if (var_r22 != 0) {
                            switch ((s32) sp1A) {   /* switch 4; irregular */
                            case 0:                 /* switch 4 */
                                M2C_FIELD(var_r22, s8 *, 0) = (f32) temp_f1;
                                break;
                            case 5:                 /* switch 4 */
                                M2C_FIELD(var_r22, s8 *, 0) = temp_f1;
                                break;
                            case 6:                 /* switch 4 */
                                M2C_FIELD(var_r22, s8 *, 0) = temp_f1;
                                break;
                            }
                            var_r28 += 1;
                        }
                        var_r27 += 1;
                        goto loop_190;
                    }
                    break;
                case 0x63:                          /* switch 1 */
                    if (sp19 == 0) {
                        sp1C = 1;
                    }
                    if (var_r22 != 0) {
                        sp14 = 0;
loop_130:
                        temp_cr0_eq = sp1C == 0;
                        sp1C -= 1;
                        if (temp_cr0_eq == 0) {
                            temp_r3_3 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
                            if (temp_r3_3 != -1) {
                                sp8 = temp_r3_3;
                                if (sp1A == 7) {
                                    fn_801F6CC4(var_r22, (u32) &sp8, 1U);
                                    var_r22 += 1;
                                } else {
                                    M2C_FIELD(var_r22, M2C_UNK *, 0) = temp_r3_3;
                                    var_r22 += 1;
                                }
                                sp14 += 1;
                                goto loop_130;
                            }
                        }
                        if (sp14 != 0) {
                            var_r29 += sp14;
                            var_r28 += 1;
                            goto block_139;
                        }
                    } else {
                        sp14 = 0;
loop_136:
                        temp_cr0_eq_2 = sp1C == 0;
                        sp1C -= 1;
                        if (temp_cr0_eq_2 == 0) {
                            temp_r3_4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
                            sp8 = temp_r3_4;
                            if (temp_r3_4 != -1) {
                                sp14 += 1;
                                goto loop_136;
                            }
                        }
                        if (sp14 != 0) {
block_139:
                            var_r27 += 1;
                            goto loop_190;
                        }
                    }
                    break;
                case 0x25:                          /* switch 1 */
loop_142:
                    temp_r3_5 = ((u8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
                    sp8 = temp_r3_5;
                    if (*((u8 *)&lbl_80298858 + temp_r3_5) & 6) {
                        var_r29 += 1;
                        goto loop_142;
                    }
                    if ((s8) temp_r3_5 != 0x25) {
                        ((M2C_UNK (*)(u32, M2C_UNK)) arg0)(arg1, 1);
                    } else {
                        var_r29 += 1;
                        goto loop_190;
                    }
                    break;
                case 0x73:                          /* switch 1 */
                    sp8 = ((u8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
loop_148:
                    if (*((u8 *)&lbl_80298858 + (u8) (s8) sp8) & 6) {
                        var_r29 += 1;
                        sp8 = ((u8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
                        goto loop_148;
                    }
                    ((M2C_UNK (*)(u32, M2C_UNK)) arg0)(arg1, 1);
                    /* fallthrough */
                case 0x5B:                          /* switch 1 */
                    if (var_r22 != 0) {
                        sp14 = 0;
loop_156:
                        temp_cr0_eq_3 = sp1C == 0;
                        sp1C -= 1;
                        if (temp_cr0_eq_3 == 0) {
                            temp_r3_6 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
                            sp8 = temp_r3_6;
                            if ((temp_r3_6 != -1) && (M2C_FIELD(&(&sp18)[((u32) temp_r3_6 >> 3U) & 0x1F], u8 *, 8) & (1 << ((temp_r3_6 & 0xFF) & 7)))) {
                                if (sp1A == 7) {
                                    fn_801F6CC4(var_r22, (u32) &sp8, 1U);
                                    var_r22 += 2;
                                } else {
                                    M2C_FIELD(var_r22, M2C_UNK *, 0) = (temp_r3_6 & 0xFF);
                                    var_r22 += 1;
                                }
                                sp14 += 1;
                                goto loop_156;
                            }
                        }
                        if (sp14 == 0) {
                            ((M2C_UNK (*)(u32, s8, M2C_UNK)) arg0)(arg1, (s8) (u8) sp8, 1);
                        } else {
                            var_r29 += sp14;
                            if (sp1A == 7) {
                                M2C_FIELD(var_r22, M2C_UNK *, 0) = 0;
                            } else {
                                M2C_FIELD(var_r22, M2C_UNK *, 0) = 0U;
                            }
                            var_r28 += 1;
                            goto block_173;
                        }
                    } else {
                        sp14 = 0;
loop_167:
                        temp_cr0_eq_4 = sp1C == 0;
                        sp1C -= 1;
                        if (temp_cr0_eq_4 == 0) {
                            temp_r3_7 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
                            sp8 = temp_r3_7;
                            if ((temp_r3_7 != -1) && (M2C_FIELD(&(&sp18)[((u32) temp_r3_7 >> 3U) & 0x1F], u8 *, 8) & (1 << ((temp_r3_7 & 0xFF) & 7)))) {
                                sp14 += 1;
                                goto loop_167;
                            }
                        }
                        if (sp14 == 0) {
                            ((M2C_UNK (*)(u32, s8, M2C_UNK)) arg0)(arg1, (s8) (u8) sp8, 1);
                        } else {
                            var_r29 += sp14;
block_173:
                            if (sp1C >= 0) {
                                ((M2C_UNK (*)(u32, s8, M2C_UNK)) arg0)(arg1, (s8) (u8) sp8, 1);
                            }
                            var_r27 += 1;
                        }
                        goto loop_190;
                    }
                    break;
                case 0x6E:                          /* switch 1 */
                    if (var_r22 != 0) {
                        switch ((s32) sp1A) {       /* switch 5; irregular */
                        case 0:                     /* switch 5 */
                            M2C_FIELD(var_r22, s8 *, 0) = (s32) var_r29;
                            break;
                        case 2:                     /* switch 5 */
                            M2C_FIELD(var_r22, s8 *, 0) = (s16) var_r29;
                            break;
                        case 3:                     /* switch 5 */
                            M2C_FIELD(var_r22, s8 *, 0) = (s32) var_r29;
                            break;
                        case 1:                     /* switch 5 */
                            M2C_FIELD(var_r22, s8 *, 0) = var_r29;
                            break;
                        case 4:                     /* switch 5 */
                            M2C_FIELD(var_r22, u32 *, 4) = (u32) var_r29;
                            M2C_FIELD(var_r22, s8 *, 0) = (s32) (var_r29 >> 0x1F);
                            break;
                        }
                    }
                    goto loop_190;
                }
            }
        }
    }
    if ((((s32 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 2) != 0) && (var_r27 == 0)) {
        return -1U;
    }
    return var_r28;
}
