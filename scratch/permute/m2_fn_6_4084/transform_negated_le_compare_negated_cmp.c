#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct S_fn_6_4084_0 {
    u8 * f_000;
    u8 pad_004[0xC];
    u8 * f_010;
    u8 pad_014[0x1];
    u8 f_015;
    u8 pad_016[0x36];
    s32 f_04C;
    u8 pad_050[0xC];
    f32 f_05C;
    f32 f_060;
    u8 pad_064[0x24];
    s32 f_088;
    u8 pad_08C[0x4];
    s32 f_090;
    u8 pad_094[0x4];
    s32 f_098;
    u8 pad_09C[0x1C];
    f32 f_0B8;
    u8 pad_0BC[0x80];
    u8 f_13C;
    u8 f_13D;
    u8 pad_13E[0x1];
    u8 f_13F;
    u8 pad_140[0x1];
    u8 f_141;
    u8 f_142;
    u8 f_143;
    u8 f_144;
    u8 f_145;
    u8 f_146;
    u8 f_147;
    u8 f_148;
    u8 f_149;
    u8 f_14A;
    u8 f_14B;
    u8 pad_14C[0x18];
    u8 * f_164;
    u8 pad_168[0x58];
    u8 f_1C0;
    u8 pad_1C1[0x13];
    u8 * f_1D4;
} S_fn_6_4084_0;
typedef struct S_fn_6_4084_1 {
    u8 pad_000[0x10];
    u8 * f_010;
    u8 pad_014[0x6];
    u8 f_01A;
    u8 pad_01B[0x6];
    u8 f_021;
    u8 f_022;
    u8 pad_023[0x8D];
    s32 f_0B0;
} S_fn_6_4084_1;
typedef struct S_fn_6_4084_2 {
    f32 f_000;
    u8 pad_004[0xC];
    u8 * f_010;
} S_fn_6_4084_2;
extern s32 fn_6_9954();
extern s32 fn_8001CBE8();
extern s32 fn_800C5590();
extern void * fn_800A0984();
extern void fn_6_63EC();
extern void fn_6_65FC();
extern void fn_8001B3F4();
extern void fn_8001CA04();
extern void fn_8001CAB4();
extern void fn_8001CC8C();
extern void fn_800916E8(s32, s32, s32, s32, f32, f32);
extern void fn_80091E9C();
extern void fn_8_4144();
extern void fn_8_4174();
extern void fn_8_4E04();
extern void memcpy(void);
extern void memset(s32, s32, s32);
extern void strlen(u32, ...);
extern const f32 lbl_6_rodata_510;
extern const f32 lbl_6_rodata_514;
extern u8 jumptable_6_data_9C4[];
extern u8 lbl_6_bss_0[];
extern u8 lbl_6_data_4C[];
extern u8 lbl_6_rodata_6C8[];
extern u8 lbl_6_rodata_71C[];
extern u8 lbl_802995E0[];

s32 fn_6_4084(S_fn_6_4084_0 *arg0, S_fn_6_4084_1 *arg1, S_fn_6_4084_2 *arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1) {
    f32 temp_f1;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r3_12;
    s32 var_r8;
    s8 temp_r3_10;
    s8 var_r4;
    s8 var_r4_2;
    u32 temp_r0_3;
    u32 temp_r3_11;
    u32 temp_r3_8;
    u8 *temp_r3_13;
    u8 *temp_r3_14;
    u8 *temp_r3_15;
    u8 *temp_r3_16;
    u8 *temp_r3_19;
    u8 *temp_r3_20;
    u8 *temp_r3_22;
    u8 *temp_r3_23;
    u8 *temp_r3_27;
    u8 *temp_r3_28;
    u8 *temp_r3_2;
    u8 *temp_r3_37;
    u8 *temp_r3_38;
    u8 *temp_r3_39;
    u8 *temp_r3_3;
    u8 *temp_r3_40;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_r4_3;
    u8 temp_r4_4;
    u8 temp_r4_5;
    u8 temp_r7;
    void *temp_r28;
    void *temp_r3;
    void *temp_r3_17;
    void *temp_r3_18;
    void *temp_r3_21;
    void *temp_r3_24;
    void *temp_r3_25;
    void *temp_r3_26;
    void *temp_r3_29;
    void *temp_r3_30;
    void *temp_r3_31;
    void *temp_r3_32;
    void *temp_r3_33;
    void *temp_r3_34;
    void *temp_r3_35;
    void *temp_r3_36;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_9;
    void *temp_ret;
    void *temp_ret_10;
    void *temp_ret_11;
    void *temp_ret_12;
    void *temp_ret_13;
    void *temp_ret_14;
    void *temp_ret_15;
    void *temp_ret_2;
    void *temp_ret_3;
    void *temp_ret_4;
    void *temp_ret_5;
    void *temp_ret_6;
    void *temp_ret_7;
    void *temp_ret_8;
    void *temp_ret_9;

    temp_f1 = (*arg0).f_060;
    if (temp_f1 == lbl_6_rodata_514) {
        arg0->f_149 = 0;
    }
    if ((s8) arg0->f_149 != 0) {
        temp_r3 = fn_800A0984((s32) (s8) arg0->f_13D, 0x100);
        if (temp_r3 != NULL) {
            M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
        }
        if (temp_r3 != NULL) {
            arg0->f_149 = 0;
        }
        return 0;
    }
    temp_r0 = arg0->f_13C;
    switch ((s8) temp_r0) {                         /* switch 1 */
    case 0x2D:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            (*arg0).f_143 = 4;
            arg0->f_1D4 = (u8 *) M2C_FIELD(lbl_6_bss_0, void **, 0x260) + 0x228;
            arg0->f_05C = lbl_6_rodata_514;
            fn_8_4E04();
            arg0->f_088 = 2;
            temp_r3_2 = arg0->f_1D4;
            if ((temp_r3_2 != NULL) && ((u32) M2C_FIELD(temp_r3_2, u32 *, 0) != 0U)) {
                arg0->f_098 = 0;
                temp_r3_3 = arg0->f_1D4;
                fn_8_4144((s32) M2C_FIELD(temp_r3_3, u32 *, 0), 0, *((s16 *) ((u8 *) M2C_FIELD(temp_r3_3, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1, 0);
                fn_8_4174((s32) M2C_FIELD(arg0->f_1D4, u32 *, 0), 0, 0);
                arg0->f_090 = *((s16 *) ((u8 *) M2C_FIELD(arg0->f_1D4, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1;
                arg0->f_088 = 0;
                arg0->f_0B8 = lbl_6_rodata_514;
            }
            arg0->f_13C = 0x2E;
            arg0->f_142 = 2;
            arg0->f_14B = 1;
        }
        break;
    case 0x2E:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            memset((s32) &arg0->f_1C0, 0, (s8) arg0->f_144 + 1);
            arg0->f_13F = 0;
            arg0->f_141 = 0;
            arg0->f_13C = 0x30;
            fn_8001CC8C((s32) (lbl_6_bss_0 + 0x264));
        }
        break;
    case 0x2F:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            arg0->f_13C = 0x30;
        }
        break;
    case 0x30:                                      /* switch 1 */
  temp_r3_4 = temp_ret;
   temp_ret = fn_800A0984((s32) (s8) arg0->f_13D, 0x100);
        if (temp_r3_4 != NULL) {
            M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
        }
        if (temp_r3_4 != NULL) {
            temp_r0_2 = arg0->f_141;
            switch ((s32) temp_r0_2) {              /* switch 2; irregular */
            case 0x64:                              /* switch 2 */
                if ((s32) arg2 != 0) {
                    temp_r3_12 = (s32) (s8) arg0->f_13D;
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    if (temp_r29 != 3) {
                        if (temp_r29 < 3) {
                            if (!(temp_r29 >= 2)) {
                                var_r8 = 0;
                            } else {
                                var_r8 = (temp_r3_12 * 126) - 63;
                            }
                        } else if (temp_r29 < 5) {
                            var_r8 = (temp_r3_12 * 42) - 63;
                        } else {
                            var_r8 = 0;
                        }
                    } else {
                        var_r8 = (temp_r3_12 * 63) - 63;
                    }
                    fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                } else {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                }
                arg0->f_142 = 0;
                break;
            case 0x65:                              /* switch 2 */
                if ((s32) arg2 != 0) {
                    temp_r3_12 = (s32) (s8) arg0->f_13D;
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    if (temp_r29 != 3) {
                        if (temp_r29 < 3) {
                            if (temp_r29 < 2) {
                                var_r8 = 0;
                            } else {
                                var_r8 = (temp_r3_12 * 126) - 63;
                            }
                        } else if (temp_r29 < 5) {
                            var_r8 = (temp_r3_12 * 42) - 63;
                        } else {
                            var_r8 = 0;
                        }
                    } else {
                        var_r8 = (temp_r3_12 * 63) - 63;
                    }
                    fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                } else {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                }
                arg0->f_142 = 1;
                break;
            case 0x66:                              /* switch 2 */
                if ((s32) arg2 != 0) {
                    temp_r3_12 = (s32) (s8) arg0->f_13D;
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    if (temp_r29 != 3) {
                        if (temp_r29 < 3) {
                            if (temp_r29 < 2) {
                                var_r8 = 0;
                            } else {
                                var_r8 = (temp_r3_12 * 126) - 63;
                            }
                        } else if (temp_r29 < 5) {
                            var_r8 = (temp_r3_12 * 42) - 63;
                        } else {
                            var_r8 = 0;
                        }
                    } else {
                        var_r8 = (temp_r3_12 * 63) - 63;
                    }
                    fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                } else {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                }
                arg0->f_142 = 2;
                break;
            case 0x67:                              /* switch 2 */
                if ((s32) arg2 != 0) {
                    temp_r3_12 = (s32) (s8) arg0->f_13D;
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    if (temp_r29 != 3) {
                        if (temp_r29 < 3) {
                            if (temp_r29 < 2) {
                                var_r8 = 0;
                            } else {
                                var_r8 = (temp_r3_12 * 126) - 63;
                            }
                        } else if (temp_r29 < 5) {
                            var_r8 = (temp_r3_12 * 42) - 63;
                        } else {
                            var_r8 = 0;
                        }
                    } else {
                        var_r8 = (temp_r3_12 * 63) - 63;
                    }
                    fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                } else {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                }
                arg0->f_142 = 3;
                break;
            case 0xC8:                              /* switch 2 */
                if ((s8) arg0->f_13F != 0) {
                    if ((s32) arg2 != 0) {
                        temp_r3_12 = (s32) (s8) arg0->f_13D;
                        temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                        if (temp_r29 != 3) {
                            if (temp_r29 < 3) {
                                if (temp_r29 < 2) {
                                    var_r8 = 0;
                                } else {
                                    var_r8 = (temp_r3_12 * 126) - 63;
                                }
                            } else if (temp_r29 < 5) {
                                var_r8 = (temp_r3_12 * 42) - 63;
                            } else {
                                var_r8 = 0;
                            }
                        } else {
                            var_r8 = (temp_r3_12 * 63) - 63;
                        }
                        fn_800916E8(temp_r3_12, 0xF0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    } else {
                        fn_80091E9C(0xF0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    }
                    arg0->f_13F -= arg0->f_14B;
                    M2C_FIELD((arg0 + (s8) arg0->f_13F), s8 *, 0x1C0) = 0;
                }
                break;
            case 0xC9:                              /* switch 2 */
                fn_6_65FC((u8 *) arg0, (s32) arg2);
                break;
            default:                                /* switch 2 */
                if ((s8) M2C_FIELD(lbl_6_bss_0, u8 *, 0x42C) == 0) {
                    M2C_FIELD(lbl_6_bss_0, u8 *, 0x42C) = 1U;
                    M2C_FIELD(lbl_6_bss_0, u8 **, 0x428) = lbl_6_rodata_6C8;
                }
                if ((s8) M2C_FIELD(lbl_6_bss_0, u8 *, 0x434) == 0) {
                    M2C_FIELD(lbl_6_bss_0, u8 *, 0x434) = 1U;
                    M2C_FIELD(lbl_6_bss_0, u8 **, 0x430) = lbl_6_rodata_71C;
                }
                temp_r7 = arg0->f_13F;
                if ((s8) temp_r7 >= (s8) arg0->f_144) {
                    var_r8 = -1;
                } else {
                    var_r8 = 0;
                    arg0->f_13F = temp_r7 + 1;
                    M2C_FIELD((arg0 + (s8) temp_r7), u8 *, 0x1C0) = (u8) *((u8 *) *(lbl_6_data_4C + ((s8) arg0->f_142 * 8))+ arg0->f_141);
                    M2C_FIELD((arg0 + (s8) arg0->f_13F), s8 *, 0x1C0) = 0;
                }
                if (var_r8 != 0) {
                    if ((s32) arg2 != 0) {
                        temp_r3_12 = (s32) (s8) arg0->f_13D;
                        temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                        if (temp_r29 != 3) {
                            if (temp_r29 < 3) {
                                if (temp_r29 < 2) {
                                    var_r8 = 0;
                                } else {
                                    var_r8 = (temp_r3_12 * 126) - 63;
                                }
                            } else if (temp_r29 < 5) {
                                var_r8 = (temp_r3_12 * 42) - 63;
                            } else {
                                var_r8 = 0;
                            }
                        } else {
                            var_r8 = (temp_r3_12 * 63) - 63;
                        }
                        fn_800916E8(temp_r3_12, 0xF1, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    } else {
                        fn_80091E9C(0xF1, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    }
                } else if ((s32) arg2 != 0) {
                    temp_r3_12 = (s32) (s8) arg0->f_13D;
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    if (temp_r29 != 3) {
                        if (temp_r29 < 3) {
                            if (temp_r29 < 2) {
                                var_r8 = 0;
                            } else {
                                var_r8 = (temp_r3_12 * 126) - 63;
                            }
                        } else if (temp_r29 < 5) {
                            var_r8 = (temp_r3_12 * 42) - 63;
                        } else {
                            var_r8 = 0;
                        }
                    } else {
                        var_r8 = (temp_r3_12 * 63) - 63;
                    }
                    fn_800916E8(temp_r3_12, 0xEF, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                } else {
                    fn_80091E9C(0xEF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                }
                break;
            }
            goto block_213;
        }
        temp_ret_2 = fn_800A0984((s32) (s8) arg0->f_13D, 0x1000);
        temp_r3_5 = temp_ret_2;
        if (temp_r3_5 != NULL) {
            M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
        }
        if (temp_r3_5 != NULL) {
            fn_6_65FC((u8 *) arg0, (s32) arg2);
        } else {
            temp_ret_3 = fn_800A0984((s32) (s8) arg0->f_13D, 0x200);
            temp_r3_6 = temp_ret_3;
            if (temp_r3_6 != NULL) {
                M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
            }
            if (temp_r3_6 != NULL) {
                if ((s8) arg0->f_13F != 0) {
                    if ((s32) arg2 != 0) {
                        temp_r3_12 = (s32) (s8) arg0->f_13D;
                        temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                        if (temp_r29 != 3) {
                            if (temp_r29 < 3) {
                                if (temp_r29 < 2) {
                                    var_r8 = 0;
                                } else {
                                    var_r8 = (temp_r3_12 * 126) - 63;
                                }
                            } else if (temp_r29 < 5) {
                                var_r8 = (temp_r3_12 * 42) - 63;
                            } else {
                                var_r8 = 0;
                            }
                        } else {
                            var_r8 = (temp_r3_12 * 63) - 63;
                        }
                        fn_800916E8(temp_r3_12, 0xF0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    } else {
                        fn_80091E9C(0xF0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    }
                    arg0->f_13F -= arg0->f_14B;
                    M2C_FIELD((arg0 + (s8) arg0->f_13F), s8 *, 0x1C0) = 0;
                    goto block_213;
                }
                if ((s32) arg2 != 0) {
                    temp_r3_12 = (s32) (s8) arg0->f_13D;
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    if (temp_r29 != 3) {
                        if (temp_r29 < 3) {
                            if (temp_r29 < 2) {
                                var_r8 = 0;
                            } else {
                                var_r8 = (temp_r3_12 * 126) - 63;
                            }
                        } else if (temp_r29 < 5) {
                            var_r8 = (temp_r3_12 * 42) - 63;
                        } else {
                            var_r8 = 0;
                        }
                    } else {
                        var_r8 = (temp_r3_12 * 63) - 63;
                    }
                    fn_800916E8(temp_r3_12, 0xED, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                } else {
                    fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                }
                arg0->f_13C = 0x33;
            } else {
                temp_ret_4 = fn_800A0984((s32) (s8) arg0->f_13D, 0x40);
                temp_r3_7 = temp_ret_4;
                if (temp_r3_7 != NULL) {
                    M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
                }
                if (temp_r3_7 != NULL) {
                    if ((s32) arg2 != 0) {
                        temp_r3_12 = (s32) (s8) arg0->f_13D;
                        temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                        if (temp_r29 != 3) {
                            if (temp_r29 < 3) {
                                if (temp_r29 < 2) {
                                    var_r8 = 0;
                                } else {
                                    var_r8 = (temp_r3_12 * 126) - 63;
                                }
                            } else if (temp_r29 < 5) {
                                var_r8 = (temp_r3_12 * 42) - 63;
                            } else {
                                var_r8 = 0;
                            }
                        } else {
                            var_r8 = (temp_r3_12 * 63) - 63;
                        }
                        fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    } else {
                        fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    }
                    temp_r0_3 = (s8) arg0->f_142 + 1;
                    temp_r3_8 = temp_r0_3 >> 0x1FU;
                    arg0->f_142 = (((temp_r0_3 & 1) ^ temp_r3_8) - temp_r3_8) + 2;
                    temp_r29 = (s8) arg0->f_142 * 8;
                    if ((u8) arg0->f_141 < 0x64U) {
                        strlen(*(lbl_6_data_4C + temp_r29));
                        var_r4 = (s8) arg0->f_14B;
                        if ((u8) arg0->f_141 >= (u32) ((u32) M2C_ERROR(/* Read from unset register $r3 */) / (u32) var_r4)) {
                            do {
                                strlen(*(lbl_6_data_4C + temp_r29), (u32) var_r4);
                                var_r4 = (s8) arg0->f_141;
                                temp_r0_4 = var_r4 - 0xC;
                                arg0->f_141 = temp_r0_4;
                            } while (temp_r0_4 >= (u32) ((u32) M2C_ERROR(/* Read from unset register $r3 */) / (u32) (s8) arg0->f_14B));
                        }
                    }
                } else {
                    temp_r3_9 = fn_800A0984((s32) (s8) arg0->f_13D, 0x20);
                    if (temp_r3_9 != NULL) {
                        M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
                    }
                    if (temp_r3_9 != NULL) {
                        if ((s32) arg2 != 0) {
                            temp_r3_12 = (s32) (s8) arg0->f_13D;
                            temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                            if (temp_r29 != 3) {
                                if (temp_r29 < 3) {
                                    if (temp_r29 < 2) {
                                        var_r8 = 0;
                                    } else {
                                        var_r8 = (temp_r3_12 * 126) - 63;
                                    }
                                } else if (temp_r29 < 5) {
                                    var_r8 = (temp_r3_12 * 42) - 63;
                                } else {
                                    var_r8 = 0;
                                }
                            } else {
                                var_r8 = (temp_r3_12 * 63) - 63;
                            }
                            fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                        } else {
                            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                        }
                        temp_r4 = arg0->f_142;
                        temp_r3_10 = temp_r4 + 1;
                        arg0->f_142 = (u8) temp_r3_10;
                        temp_r3_11 = (u32) temp_r3_10 >> 0x1FU;
                        arg0->f_142 = (((temp_r3_10 & 1) ^ temp_r3_11) - temp_r3_11) + 2;
                        temp_r29_2 = (s8) arg0->f_142 * 8;
                        if ((u8) arg0->f_141 < 0x64U) {
                            strlen(*(lbl_6_data_4C + temp_r29_2), (u32) temp_r4);
                            var_r4_2 = (s8) arg0->f_14B;
                            if ((u8) arg0->f_141 >= (u32) ((u32) M2C_ERROR(/* Read from unset register $r3 */) / (u32) var_r4_2)) {
                                do {
                                    strlen(*(lbl_6_data_4C + temp_r29_2), (u32) var_r4_2);
                                    var_r4_2 = (s8) arg0->f_141;
                                    temp_r0_5 = var_r4_2 - 0xC;
                                    arg0->f_141 = temp_r0_5;
                                } while (temp_r0_5 >= (u32) ((u32) M2C_ERROR(/* Read from unset register $r3 */) / (u32) (s8) arg0->f_14B));
                            }
                        }
                    }
                }
block_213:
                temp_r3_12 = fn_6_9954((s32) arg0);
                switch (temp_r3_12) {               /* switch 3; irregular */
                case 0:                             /* switch 3 */
                    break;
                case -1:                            /* switch 3 */
                    if ((s32) arg2 != 0) {
                        temp_r3_12 = (s32) (s8) arg0->f_13D;
                        temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                        if (temp_r29 != 3) {
                            if (temp_r29 < 3) {
                                if (temp_r29 < 2) {
                                    var_r8 = 0;
                                } else {
                                    var_r8 = (temp_r3_12 * 126) - 63;
                                }
                            } else if (temp_r29 < 5) {
                                var_r8 = (temp_r3_12 * 42) - 63;
                            } else {
                                var_r8 = 0;
                            }
                        } else {
                            var_r8 = (temp_r3_12 * 63) - 63;
                        }
                        fn_800916E8(temp_r3_12, 0xF1, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    } else {
                        fn_80091E9C(0xF1, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    }
                    break;
                case 1:                             /* switch 3 */
                    if ((s32) arg2 != 0) {
                        temp_r3_12 = (s32) (s8) arg0->f_13D;
                        temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                        if (temp_r29 != 3) {
                            if (temp_r29 < 3) {
                                if (temp_r29 < 2) {
                                    var_r8 = 0;
                                } else {
                                    var_r8 = (temp_r3_12 * 126) - 63;
                                }
                            } else if (temp_r29 < 5) {
                                var_r8 = (temp_r3_12 * 42) - 63;
                            } else {
                                var_r8 = 0;
                            }
                        } else {
                            var_r8 = (temp_r3_12 * 63) - 63;
                        }
                        fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    } else {
                        fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    }
                    break;
                }
            }
        }
        break;
    case 0x31:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            arg0->f_13C = 0x35;
        case 0x35:                                  /* switch 1 */
            if ((s32) arg0->f_088 == 1) {
                arg0->f_143 = 5;
                arg0->f_1D4 = (u8 *) M2C_FIELD(lbl_6_bss_0, void **, 0x260) + 0x23C;
                arg0->f_05C = lbl_6_rodata_514;
                fn_8_4E04();
                arg0->f_088 = 2;
                temp_r3_13 = arg0->f_1D4;
                if ((temp_r3_13 != NULL) && ((u32) M2C_FIELD(temp_r3_13, u32 *, 0) != 0U)) {
                    arg0->f_098 = 0;
                    temp_r3_14 = arg0->f_1D4;
                    fn_8_4144((s32) M2C_FIELD(temp_r3_14, u32 *, 0), 0, *((s16 *) ((u8 *) M2C_FIELD(temp_r3_14, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1, 0);
                    fn_8_4174((s32) M2C_FIELD(arg0->f_1D4, u32 *, 0), 0, 0);
                    arg0->f_090 = *((s16 *) ((u8 *) M2C_FIELD(arg0->f_1D4, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1;
                    arg0->f_088 = 0;
                    arg0->f_0B8 = lbl_6_rodata_514;
                }
                arg0->f_13C = 0x36;
            }
        case 0x36:                                  /* switch 1 */
            if ((s32) arg0->f_088 == 1) {
                arg0->f_13C = 0x37;
                arg0->f_145 = 0;
                temp_r3_15 = arg0->f_1D4;
                if ((temp_r3_15 != NULL) && ((u32) M2C_FIELD(temp_r3_15, u32 *, 0) != 0U)) {
                    arg0->f_098 = 1;
                    temp_r3_16 = arg0->f_1D4;
                    fn_8_4144((s32) M2C_FIELD(temp_r3_16, u32 *, 0), 0, *((s16 *) ((u8 *) M2C_FIELD(temp_r3_16, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1, 0);
                    fn_8_4174((s32) M2C_FIELD(arg0->f_1D4, u32 *, 0), 0, 0);
                    arg0->f_090 = *((s16 *) ((u8 *) M2C_FIELD(arg0->f_1D4, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1;
                    arg0->f_088 = 0;
                }
            }
        }
        break;
    case 0x37:                                      /* switch 1 */
        temp_ret_5 = fn_800A0984((s32) (s8) arg0->f_13D, 0x100);
        temp_r3_17 = temp_ret_5;
        if (temp_r3_17 != NULL) {
            M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
        }
        if (temp_r3_17 != NULL) {
            if ((s32) arg2 != 0) {
                temp_r3_12 = (s32) (s8) arg0->f_13D;
                temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                if (temp_r29 != 3) {
                    if (temp_r29 < 3) {
                        if (temp_r29 < 2) {
                            var_r8 = 0;
                        } else {
                            var_r8 = (temp_r3_12 * 126) - 63;
                        }
                    } else if (temp_r29 < 5) {
                        var_r8 = (temp_r3_12 * 42) - 63;
                    } else {
                        var_r8 = 0;
                    }
                } else {
                    var_r8 = (temp_r3_12 * 63) - 63;
                }
                fn_800916E8(temp_r3_12, 0xDF, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            } else {
                fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            }
            arg0->f_13C = 0x39;
            arg0->f_147 = 4;
        } else {
            temp_ret_6 = fn_800A0984((s32) (s8) arg0->f_13D, 0x200);
            temp_r3_18 = temp_ret_6;
            if (temp_r3_18 != NULL) {
                M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
            }
            if (temp_r3_18 != NULL) {
                if (arg1 != NULL) {
                    if ((s32) arg2 != 0) {
                        temp_r3_12 = (s32) (s8) arg0->f_13D;
                        temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                        if (temp_r29 != 3) {
                            if (temp_r29 < 3) {
                                if (temp_r29 < 2) {
                                    var_r8 = 0;
                                } else {
                                    var_r8 = (temp_r3_12 * 126) - 63;
                                }
                            } else if (temp_r29 < 5) {
                                var_r8 = (temp_r3_12 * 42) - 63;
                            } else {
                                var_r8 = 0;
                            }
                        } else {
                            var_r8 = (temp_r3_12 * 63) - 63;
                        }
                        fn_800916E8(temp_r3_12, 0xED, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    } else {
                        fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    }
                    arg0->f_13C = 0x2F;
                    arg0->f_143 = 4;
                    arg0->f_1D4 = (u8 *) M2C_FIELD(lbl_6_bss_0, void **, 0x260) + 0x228;
                    arg0->f_05C = lbl_6_rodata_514;
                    fn_8_4E04();
                    arg0->f_088 = 2;
                    temp_r3_19 = arg0->f_1D4;
                    if ((temp_r3_19 != NULL) && ((u32) M2C_FIELD(temp_r3_19, u32 *, 0) != 0U)) {
                        arg0->f_098 = 1;
                        temp_r3_20 = arg0->f_1D4;
                        fn_8_4144((s32) M2C_FIELD(temp_r3_20, u32 *, 0), 0, *((s16 *) ((u8 *) M2C_FIELD(temp_r3_20, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1, 0);
                        fn_8_4174((s32) M2C_FIELD(arg0->f_1D4, u32 *, 0), 0, 0);
                        arg0->f_090 = *((s16 *) ((u8 *) M2C_FIELD(arg0->f_1D4, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1;
                        arg0->f_088 = 0;
                    }
                } else {
                    if ((s32) arg2 != 0) {
                        temp_r3_12 = (s32) (s8) arg0->f_13D;
                        temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                        if (temp_r29 != 3) {
                            if (temp_r29 < 3) {
                                if (temp_r29 < 2) {
                                    var_r8 = 0;
                                } else {
                                    var_r8 = (temp_r3_12 * 126) - 63;
                                }
                            } else if (temp_r29 < 5) {
                                var_r8 = (temp_r3_12 * 42) - 63;
                            } else {
                                var_r8 = 0;
                            }
                        } else {
                            var_r8 = (temp_r3_12 * 63) - 63;
                        }
                        fn_800916E8(temp_r3_12, 0xED, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    } else {
                        fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    }
                    arg0->f_13C = 0x33;
                }
            } else {
                temp_ret_7 = fn_800A0984((s32) (s8) arg0->f_13D, 0x800);
                temp_r3_21 = temp_ret_7;
                if (temp_r3_21 != NULL) {
                    M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
                }
                if (temp_r3_21 != NULL) {
                    if ((s32) arg2 != 0) {
                        temp_r3_12 = (s32) (s8) arg0->f_13D;
                        temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                        if (temp_r29 != 3) {
                            if (temp_r29 < 3) {
                                if (temp_r29 < 2) {
                                    var_r8 = 0;
                                } else {
                                    var_r8 = (temp_r3_12 * 126) - 63;
                                }
                            } else if (temp_r29 < 5) {
                                var_r8 = (temp_r3_12 * 42) - 63;
                            } else {
                                var_r8 = 0;
                            }
                        } else {
                            var_r8 = (temp_r3_12 * 63) - 63;
                        }
                        fn_800916E8(temp_r3_12, 0xDF, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    } else {
                        fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    }
                    temp_r3_22 = arg0->f_1D4;
                    if ((temp_r3_22 != NULL) && ((u32) M2C_FIELD(temp_r3_22, u32 *, 0) != 0U)) {
                        arg0->f_098 = 2;
                        temp_r3_23 = arg0->f_1D4;
                        fn_8_4144((s32) M2C_FIELD(temp_r3_23, u32 *, 0), 0, *((s16 *) ((u8 *) M2C_FIELD(temp_r3_23, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1, 0);
                        fn_8_4174((s32) M2C_FIELD(arg0->f_1D4, u32 *, 0), 0, 0);
                        arg0->f_090 = *((s16 *) ((u8 *) M2C_FIELD(arg0->f_1D4, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1;
                        arg0->f_088 = 0;
                    }
                    arg0->f_13C = 0x38;
                    arg0->f_146 = 0;
                } else {
                    temp_ret_8 = fn_800A0984((s32) (s8) arg0->f_13D, 1);
                    temp_r3_24 = temp_ret_8;
                    if (temp_r3_24 != NULL) {
                        M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
                    }
                    if (temp_r3_24 != NULL) {
                        if ((s32) arg2 != 0) {
                            temp_r3_12 = (s32) (s8) arg0->f_13D;
                            temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                            if (temp_r29 != 3) {
                                if (temp_r29 < 3) {
                                    if (temp_r29 < 2) {
                                        var_r8 = 0;
                                    } else {
                                        var_r8 = (temp_r3_12 * 126) - 63;
                                    }
                                } else if (temp_r29 < 5) {
                                    var_r8 = (temp_r3_12 * 42) - 63;
                                } else {
                                    var_r8 = 0;
                                }
                            } else {
                                var_r8 = (temp_r3_12 * 63) - 63;
                            }
                            fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                        } else {
                            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                        }
                        temp_r5 = lbl_6_bss_0 + 0x264;
                        M2C_FIELD(temp_r5, u8 *, 0x10) = (u8) (((s8) M2C_FIELD(temp_r5, u8 *, 0x10) + 2) % 3);
                    } else {
                        temp_r3_25 = fn_800A0984((s32) (s8) arg0->f_13D, 2);
                        if (temp_r3_25 != NULL) {
                            M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
                        }
                        if (temp_r3_25 != NULL) {
                            if ((s32) arg2 != 0) {
                                temp_r3_12 = (s32) (s8) arg0->f_13D;
                                temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                                if (temp_r29 != 3) {
                                    if (temp_r29 < 3) {
                                        if (temp_r29 < 2) {
                                            var_r8 = 0;
                                        } else {
                                            var_r8 = (temp_r3_12 * 126) - 63;
                                        }
                                    } else if (temp_r29 < 5) {
                                        var_r8 = (temp_r3_12 * 42) - 63;
                                    } else {
                                        var_r8 = 0;
                                    }
                                } else {
                                    var_r8 = (temp_r3_12 * 63) - 63;
                                }
                                fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                            } else {
                                fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                            }
                            temp_r5_2 = lbl_6_bss_0 + 0x264;
                            temp_r4_2 = M2C_FIELD(temp_r5_2, u8 *, 0x10);
                            M2C_FIELD(temp_r5_2, u8 *, 0x10) = (u8) (temp_r4_2 + 1);
                            M2C_FIELD(temp_r5_2, u8 *, 0x10) = (u8) ((temp_r4_2 + 1) % 3);
                        }
                    }
                }
            }
        }
        break;
    case 0x38:                                      /* switch 1 */
        temp_ret_9 = fn_800A0984((s32) (s8) arg0->f_13D, 0x200);
        temp_r3_26 = temp_ret_9;
        if (temp_r3_26 != NULL) {
            M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
        }
        if (temp_r3_26 != NULL) {
            if ((s32) arg2 != 0) {
                temp_r3_12 = (s32) (s8) arg0->f_13D;
                temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                if (temp_r29 != 3) {
                    if (temp_r29 < 3) {
                        if (temp_r29 < 2) {
                            var_r8 = 0;
                        } else {
                            var_r8 = (temp_r3_12 * 126) - 63;
                        }
                    } else if (temp_r29 < 5) {
                        var_r8 = (temp_r3_12 * 42) - 63;
                    } else {
                        var_r8 = 0;
                    }
                } else {
                    var_r8 = (temp_r3_12 * 63) - 63;
                }
                fn_800916E8(temp_r3_12, 0xED, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            } else {
                fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
            }
            temp_r3_27 = arg0->f_1D4;
            if ((temp_r3_27 != NULL) && ((u32) M2C_FIELD(temp_r3_27, u32 *, 0) != 0U)) {
                arg0->f_098 = 1;
                temp_r3_28 = arg0->f_1D4;
                fn_8_4144((s32) M2C_FIELD(temp_r3_28, u32 *, 0), 0, *((s16 *) ((u8 *) M2C_FIELD(temp_r3_28, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1, 0);
                fn_8_4174((s32) M2C_FIELD(arg0->f_1D4, u32 *, 0), 0, 0);
                arg0->f_090 = *((s16 *) ((u8 *) M2C_FIELD(arg0->f_1D4, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1;
                arg0->f_088 = 0;
            }
            arg0->f_13C = 0x37;
            arg0->f_148 = 0;
        } else {
            temp_ret_10 = fn_800A0984((s32) (s8) arg0->f_13D, 1);
            temp_r3_29 = temp_ret_10;
            if (temp_r3_29 != NULL) {
                M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
            }
            if (temp_r3_29 != NULL) {
                if ((s32) arg2 != 0) {
                    temp_r3_12 = (s32) (s8) arg0->f_13D;
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    if (temp_r29 != 3) {
                        if (temp_r29 < 3) {
                            if (temp_r29 < 2) {
                                var_r8 = 0;
                            } else {
                                var_r8 = (temp_r3_12 * 126) - 63;
                            }
                        } else if (temp_r29 < 5) {
                            var_r8 = (temp_r3_12 * 42) - 63;
                        } else {
                            var_r8 = 0;
                        }
                    } else {
                        var_r8 = (temp_r3_12 * 63) - 63;
                    }
                    fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                } else {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                }
                arg0->f_146 = ((s8) arg0->f_146 + 2) % 3;
            } else {
                temp_r3_30 = fn_800A0984((s32) (s8) arg0->f_13D, 2);
                if (temp_r3_30 != NULL) {
                    M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
                }
                if (temp_r3_30 != NULL) {
                    if ((s32) arg2 != 0) {
                        temp_r3_12 = (s32) (s8) arg0->f_13D;
                        temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                        if (temp_r29 != 3) {
                            if (temp_r29 < 3) {
                                if (temp_r29 < 2) {
                                    var_r8 = 0;
                                } else {
                                    var_r8 = (temp_r3_12 * 126) - 63;
                                }
                            } else if (temp_r29 < 5) {
                                var_r8 = (temp_r3_12 * 42) - 63;
                            } else {
                                var_r8 = 0;
                            }
                        } else {
                            var_r8 = (temp_r3_12 * 63) - 63;
                        }
                        fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    } else {
                        fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    }
                    temp_r4_3 = arg0->f_146;
                    arg0->f_146 = (u8) (temp_r4_3 + 1);
                    arg0->f_146 = (temp_r4_3 + 1) % 3;
                }
            }
        }
        break;
    case 0x39:                                      /* switch 1 */
        temp_ret_11 = fn_800A0984((s32) (s8) arg0->f_13D, 0x100);
        temp_r3_31 = temp_ret_11;
        if (temp_r3_31 != NULL) {
            M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
        }
        if (temp_r3_31 != NULL) {
            if ((s32) arg0->f_147 == 4) {
                if ((s32) arg2 != 0) {
                    temp_r3_12 = (s32) (s8) arg0->f_13D;
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    if (temp_r29 != 3) {
                        if (temp_r29 < 3) {
                            if (temp_r29 < 2) {
                                var_r8 = 0;
                            } else {
                                var_r8 = (temp_r3_12 * 126) - 63;
                            }
                        } else if (temp_r29 < 5) {
                            var_r8 = (temp_r3_12 * 42) - 63;
                        } else {
                            var_r8 = 0;
                        }
                    } else {
                        var_r8 = (temp_r3_12 * 63) - 63;
                    }
                    fn_800916E8(temp_r3_12, 0xDF, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                } else {
                    fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                }
                if (arg1 != NULL) {
                    temp_r28 = arg0 + (((s8) arg0->f_13D * 0x3C) + 0x2DC);
                    M2C_FIELD(temp_r28, u8 *, 0x21) = fn_8001CBE8();
                    fn_8001CAB4((s32) (s8) M2C_FIELD(temp_r28, u8 *, 0x21));
                    memcpy();
                    fn_8001CA04((u32) (s8) M2C_FIELD(temp_r28, u8 *, 0x21), (u32) &arg0->f_1C0);
                    M2C_FIELD(temp_r28, u8 *, 0x22) = (u8) M2C_FIELD(temp_r28, u8 *, 0x21);
                } else {
                    fn_6_63EC(M2C_FIELD(lbl_6_bss_0, u8 **, 0x418), lbl_6_bss_0 + 0x264);
                }
                arg0->f_13C = 0x3A;
            } else {
                if ((s32) arg2 != 0) {
                    temp_r3_12 = (s32) (s8) arg0->f_13D;
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    if (temp_r29 != 3) {
                        if (temp_r29 < 3) {
                            if (temp_r29 < 2) {
                                var_r8 = 0;
                            } else {
                                var_r8 = (temp_r3_12 * 126) - 63;
                            }
                        } else if (temp_r29 < 5) {
                            var_r8 = (temp_r3_12 * 42) - 63;
                        } else {
                            var_r8 = 0;
                        }
                    } else {
                        var_r8 = (temp_r3_12 * 63) - 63;
                    }
                    fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                } else {
                    fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                }
                temp_r4_4 = arg0->f_147;
                arg0->f_147 = (u8) (temp_r4_4 + 1);
                arg0->f_147 = (temp_r4_4 + 1) % 5;
            }
        } else {
            temp_ret_12 = fn_800A0984((s32) (s8) arg0->f_13D, 0x200);
            temp_r3_32 = temp_ret_12;
            if (temp_r3_32 != NULL) {
                M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
            }
            if (temp_r3_32 != NULL) {
                if ((s32) arg2 != 0) {
                    temp_r3_12 = (s32) (s8) arg0->f_13D;
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    if (temp_r29 != 3) {
                        if (temp_r29 < 3) {
                            if (temp_r29 < 2) {
                                var_r8 = 0;
                            } else {
                                var_r8 = (temp_r3_12 * 126) - 63;
                            }
                        } else if (temp_r29 < 5) {
                            var_r8 = (temp_r3_12 * 42) - 63;
                        } else {
                            var_r8 = 0;
                        }
                    } else {
                        var_r8 = (temp_r3_12 * 63) - 63;
                    }
                    fn_800916E8(temp_r3_12, 0xED, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                } else {
                    fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                }
                arg0->f_13C = 0x37;
            } else {
                temp_ret_13 = fn_800A0984((s32) (s8) arg0->f_13D, 8);
                temp_r3_33 = temp_ret_13;
                if (temp_r3_33 != NULL) {
                    M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
                }
                if (temp_r3_33 != NULL) {
                    if ((s32) arg2 != 0) {
                        temp_r3_12 = (s32) (s8) arg0->f_13D;
                        temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                        if (temp_r29 != 3) {
                            if (temp_r29 < 3) {
                                if (temp_r29 < 2) {
                                    var_r8 = 0;
                                } else {
                                    var_r8 = (temp_r3_12 * 126) - 63;
                                }
                            } else if (temp_r29 < 5) {
                                var_r8 = (temp_r3_12 * 42) - 63;
                            } else {
                                var_r8 = 0;
                            }
                        } else {
                            var_r8 = (temp_r3_12 * 63) - 63;
                        }
                        fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    } else {
                        fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                    }
                    arg0->f_147 = ((s8) arg0->f_147 + 4) % 5;
                } else {
                    temp_ret_14 = fn_800A0984((s32) (s8) arg0->f_13D, 4);
                    temp_r3_34 = temp_ret_14;
                    if (temp_r3_34 != NULL) {
                        M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
                    }
                    if (temp_r3_34 != NULL) {
                        if ((s32) arg2 != 0) {
                            temp_r3_12 = (s32) (s8) arg0->f_13D;
                            temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                            if (temp_r29 != 3) {
                                if (temp_r29 < 3) {
                                    if (temp_r29 < 2) {
                                        var_r8 = 0;
                                    } else {
                                        var_r8 = (temp_r3_12 * 126) - 63;
                                    }
                                } else if (temp_r29 < 5) {
                                    var_r8 = (temp_r3_12 * 42) - 63;
                                } else {
                                    var_r8 = 0;
                                }
                            } else {
                                var_r8 = (temp_r3_12 * 63) - 63;
                            }
                            fn_800916E8(temp_r3_12, 0xE0, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                        } else {
                            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                        }
                        temp_r4_5 = arg0->f_147;
                        arg0->f_147 = (u8) (temp_r4_5 + 1);
                        arg0->f_147 = (temp_r4_5 + 1) % 5;
                    } else {
                        temp_ret_15 = fn_800A0984((s32) (s8) arg0->f_13D, 1);
                        temp_r3_35 = temp_ret_15;
                        if (temp_r3_35 != NULL) {
                            M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
                        }
                        if (temp_r3_35 == NULL) {
                            temp_r3_36 = fn_800A0984((s32) (s8) arg0->f_13D, 2);
                            if (temp_r3_36 != NULL) {
                                M2C_FIELD(M2C_FIELD(lbl_6_bss_0, void **, 0x260), s32 *, 0xB0) = 0;
                            }
                            if (temp_r3_36 != NULL) {
                                goto block_507;
                            }
                        } else {
block_507:
                            if ((s32) arg0->f_147 != 4) {
                                if ((s32) arg2 != 0) {
                                    temp_r3_12 = (s32) (s8) arg0->f_13D;
                                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                    temp_r29 = (s32) (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x1A);
                                    if (temp_r29 != 3) {
                                        if (temp_r29 < 3) {
                                            if (temp_r29 < 2) {
                                                var_r8 = 0;
                                            } else {
                                                var_r8 = (temp_r3_12 * 126) - 63;
                                            }
                                        } else if (temp_r29 < 5) {
                                            var_r8 = (temp_r3_12 * 42) - 63;
                                        } else {
                                            var_r8 = 0;
                                        }
                                    } else {
                                        var_r8 = (temp_r3_12 * 63) - 63;
                                    }
                                    fn_800916E8(temp_r3_12, 0xF2, var_r8, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                                } else {
                                    fn_80091E9C(0xF2, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
                                }
                                temp_r3_37 = &(lbl_6_bss_0 + 0x264)[(s8) arg0->f_147];
                                M2C_FIELD(temp_r3_37, u8 *, 0x15) = (u8) (1 - M2C_FIELD(temp_r3_37, u8 *, 0x15));
                            }
                        }
                    }
                }
            }
        }
        break;
    case 0x3A:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            temp_r3_38 = arg0->f_1D4;
            if ((temp_r3_38 != NULL) && ((u32) M2C_FIELD(temp_r3_38, u32 *, 0) != 0U)) {
                arg0->f_098 = 4;
                temp_r3_39 = arg0->f_1D4;
                fn_8_4144((s32) M2C_FIELD(temp_r3_39, u32 *, 0), 0, *((s16 *) ((u8 *) M2C_FIELD(temp_r3_39, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1, 0);
                fn_8_4174((s32) M2C_FIELD(arg0->f_1D4, u32 *, 0), 0, 0);
                arg0->f_090 = *((s16 *) ((u8 *) M2C_FIELD(arg0->f_1D4, s32 *, 0x10) + (arg0->f_098 * 0x10))) - 1;
                arg0->f_088 = 0;
            }
            arg0->f_13C = 0x3B;
        }
        break;
    case 0x3B:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            arg0->f_164 = (u8 *) fn_800C5590((s32) arg0, arg0->f_04C, 1, 0xC, 0xC, 0xD);
            fn_8001B3F4();
            arg0->f_13C = 0x34;
            arg0->f_14A = 0;
        }
        break;
    case 0x34:                                      /* switch 1 */
        temp_r3_40 = arg0->f_164;
        if ((temp_r3_40 == NULL) || ((u32) (*temp_r3_40 + 0x10000) == -1U)) {
            arg0->f_13C = 0x32;
        }
        break;
    }
    return (s32) (s8) arg0->f_13C;
}
