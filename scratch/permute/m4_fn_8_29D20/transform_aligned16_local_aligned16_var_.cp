#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK);

M2C_UNK fn_8_2A9F4(u8 *);                         /* extern */
f32 fn_8_7634(u8 ***, M2C_UNK);                   /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" u32 lbl_8_bss_18;
extern "C" u8 *lbl_8_bss_1C;
extern "C" u8 *lbl_8_bss_24;
extern "C" u8 *lbl_8_bss_28;
extern "C" u32 lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_29D20(u8 *arg0) {
    M2C_UNK *sp1C;
    u8 **sp18;
    M2C_UNK *sp14;
    u8 **sp10;
    M2C_UNK *spC;
    u8 **sp8;
    M2C_UNK **temp_r4_11;
    M2C_UNK **temp_r4_14;
    M2C_UNK **temp_r4_17;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_8;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r0_5;
    M2C_UNK *temp_r0_6;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r3_9;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_12;
    M2C_UNK *temp_r4_13;
    M2C_UNK *temp_r4_15;
    M2C_UNK *temp_r4_16;
    M2C_UNK *temp_r4_18;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_9;
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_2;
    M2C_UNK *temp_r5_3;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s32 __attribute__((aligned(16))) var_r30;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r6_6;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    u32 temp_r7_6;
    u8 **temp_r3_2;
    u8 **temp_r3_5;
    u8 **temp_r3_8;
    u8 *var_r31;

    var_f1 = fn_8_7634((u8 ***)(&sp18),0);
    if ((u32) (arg0 + 0xFC) != (u32)((int *)(&sp18))) {
        temp_r4 = M2C_FIELD(arg0, M2C_UNK **, 0x100);
        if (temp_r4 != 0) {
            temp_r0 = (int *)(*temp_r4 - 1);
            *temp_r4 = (int)(temp_r0);
            if (temp_r0 == 0) {
                temp_r5 = M2C_FIELD(arg0, M2C_UNK **, 0x100);
                if (temp_r5 != 0) {
                    temp_r3 = temp_r5 - 0x10;
                    if ((s32) temp_r3 & 0xF) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
                    } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
                    } else if (((u32)(temp_r5) < (u32) lbl_8_bss_10) || ((u32)(temp_r5) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
                    } else {
                        temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK ***, 4);
                        if (temp_r4_2 != 0) {
                            *temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
                        }
                        temp_r4_3 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
                        if (temp_r4_3 != 0) {
                            M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3, M2C_UNK ***, 4);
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
                            lbl_8_bss_18 = (unsigned int)(temp_r3);
                            lbl_8_bss_1C += var_r6;
                        } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
                            }
                            M2C_FIELD(temp_r3, M2C_UNK ***, 4) = 0;
                            M2C_FIELD(temp_r3, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                            lbl_8_bss_28 = (unsigned char *)(temp_r3);
                        } else {
                            M2C_FIELD(temp_r3, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7 * 4)));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = (unsigned char)(temp_r3);
                        }
                    }
                }
                temp_r3_2 = M2C_FIELD(arg0, u8 ***, 0xFC);
                if (temp_r3_2 != 0) {
                    var_f1 = M2C_FIELD(*temp_r3_2, f32 (*)(M2C_UNK), 8)(1);
                }
            }
            M2C_FIELD(arg0, M2C_UNK **, 0x100) = 0;
            M2C_FIELD(arg0, u8 ***, 0xFC) = 0;
        }
        M2C_FIELD(arg0, u8 ***, 0xFC) = sp18;
        M2C_FIELD(arg0, M2C_UNK **, 0x100) = sp1C;
        temp_r4_4 = M2C_FIELD(arg0, M2C_UNK **, 0x100);
        if (temp_r4_4 != 0) {
            *temp_r4_4 += 1;
        }
    }
    if (sp1C != 0) {
        temp_r0_2 = (int *)(*sp1C - 1);
        *sp1C = (int)(temp_r0_2);
        if (temp_r0_2 == 0) {
            if (sp1C != 0) {
                temp_r3_3 = sp1C - 0x10;
                if ((s32) temp_r3_3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
                } else if (((u32)(sp1C) < (u32) lbl_8_bss_10) || ((u32)(sp1C) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
                } else {
                    temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                    if (temp_r4_5 != 0) {
                        *temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    }
                    temp_r4_6 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    if (temp_r4_6 != 0) {
                        M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_3, M2C_UNK **, 0));
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
                    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_3 + var_r6_2)) {
                        lbl_8_bss_18 = (unsigned int)(temp_r3_3);
                        lbl_8_bss_1C += var_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
                        }
                        M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = 0;
                        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                        lbl_8_bss_28 = (unsigned char *)(temp_r3_3);
                    } else {
                        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_2 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = (unsigned char)(temp_r3_3);
                    }
                }
            }
            if (sp18 != 0) {
                M2C_FIELD(*sp18, M2C_UNK (*)(M2C_UNK), 8)(1);
            }
        }
        sp1C = 0;
        sp18 = 0;
    }
    fn_8_2A9F4(arg0 + 0x134);
    var_r31 = arg0;
    var_r30 = 0;
    do {
        var_f1_2 = fn_8_7634((u8 ***)(&sp10),0);
        if ((u8 *) (var_r31 + 0x114) != (u8 *)(&sp10)) {
            temp_r4_7 = M2C_FIELD(var_r31, M2C_UNK **, 0x118);
            if (temp_r4_7 != 0) {
                temp_r0_3 = (int *)(*temp_r4_7 - 1);
                *temp_r4_7 = (int)(temp_r0_3);
                if (temp_r0_3 == 0) {
                    temp_r5_2 = M2C_FIELD(var_r31, M2C_UNK **, 0x118);
                    if (temp_r5_2 != 0) {
                        temp_r3_4 = temp_r5_2 - 0x10;
                        if ((s32) temp_r3_4 & 0xF) {
                            var_f1_2 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2));
                        } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                            var_f1_2 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2));
                        } else if (((u32)(temp_r5_2) < (u32) lbl_8_bss_10) || ((u32)(temp_r5_2) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            var_f1_2 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2));
                        } else {
                            temp_r4_8 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                            if (temp_r4_8 != 0) {
                                *temp_r4_8 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                            }
                            temp_r4_9 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                            if (temp_r4_9 != 0) {
                                M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                                lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_4, M2C_UNK **, 0));
                            }
                            temp_r7_3 = M2C_FIELD(temp_r3_4, u32 *, 8);
                            var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_4 + var_r6_3)) {
                                lbl_8_bss_18 = (unsigned int)(temp_r3_4);
                                lbl_8_bss_1C += var_r6_3;
                            } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                                }
                                M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = 0;
                                M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                                lbl_8_bss_28 = (unsigned char *)(temp_r3_4);
                            } else {
                                M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_3 * 4)));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char)(temp_r3_4);
                            }
                        }
                    }
                    temp_r3_5 = M2C_FIELD(var_r31, u8 ***, 0x114);
                    if (temp_r3_5 != 0) {
                        var_f1_2 = M2C_FIELD(*temp_r3_5, f32 (*)(M2C_UNK), 8)(1);
                    }
                }
                M2C_FIELD(var_r31, M2C_UNK **, 0x118) = 0;
                M2C_FIELD(var_r31, u8 ***, 0x114) = 0;
            }
            M2C_FIELD(var_r31, u8 ***, 0x114) = sp10;
            M2C_FIELD(var_r31, M2C_UNK **, 0x118) = sp14;
            temp_r4_10 = M2C_FIELD(var_r31, M2C_UNK **, 0x118);
            if (temp_r4_10 != 0) {
                *temp_r4_10 += 1;
            }
        }
        if (sp14 != 0) {
            temp_r0_4 = (int *)(*sp14 - 1);
            *sp14 = (int)(temp_r0_4);
            if (temp_r0_4 == 0) {
                if (sp14 != 0) {
                    temp_r3_6 = sp14 - 0x10;
                    if ((s32) temp_r3_6 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2);
                    } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2);
                    } else if (((u32)(sp14) < (u32) lbl_8_bss_10) || ((u32)(sp14) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2);
                    } else {
                        temp_r4_11 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                        if (temp_r4_11 != 0) {
                            *temp_r4_11 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                        }
                        temp_r4_12 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                        if (temp_r4_12 != 0) {
                            M2C_FIELD(temp_r4_12, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_6) {
                            lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_6, M2C_UNK **, 0));
                        }
                        temp_r7_4 = M2C_FIELD(temp_r3_6, u32 *, 8);
                        var_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                            var_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_6 + var_r6_4)) {
                            lbl_8_bss_18 = (unsigned int)(temp_r3_6);
                            lbl_8_bss_1C += var_r6_4;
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
                    }
                }
                if (sp10 != 0) {
                    M2C_FIELD(*sp10, M2C_UNK (*)(M2C_UNK), 8)(1);
                }
            }
            sp14 = 0;
            sp10 = 0;
        }
        var_r30 += 1;
        var_r31 += 8;
    } while (var_r30 < 4);
    fn_8_2A9F4(arg0 + 0x144);
    var_f1_3 = fn_8_7634((u8 ***)(&sp8),0);
    if ((u8 *) (arg0 + 0x10C) != (u8 *)(&sp8)) {
        temp_r4_13 = M2C_FIELD(arg0, M2C_UNK **, 0x110);
        if (temp_r4_13 != 0) {
            temp_r0_5 = (int *)(*temp_r4_13 - 1);
            *temp_r4_13 = (int)(temp_r0_5);
            if (temp_r0_5 == 0) {
                temp_r5_3 = M2C_FIELD(arg0, M2C_UNK **, 0x110);
                if (temp_r5_3 != 0) {
                    temp_r3_7 = temp_r5_3 - 0x10;
                    if ((s32) temp_r3_7 & 0xF) {
                        var_f1_3 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_3));
                    } else if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                        var_f1_3 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_3));
                    } else if (((u32)(temp_r5_3) < (u32) lbl_8_bss_10) || ((u32)(temp_r5_3) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        var_f1_3 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_3));
                    } else {
                        temp_r4_14 = M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                        if (temp_r4_14 != 0) {
                            *temp_r4_14 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                        }
                        temp_r4_15 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                        if (temp_r4_15 != 0) {
                            M2C_FIELD(temp_r4_15, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_7) {
                            lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_7, M2C_UNK **, 0));
                        }
                        temp_r7_5 = M2C_FIELD(temp_r3_7, u32 *, 8);
                        var_r6_5 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            var_r6_5 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_7 + var_r6_5)) {
                            lbl_8_bss_18 = (unsigned int)(temp_r3_7);
                            lbl_8_bss_1C += var_r6_5;
                        } else if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_7;
                            }
                            M2C_FIELD(temp_r3_7, M2C_UNK ***, 4) = 0;
                            M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                            lbl_8_bss_28 = (unsigned char *)(temp_r3_7);
                        } else {
                            M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_5 * 4)));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = (unsigned char)(temp_r3_7);
                        }
                    }
                }
                temp_r3_8 = M2C_FIELD(arg0, u8 ***, 0x10C);
                if (temp_r3_8 != 0) {
                    var_f1_3 = M2C_FIELD(*temp_r3_8, f32 (*)(M2C_UNK), 8)(1);
                }
            }
            M2C_FIELD(arg0, M2C_UNK **, 0x110) = 0;
            M2C_FIELD(arg0, u8 ***, 0x10C) = 0;
        }
        M2C_FIELD(arg0, u8 ***, 0x10C) = sp8;
        M2C_FIELD(arg0, M2C_UNK **, 0x110) = spC;
        temp_r4_16 = M2C_FIELD(arg0, M2C_UNK **, 0x110);
        if (temp_r4_16 != 0) {
            *temp_r4_16 += 1;
        }
    }
    if (spC != 0) {
        temp_r0_6 = (int *)(*spC - 1);
        *spC = (int)(temp_r0_6);
        if (temp_r0_6 == 0) {
            if (spC != 0) {
                temp_r3_9 = spC - 0x10;
                if ((s32) temp_r3_9 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_3);
                } else if ((s32) M2C_FIELD(temp_r3_9, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_3);
                } else if (((u32)(spC) < (u32) lbl_8_bss_10) || ((u32)(spC) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_3);
                } else {
                    temp_r4_17 = M2C_FIELD(temp_r3_9, M2C_UNK ***, 4);
                    if (temp_r4_17 != 0) {
                        *temp_r4_17 = M2C_FIELD(temp_r3_9, M2C_UNK **, 0);
                    }
                    temp_r4_18 = M2C_FIELD(temp_r3_9, M2C_UNK **, 0);
                    if (temp_r4_18 != 0) {
                        M2C_FIELD(temp_r4_18, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_9, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_9) {
                        lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_9, M2C_UNK **, 0));
                    }
                    temp_r7_6 = M2C_FIELD(temp_r3_9, u32 *, 8);
                    var_r6_6 = (1 << (temp_r7_6 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                        var_r6_6 = ((temp_r7_6 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_9 + var_r6_6)) {
                        lbl_8_bss_18 = (unsigned int)(temp_r3_9);
                        lbl_8_bss_1C += var_r6_6;
                    } else if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_9;
                        }
                        M2C_FIELD(temp_r3_9, M2C_UNK ***, 4) = 0;
                        M2C_FIELD(temp_r3_9, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                        lbl_8_bss_28 = (unsigned char *)(temp_r3_9);
                    } else {
                        M2C_FIELD(temp_r3_9, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_6 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_9, u32 *, 8) * 4)) = (unsigned char)(temp_r3_9);
                    }
                }
            }
            if (sp8 != 0) {
                M2C_FIELD(*sp8, M2C_UNK (*)(M2C_UNK), 8)(1);
            }
        }
        spC = 0;
        sp8 = 0;
    }
}
