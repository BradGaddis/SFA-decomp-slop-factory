#include "types.h"

M2C_UNK fn_8_39790(M2C_UNK *, u8 *, u8 **);     /* extern */
f32 fn_8_4131C(M2C_UNK *, u8 *, s32 *, u8 ***); /* extern */
u8 *fn_8_4AB4(M2C_UNK);                           /* extern */
f32 fn_8_7634(u8 ***, u8 *);                    /* extern */
M2C_UNK fn_8_8C24(M2C_UNK *, u8 *, u8 **, s32 *); /* extern */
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
__declspec(section ".data") extern M2C_UNK lbl_8_data_1480;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1BD8;
__declspec(section ".data") extern M2C_UNK lbl_8_data_FF0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

s32 fn_8_10770(u8 *arg0, u8 arg1) {
    M2C_UNK *sp30;
    u8 **sp2C;
    u8 *sp1C;
    u8 **sp24;
    M2C_UNK sp20;
    M2C_UNK *sp28;
    s32 sp18;
    u8 *sp14;
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_13;
    M2C_UNK **temp_r4_16;
    M2C_UNK **temp_r4_4;
    M2C_UNK **temp_r4_6;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_6;
    M2C_UNK *temp_r3_10;
    M2C_UNK *temp_r3_12;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_14;
    M2C_UNK *temp_r4_17;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_ret;
    f32 var_f1;
    f32 var_f1_2;
    s32 *temp_r4_11;
    s32 *temp_r4_12;
    s32 *temp_r4_15;
    s32 *temp_r4_8;
    s32 *temp_r5;
    s32 *temp_r5_2;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r29;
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
    u8 **temp_r3_11;
    u8 **temp_r3_6;
    u8 **temp_r3_8;
    u8 *temp_r26;
    u8 *temp_r26_2;
    u8 *temp_r27;
    u8 *temp_r27_2;
    u8 *temp_r28;
    u8 *temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_3;
    u8 *temp_r3_9;

    temp_r29 = (int)(arg0 + 0x138);
    if ((u32)((u8 *) M2C_FIELD(arg0, u8 **, 0x140)) == (u32) M2C_FIELD(arg0, u32 *, 0x13C)) {
        return -1;
    }
    temp_f1 = fn_8_7634(&sp2C, 0);
    if (arg1 != 0) {
        temp_r3 = M2C_FIELD(arg0, u8 **, 0x138);
        temp_r28 = temp_r3 + 8;
        if ((u8 *)(&sp2C) != (u8 *)(temp_r28)) {
            if (sp30 != 0) {
                temp_r0 = (int *)(*sp30 - 1);
                *sp30 = (int)(temp_r0);
                if (temp_r0 == 0) {
                    if (sp30 != 0) {
                        temp_r3_2 = sp30 - 0x10;
                        if ((s32) temp_r3_2 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1);
                        } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1);
                        } else if (((u32)(sp30) < (u32) lbl_8_bss_10) || ((u32)(sp30) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1);
                        } else {
                            temp_r4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                            if (temp_r4 != 0) {
                                *temp_r4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                            }
                            temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                            if (temp_r4_2 != 0) {
                                M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_2) {
                                lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_2, M2C_UNK **, 0));
                            }
  var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                             temp_r7 = M2C_FIELD(temp_r3_2, u32 *, 8);
                            if (temp_r7 >= (u32) lbl_8_bss_34) {
                                var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_2 + var_r6)) {
                                lbl_8_bss_18 = (unsigned int)(temp_r3_2);
                                lbl_8_bss_1C += var_r6;
                            } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
                                }
                                M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = 0;
                                M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                                lbl_8_bss_28 = (unsigned char *)(temp_r3_2);
                            } else {
                                M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7 * 4)));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = (unsigned char)(temp_r3_2);
                            }
                        }
                    }
                    if (sp2C != 0) {
                        M2C_FIELD(*sp2C, M2C_UNK (*)(M2C_UNK), 8)(1);
                    }
                }
                sp30 = 0;
                sp2C = 0;
            }
            sp2C = M2C_FIELD(temp_r3, u8 ***, 8);
            temp_r4_3 = M2C_FIELD(temp_r28, M2C_UNK **, 4);
            sp30 = temp_r4_3;
            if (temp_r4_3 != 0) {
                *temp_r4_3 += 1;
            }
        }
        sp14 = M2C_FIELD(arg0, u8 **, 0x138);
        fn_8_39790(&sp10, arg0 + 0x134, &sp14);
    } else {
        temp_r3_3 = fn_8_4AB4(8);
        if (temp_r3_3 != 0) {
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1334;
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_128C;
            M2C_FIELD(temp_r3_3, s32 *, 4) = 0;
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1BD8;
        }
        var_f1 = fn_8_7634(&sp24, temp_r3_3);
        if (&sp2C != &sp24) {
            if (sp30 != 0) {
                temp_r0_2 = (int *)(*sp30 - 1);
                *sp30 = (int)(temp_r0_2);
                if (temp_r0_2 == 0) {
                    if (sp30 != 0) {
                        temp_r3_4 = sp30 - 0x10;
                        if ((s32) temp_r3_4 & 0xF) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
                        } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
                        } else if (((u32)(sp30) < (u32) lbl_8_bss_10) || ((u32)(sp30) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
                        } else {
                            temp_r4_4 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                            if (temp_r4_4 != 0) {
                                *temp_r4_4 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                            }
                            temp_r4_5 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                            if (temp_r4_5 != 0) {
                                M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                                lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_4, M2C_UNK **, 0));
                            }
                            temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
                            var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                                var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_4 + var_r6_2)) {
                                lbl_8_bss_18 = (unsigned int)(temp_r3_4);
                                lbl_8_bss_1C += var_r6_2;
                            } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                                }
                                M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = 0;
                                M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                                lbl_8_bss_28 = (unsigned char *)(temp_r3_4);
                            } else {
                                M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_2 * 4)));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char)(temp_r3_4);
                            }
                        }
                    }
                    if (sp2C != 0) {
                        var_f1 = M2C_FIELD(*sp2C, f32 (*)(M2C_UNK), 8)(1);
                    }
                }
                sp30 = 0;
                sp2C = 0;
            }
            sp30 = sp28;
            sp2C = sp24;
            if (sp28 != 0) {
                *sp28 += 1;
            }
        }
        if (sp28 != 0) {
            temp_r0_3 = (int *)(*sp28 - 1);
            *sp28 = (int)(temp_r0_3);
            if (temp_r0_3 == 0) {
                if (sp28 != 0) {
                    temp_r3_5 = sp28 - 0x10;
                    if ((s32) temp_r3_5 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
                    } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
                    } else if (((u32)(sp28) < (u32) lbl_8_bss_10) || ((u32)(sp28) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
                    } else {
                        temp_r4_6 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                        if (temp_r4_6 != 0) {
                            *temp_r4_6 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                        }
                        temp_r4_7 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                        if (temp_r4_7 != 0) {
                            M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_5) {
                            lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_5, M2C_UNK **, 0));
                        }
                        temp_r7_3 = M2C_FIELD(temp_r3_5, u32 *, 8);
                        var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                            var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_5 + var_r6_3)) {
                            lbl_8_bss_18 = (unsigned int)(temp_r3_5);
                            lbl_8_bss_1C += var_r6_3;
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
                    }
                }
                if (sp24 != 0) {
                    M2C_FIELD(*sp24, M2C_UNK (*)(M2C_UNK), 8)(1);
                }
            }
            sp28 = 0;
            sp24 = 0;
        }
    }
    temp_r30 = M2C_FIELD(arg0, u8 **, 0x140);
    M2C_FIELD(arg0, u8 **, 0x140) = (u8 *) M2C_FIELD(fn_801EF850(M2C_FIELD(temp_r30, u32 *, 8), 0U, (u32) &lbl_8_data_1480, (u32) &lbl_8_data_FF0, 0U), u8 **, 8);
    temp_r26 = M2C_FIELD(temp_r30, u8 **, 4);
    temp_r3_6 = M2C_FIELD(temp_r26, u8 ***, 8);
    temp_ret = M2C_FIELD(*temp_r3_6, f32 (*)(u8 **), 0x60)(temp_r3_6);
    var_f1_2 = temp_ret;
    temp_r26_2 = M2C_FIELD(temp_r26, u8 **, 4);
    temp_r27 = temp_r26_2 + 8;
    if ((u8 *) (arg0 + 0xFC) != temp_r27) {
        temp_r4_8 = M2C_FIELD(arg0, s32 **, 0x100);
        if (temp_r4_8 != 0) {
            temp_r0_4 = *temp_r4_8 - 1;
            *temp_r4_8 = temp_r0_4;
            if (temp_r0_4 == 0) {
                temp_r5 = M2C_FIELD(arg0, s32 **, 0x100);
                if (temp_r5 != 0) {
                    temp_r3_7 = temp_r5 - 0x10;
                    if ((s32) temp_r3_7 & 0xF) {
                        var_f1_2 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2));
                    } else if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                        var_f1_2 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2));
                    } else if (((u32)(temp_r5) < (u32) lbl_8_bss_10) || ((u32)(temp_r5) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        var_f1_2 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2));
                    } else {
                        temp_r4_9 = M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                        if (temp_r4_9 != 0) {
                            *temp_r4_9 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                        }
                        temp_r4_10 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                        if (temp_r4_10 != 0) {
                            M2C_FIELD(temp_r4_10, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_7) {
                            lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_7, M2C_UNK **, 0));
                        }
                        temp_r7_4 = M2C_FIELD(temp_r3_7, u32 *, 8);
                        var_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                            var_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_7 + var_r6_4)) {
                            lbl_8_bss_18 = (unsigned int)(temp_r3_7);
                            lbl_8_bss_1C += var_r6_4;
                        } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_7;
                            }
                            M2C_FIELD(temp_r3_7, M2C_UNK ***, 4) = 0;
                            M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                            lbl_8_bss_28 = (unsigned char *)(temp_r3_7);
                        } else {
                            M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_4 * 4)));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = (unsigned char)(temp_r3_7);
                        }
                    }
                }
                temp_r3_8 = M2C_FIELD(arg0, u8 ***, 0xFC);
                if (temp_r3_8 != 0) {
                    var_f1_2 = M2C_FIELD(*temp_r3_8, f32 (*)(M2C_UNK), 8)(1);
                }
            }
            M2C_FIELD(arg0, s32 **, 0x100) = 0;
            M2C_FIELD(arg0, u8 ***, 0xFC) = 0;
        }
        M2C_FIELD(arg0, u8 ***, 0xFC) = (u8 **) M2C_FIELD(temp_r26_2, u8 ***, 8);
        M2C_FIELD(arg0, s32 **, 0x100) = (s32 *) M2C_FIELD(temp_r27, s32 **, 4);
        temp_r4_11 = M2C_FIELD(arg0, s32 **, 0x100);
        if (temp_r4_11 != 0) {
            *temp_r4_11 += 1;
        }
    }
    temp_r3_9 = M2C_FIELD(temp_r26_2, u8 **, 4);
    temp_r27_2 = temp_r3_9 + 8;
    if ((u8 *) (arg0 + 0x10C) != temp_r27_2) {
        temp_r4_12 = M2C_FIELD(arg0, s32 **, 0x110);
        if (temp_r4_12 != 0) {
            temp_r0_5 = *temp_r4_12 - 1;
            *temp_r4_12 = temp_r0_5;
            if (temp_r0_5 == 0) {
                temp_r5_2 = M2C_FIELD(arg0, s32 **, 0x110);
                if (temp_r5_2 != 0) {
                    temp_r3_10 = temp_r5_2 - 0x10;
                    if ((s32) temp_r3_10 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2);
                    } else if ((s32) M2C_FIELD(temp_r3_10, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2);
                    } else if (((u32)(temp_r5_2) < (u32) lbl_8_bss_10) || ((u32)(temp_r5_2) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2);
                    } else {
                        temp_r4_13 = M2C_FIELD(temp_r3_10, M2C_UNK ***, 4);
                        if (temp_r4_13 != 0) {
                            *temp_r4_13 = M2C_FIELD(temp_r3_10, M2C_UNK **, 0);
                        }
                        temp_r4_14 = M2C_FIELD(temp_r3_10, M2C_UNK **, 0);
                        if (temp_r4_14 != 0) {
                            M2C_FIELD(temp_r4_14, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_10, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_10) {
                            lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_10, M2C_UNK **, 0));
                        }
                        temp_r7_5 = M2C_FIELD(temp_r3_10, u32 *, 8);
                        var_r6_5 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            var_r6_5 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_10 + var_r6_5)) {
                            lbl_8_bss_18 = (unsigned int)(temp_r3_10);
                            lbl_8_bss_1C += var_r6_5;
                        } else if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_10;
                            }
                            M2C_FIELD(temp_r3_10, M2C_UNK ***, 4) = 0;
                            M2C_FIELD(temp_r3_10, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                            lbl_8_bss_28 = (unsigned char *)(temp_r3_10);
                        } else {
                            M2C_FIELD(temp_r3_10, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_5 * 4)));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_10, u32 *, 8) * 4)) = (unsigned char)(temp_r3_10);
                        }
                    }
                }
                temp_r3_11 = M2C_FIELD(arg0, u8 ***, 0x10C);
                if (temp_r3_11 != 0) {
                    M2C_FIELD(*temp_r3_11, M2C_UNK (*)(M2C_UNK), 8)(1);
                }
            }
            M2C_FIELD(arg0, s32 **, 0x110) = 0;
            M2C_FIELD(arg0, u8 ***, 0x10C) = 0;
        }
        M2C_FIELD(arg0, u8 ***, 0x10C) = (u8 **) M2C_FIELD(temp_r3_9, u8 ***, 8);
        M2C_FIELD(arg0, s32 **, 0x110) = (s32 *) M2C_FIELD(temp_r27_2, s32 **, 4);
        temp_r4_15 = M2C_FIELD(arg0, s32 **, 0x110);
        if (temp_r4_15 != 0) {
            *temp_r4_15 += 1;
        }
    }
    sp18 = temp_r29;
    sp1C = temp_r30;
    fn_8_8C24(&sp20, arg0 + 0x134, &sp1C, &sp18);
    spC = temp_r29;
    temp_f1_2 = fn_8_4131C(&sp8, arg0 + 0x134, &spC, &sp2C);
    if (sp30 != 0) {
        temp_r0_6 = (int *)(*sp30 - 1);
        *sp30 = (int)(temp_r0_6);
        if (temp_r0_6 == 0) {
            if (sp30 != 0) {
                temp_r3_12 = sp30 - 0x10;
                if ((s32) temp_r3_12 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2);
                } else if ((s32) M2C_FIELD(temp_r3_12, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2);
                } else if (((u32)(sp30) < (u32) lbl_8_bss_10) || ((u32)(sp30) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2);
                } else {
                    temp_r4_16 = M2C_FIELD(temp_r3_12, M2C_UNK ***, 4);
                    if (temp_r4_16 != 0) {
                        *temp_r4_16 = M2C_FIELD(temp_r3_12, M2C_UNK **, 0);
                    }
                    temp_r4_17 = M2C_FIELD(temp_r3_12, M2C_UNK **, 0);
                    if (temp_r4_17 != 0) {
                        M2C_FIELD(temp_r4_17, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_12, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_12) {
                        lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_12, M2C_UNK **, 0));
                    }
                    temp_r7_6 = M2C_FIELD(temp_r3_12, u32 *, 8);
                    var_r6_6 = (1 << (temp_r7_6 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                        var_r6_6 = ((temp_r7_6 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_12 + var_r6_6)) {
                        lbl_8_bss_18 = (unsigned int)(temp_r3_12);
                        lbl_8_bss_1C += var_r6_6;
                    } else if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_12;
                        }
                        M2C_FIELD(temp_r3_12, M2C_UNK ***, 4) = 0;
                        M2C_FIELD(temp_r3_12, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                        lbl_8_bss_28 = (unsigned char *)(temp_r3_12);
                    } else {
                        M2C_FIELD(temp_r3_12, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_6 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_12, u32 *, 8) * 4)) = (unsigned char)(temp_r3_12);
                    }
                }
            }
            if (sp2C != 0) {
                M2C_FIELD(*sp2C, M2C_UNK (*)(M2C_UNK), 8)(1);
            }
        }
        sp30 = 0;
        sp2C = 0;
    }
    return (*((s32 *) &(temp_ret)));
}
