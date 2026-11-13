#include "types.h"

extern u32 fn_11_32938(); /* extern */
extern s32 fn_11_33588();         /* extern */
extern M2C_UNK fn_11_35784(); /* extern */
extern M2C_UNK fn_11_3AD28();                        /* extern */
extern void fn_11_33AC4();
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern u8 lbl_80385C90;
extern u32 *lbl_80386450;

s32 fn_11_32010(s32 arg0, u8 arg1, s32 arg2) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    s32 temp_r0;
    s32 *var_r17;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r24;
    s32 var_r25;
    s32 var_r3;
    s8 var_r20;
    s8 var_r21;
    u32 *temp_r3;
    u32 *var_r4;
    u32 temp_r3_4;
    u32 var_r18;
    u8 temp_r3_3;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_r4_3;
    u8 temp_r4_4;
    u8 temp_r4_5;
    u8 temp_r4_6;
    u8 *temp_r3_2;
    u8 *var_r19;
    u8 *var_r23;
    u8 *var_r31;
    u8 *var_r3_2;

    var_r19 = NULL;
    if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == arg1) {
        var_r19 = M2C_FIELD(lbl_80386450, void **, 4);
    } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == arg1) {
        var_r19 = M2C_FIELD(lbl_80386450, void **, 0x1C);
    } else {
        temp_r3 = lbl_80386450 + 0x30;
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) == arg1) {
            var_r19 = M2C_FIELD(temp_r3, void **, 4);
        } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x18) == arg1) {
            var_r19 = M2C_FIELD(temp_r3, void **, 0x1C);
        } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x30) == arg1) {
            var_r19 = M2C_FIELD(temp_r3, void **, 0x34);
        } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x48) == arg1) {
            var_r19 = M2C_FIELD(temp_r3, void **, 0x4C);
        } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x60) == arg1) {
            var_r19 = M2C_FIELD(temp_r3, void **, 0x64);
        } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x78) == arg1) {
            var_r19 = M2C_FIELD(temp_r3, void **, 0x7C);
        }
    }
    if (var_r19 == NULL) {
        return 0;
    }
    if ((s32) M2C_FIELD(var_r19, s32 *, 4) == 0) {
        return 0;
    }
    var_r4 = lbl_80386450;
    var_r3 = 0;
    var_ctr = 8;
loop_21:
    if (arg1 == (u32) *var_r4) {
        var_r3_2 = M2C_FIELD((lbl_80386450 + (var_r3 * 0x18)), void **, 8);
    } else {
        var_r4 += 0x18;
        var_r3 += 1;
        var_ctr -= 1;
        if (!var_ctr) {
            var_r3_2 = NULL;
        } else {
            goto loop_21;
        }
    }
    var_r23 = var_r3_2;
    var_r17 = (int *) (var_r19 + M2C_FIELD(var_r19, s32 *, 8));
    fn_801269FC(NULL, &arg_sp10);
    var_r25 = 0;
loop_122:
    if (var_r25 >= (s32) M2C_FIELD(var_r19, s32 *, 4)) {
        return 0;
    }
    temp_r4 = M2C_FIELD(var_r23, u8 *, 4);
    temp_r3_2 = var_r19 + *var_r17;
    var_r31 = temp_r3_2 + 0x20;
    if (!(temp_r4 & 4)) {
        if (!(temp_r4 & 0x20)) {
            if ((s32) (M2C_FIELD(var_r23, s16 *, 0) + (s8) M2C_FIELD(var_r23, u8 *, 0xA)) != 1) {
                goto block_29;
            }
            goto block_121;
        }
block_29:
        var_r24 = 0;
loop_120:
        if (var_r24 >= (s16) M2C_FIELD(temp_r3_2, s16 *, 2)) {
            goto block_121;
        }
        if ((s16) M2C_FIELD(var_r31, s16 *, 0) != arg2) {
            if (M2C_FIELD(var_r23, u8 *, 4) & 0x80) {
                goto block_32;
            }
            goto block_119;
        }
block_32:
        temp_r4_2 = M2C_FIELD(var_r31, u8 *, 0xE);
        if ((s8) temp_r4_2 != 0) {
            if ((s32) M2C_FIELD(lbl_80386450, u8 *, 0xC4) >= (s32) ((s8) temp_r4_2 * 0x10)) {
                goto block_34;
            }
            goto block_119;
        }
block_34:
        temp_r4_3 = M2C_FIELD(var_r31, u8 *, 0xF);
        if ((s8) temp_r4_3 != 0) {
            if ((s32) M2C_FIELD(lbl_80386450, u8 *, 0xC4) < (s32) ((s8) temp_r4_3 * 0x10)) {
                goto block_36;
            }
            goto block_119;
        }
block_36:
        temp_r4_4 = M2C_FIELD(var_r31, u8 *, 0x10);
        if ((s8) temp_r4_4 != 0) {
            if ((s8) temp_r4_4 > 0) {
                if ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) <= (s8) temp_r4_4) {
                    goto block_41;
                }
                goto block_119;
            }
            if ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) >= (s8) -(s8) temp_r4_4) {
                goto block_41;
            }
            goto block_119;
        }
block_41:
        temp_r4_5 = M2C_FIELD(var_r31, u8 *, 0x17);
        if ((s8) temp_r4_5 != 0) {
            if ((s8) temp_r4_5 < 0x10) {
                if ((s32) lbl_80385C90 > (s32) ((s8) temp_r4_5 - 1)) {
                    var_r0 = -1;
                } else {
                    goto block_47;
                }
            } else if ((s32) lbl_80385C90 < (s32) ((s8) temp_r4_5 - 0x11)) {
                var_r0 = -1;
            } else {
                goto block_47;
            }
        } else {
block_47:
            var_r0 = 0;
        }
        if (var_r0 < 0) {
            M2C_FIELD(var_r23, u8 *, 4) = (u8) (M2C_FIELD(var_r23, u8 *, 4) | 4);
            goto block_119;
        }
        if ((s32) M2C_FIELD(lbl_80386450, s32 *, 0x11C) == 1) {
            if ((s16) M2C_FIELD(var_r31, s16 *, 6) > 1) {
                goto block_52;
            }
            goto block_53;
        }
block_52:
        if ((s8) M2C_FIELD(var_r31, u8 *, 0x13) != 0) {
block_53:
            temp_r4_6 = M2C_FIELD(var_r23, u8 *, 0xB);
            if ((s8) temp_r4_6 > 0) {
                var_r21 = (s8) temp_r4_6 - M2C_FIELD(var_r23, s16 *, 2);
            } else {
                var_r21 = (s8) M2C_FIELD(var_r31, u8 *, 0x12);
                M2C_FIELD(var_r23, u8 *, 0xB) = (u8) var_r21;
            }
            if ((s8) M2C_FIELD(var_r23, u8 *, 0xB) != 0) {
                if (var_r21 != 0) {
                    goto block_60;
                }
                goto block_119;
            }
            goto block_119;
        }
        var_r21 = (s8) M2C_FIELD(var_r31, u8 *, 0x12);
block_60:
        if (var_r21 != 0) {
            if ((s32) (M2C_FIELD(var_r23, s16 *, 0) + (s8) M2C_FIELD(var_r23, u8 *, 0xA)) < var_r21) {
                M2C_FIELD(var_r23, u8 *, 4) = (u8) (M2C_FIELD(var_r23, u8 *, 4) | 0x20);
                goto block_63;
            }
            goto block_119;
        }
block_63:
        if (fn_11_33588(temp_r3_2, var_r31, &arg_sp10) > 0) {
            temp_r3_3 = M2C_FIELD(var_r31, u8 *, 0x15);
            if ((s8) temp_r3_3 == 0) {
                var_r18 = fn_11_32938(var_r31, var_r25, temp_r3_2, var_r23, (s32) var_r21, arg1, arg0, 1);
                if (var_r18 != 0) {
                    if (!(M2C_FIELD(var_r23, u8 *, 4) & 2)) {
                        fn_11_3AD28(temp_r3_2);
                    }
                } else {
                    goto block_116;
                }
            } else {
                if ((s8) temp_r3_3 > 0) {
                    var_r20 = (s8) temp_r3_3;
                } else {
                    var_r20 = -(s8) temp_r3_3 * 0x3C;
                }
                if ((u32 *) lbl_80386450 == NULL) {
                    var_r18 = 0;
                } else {
                    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_r3_4 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x5C);
                    var_r18 = temp_r3_4;
                    if (var_r18 != 0) {
                        fn_80020288((s32) temp_r3_4, 0);
                        M2C_FIELD(var_r18, M2C_UNK **, 0x20) = (int *) (&fn_11_33AC4);
                        M2C_FIELD(var_r18, f32 *, 0x38) = (f32) var_r20;
                        M2C_FIELD(var_r18, void **, 0x3C) = var_r31;
                        M2C_FIELD(var_r18, s32 *, 0x40) = var_r25;
                        M2C_FIELD(var_r18, void **, 0x44) = temp_r3_2;
                        M2C_FIELD(var_r18, void **, 0x48) = var_r23;
                        M2C_FIELD(var_r18, s32 *, 0x4C) = (s32) var_r21;
                        M2C_FIELD(var_r18, s32 *, 0x50) = (s32) arg1;
                        M2C_FIELD(var_r18, s32 *, 0x54) = arg0;
                        M2C_FIELD(var_r18, s32 *, 0x58) = 1;
                        M2C_FIELD(temp_r3_2, u8 *, 0xE) = arg1;
                    }
                }
                if (var_r18 != 0) {
                    fn_11_35784(var_r25, arg1, 5, 1, 0);
                    if (var_r21 != 0) {
                        M2C_FIELD(var_r23, u8 *, 4) = (u8) (M2C_FIELD(var_r23, u8 *, 4) | 0x20);
                    }
                    if ((s16) M2C_FIELD(var_r31, s16 *, 6) <= 1) {
                        temp_r0 = M2C_FIELD(var_r31, s16 *, 4);
                        if (temp_r0 <= 0x1F) {
                            if (temp_r0 == 7) {
                                var_r0_2 = 0;
                            } else if (temp_r0 != 0) {
                                var_r0_2 = 1;
                            } else {
                                var_r0_2 = 0;
                            }
                        } else {
                            if (temp_r0 < 0x73) {
                                if (temp_r0 != 0x58) {
                                    if (temp_r0 < 0x58) {
                                        if (temp_r0 < 0x4B) {
                                            if (temp_r0 < 0x47) {
                                                goto block_108;
                                            }
                                            goto block_107;
                                        }
                                        if (temp_r0 < 0x55) {
                                            goto block_108;
                                        }
                                        goto block_107;
                                    }
                                    if (temp_r0 < 0x6E) {
                                        if (temp_r0 < 0x6C) {
                                            if (temp_r0 < 0x5D) {
                                                goto block_107;
                                            }
                                            goto block_108;
                                        }
                                        goto block_107;
                                    }
                                    if (temp_r0 < 0x70) {
                                        goto block_108;
                                    }
                                    goto block_107;
                                }
                                goto block_108;
                            }
                            if (temp_r0 != 0x101) {
                                if (temp_r0 < 0x101) {
                                    if (temp_r0 != 0xE1) {
                                        if (temp_r0 < 0xE1) {
                                            if (temp_r0 != 0x7C) {
                                                goto block_108;
                                            }
                                            goto block_107;
                                        }
                                        goto block_108;
                                    }
                                    goto block_107;
                                }
                                if (temp_r0 != 0x104) {
block_108:
                                    var_r0_2 = 0;
                                } else {
                                    goto block_107;
                                }
                            } else {
block_107:
                                var_r0_2 = 1;
                            }
                        }
                        if (var_r0_2 != 0) {
                            M2C_FIELD(var_r23, u8 *, 4) = (u8) (M2C_FIELD(var_r23, u8 *, 4) | 0x10);
                        }
                        if ((s16) M2C_FIELD(var_r31, s16 *, 4) == 0) {
                            M2C_FIELD(var_r23, u8 *, 4) = (u8) (M2C_FIELD(var_r23, u8 *, 4) | 2);
                        }
                        if ((s16) M2C_FIELD(var_r31, s16 *, 4) == 0x10) {
                            M2C_FIELD(var_r23, u8 *, 4) = (u8) (M2C_FIELD(var_r23, u8 *, 4) | 2);
                        }
                    } else {
                        M2C_FIELD(var_r23, u8 *, 4) = (u8) (M2C_FIELD(var_r23, u8 *, 4) | 2);
                    }
                }
            }
        } else {
block_116:
            var_r18 = 0;
        }
        if (var_r18 != 0) {
            return 1;
        }
block_119:
        var_r24 += 1;
        var_r31 += 0x20;
        goto loop_120;
    }
block_121:
    var_r17 += 4;
    var_r25 += 1;
    var_r23 += 0xC;
    goto loop_122;
}
