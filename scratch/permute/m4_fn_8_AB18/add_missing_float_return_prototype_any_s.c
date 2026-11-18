#include "types.h"

f32 fn_8_A744(u8 *);                              /* extern */
M2C_UNK fn_8_B0C8(u8 *, M2C_UNK);                 /* extern */
M2C_UNK fn_8_B314(u8 *, M2C_UNK);                 /* extern */
M2C_UNK fn_8_B4D0(s32);                             /* extern */
M2C_UNK fn_8_B4D8(u8 *);                          /* extern */
M2C_UNK fn_8_B704(s32);                             /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u8 *lbl_8_bss_24;
extern u8 *lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_AB18(s32 arg0, u8 *arg1, f32 farg0) {
    f32 var_f1;
    s32 *temp_r4;
    s32 *temp_r5;
    s32 temp_r0;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    u8 **temp_r3_3;
    u8 **temp_r4_2;
    u8 **temp_r4_4;
    u8 *temp_r28;
    u8 *temp_r28_2;
    u8 *temp_r28_3;
    u8 *temp_r29;
    u8 *temp_r29_2;
    u8 *temp_r29_3;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_4;
    u8 *temp_r4_3;
    u8 *temp_r4_5;

    var_f1 = farg0;
    temp_r29 = M2C_FIELD(arg1, u8 **, 0);
    if (temp_r29 != 0) {
        temp_r28 = M2C_FIELD(temp_r29, u8 **, 0);
        if (temp_r28 != 0) {
            if ((u32) M2C_FIELD(temp_r28, u32 *, 0) != 0U) {
                ((M2C_UNK (*)())fn_8_AB18)();
            }
            if ((u32) M2C_FIELD(temp_r28, u32 *, 4) != 0U) {
                ((M2C_UNK (*)())fn_8_AB18)(arg0);
            }
            fn_8_B704(arg0);
            fn_8_B4D8(temp_r28 + 0xC);
            fn_8_B4D0(arg0);
            fn_8_B314(temp_r28, 1);
        }
        temp_r28_2 = M2C_FIELD(temp_r29, u8 **, 4);
        if (temp_r28_2 != 0) {
            if ((u32) M2C_FIELD(temp_r28_2, u32 *, 0) != 0U) {
                ((M2C_UNK (*)())fn_8_AB18)(arg0);
            }
            if ((u32) M2C_FIELD(temp_r28_2, u32 *, 4) != 0U) {
                ((M2C_UNK (*)())fn_8_AB18)(arg0);
            }
            fn_8_B704(arg0);
            fn_8_B4D8(temp_r28_2 + 0xC);
            fn_8_B4D0(arg0);
            fn_8_B314(temp_r28_2, 1);
        }
        fn_8_B704(arg0);
        fn_8_B0C8(temp_r29 + 0xC, -1);
        fn_8_B4D0(arg0);
        var_f1 = fn_8_A744(temp_r29);
    }
    temp_r28_3 = M2C_FIELD(arg1, u8 **, 4);
    if (temp_r28_3 != 0) {
        temp_r29_2 = M2C_FIELD(temp_r28_3, u8 **, 0);
        if (temp_r29_2 != 0) {
            if ((u32) M2C_FIELD(temp_r29_2, u32 *, 0) != 0U) {
                ((M2C_UNK (*)())fn_8_AB18)(arg0);
            }
            if ((u32) M2C_FIELD(temp_r29_2, u32 *, 4) != 0U) {
                ((M2C_UNK (*)())fn_8_AB18)(arg0);
            }
            fn_8_B704(arg0);
            fn_8_B4D8(temp_r29_2 + 0xC);
            fn_8_B4D0(arg0);
            fn_8_B314(temp_r29_2, 1);
        }
        temp_r29_3 = M2C_FIELD(temp_r28_3, u8 **, 4);
        if (temp_r29_3 != 0) {
            if ((u32) M2C_FIELD(temp_r29_3, u32 *, 0) != 0U) {
                ((M2C_UNK (*)())fn_8_AB18)(arg0);
            }
            if ((u32) M2C_FIELD(temp_r29_3, u32 *, 4) != 0U) {
                ((M2C_UNK (*)())fn_8_AB18)(arg0);
            }
            fn_8_B704(arg0);
            fn_8_B4D8(temp_r29_3 + 0xC);
            fn_8_B4D0(arg0);
            fn_8_B314(temp_r29_3, 1);
        }
        fn_8_B704(arg0);
        fn_8_B0C8(temp_r28_3 + 0xC, -1);
        fn_8_B4D0(arg0);
        /* add `extern f32 fn_8_A744(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_f1 = fn_8_A744(temp_r28_3);
    }
    if ((arg1 + 0xC) != 0) {
        temp_r3 = arg1 + 0x10;
        if ((temp_r3 != 0) && ((temp_r3 + 0x10) != 0)) {
            temp_r4 = M2C_FIELD(arg1, s32 **, 0x24);
            if (temp_r4 != 0) {
                temp_r0 = *temp_r4 - 1;
                *temp_r4 = temp_r0;
                if (temp_r0 == 0) {
                    temp_r5 = M2C_FIELD(arg1, s32 **, 0x24);
                    if (temp_r5 != 0) {
                        temp_r3_2 = (unsigned char *)(temp_r5 - 0x10);
                        if ((s32) temp_r3_2 & 0xF) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
                        } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
                        } else if (((u32)(temp_r5) < (u32) lbl_8_bss_10) || ((u32)(temp_r5) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
                        } else {
                            temp_r4_2 = M2C_FIELD(temp_r3_2, u8 ***, 4);
                            if (temp_r4_2 != 0) {
                                *temp_r4_2 = M2C_FIELD(temp_r3_2, u8 **, 0);
                            }
                            temp_r4_3 = M2C_FIELD(temp_r3_2, u8 **, 0);
                            if (temp_r4_3 != 0) {
                                M2C_FIELD(temp_r4_3, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_2, u8 ***, 4);
                            }
                            if ((u8 *) lbl_8_bss_2C == temp_r3_2) {
                                lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_2, u8 **, 0));
                            }
                            temp_r7 = M2C_FIELD(temp_r3_2, u32 *, 8);
                            var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7 >= (u32) lbl_8_bss_34) {
                                var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((u8 *) lbl_8_bss_18 == (u8 *) (temp_r3_2 + var_r6)) {
                                lbl_8_bss_18 = (unsigned int)(temp_r3_2);
                                lbl_8_bss_1C += var_r6;
                            } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                                if ((u8 *) lbl_8_bss_28 != 0) {
                                    M2C_FIELD(lbl_8_bss_28, u8 **, 4) = temp_r3_2;
                                }
                                M2C_FIELD(temp_r3_2, u8 ***, 4) = 0;
                                M2C_FIELD(temp_r3_2, u8 **, 0) = (u8 *) lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_2;
                            } else {
                                M2C_FIELD(temp_r3_2, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = (unsigned char)(temp_r3_2);
                            }
                        }
                    }
                    temp_r3_3 = M2C_FIELD(arg1, u8 ***, 0x20);
                    if (temp_r3_3 != 0) {
                        var_f1 = M2C_FIELD(*temp_r3_3, f32 (*)(M2C_UNK), 8)(1);
                    }
                }
                M2C_FIELD(arg1, s32 **, 0x24) = 0;
                M2C_FIELD(arg1, u8 ***, 0x20) = 0;
            }
        }
    }
    if (arg1 != 0) {
        temp_r3_4 = arg1 - 0x10;
        if ((s32) temp_r3_4 & 0xF) {
            fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
            return;
        }
        if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
            fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
            return;
        }
        if (((u32)(arg1) < (u32) lbl_8_bss_10) || ((u32)(arg1) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
            return;
        }
        temp_r4_4 = M2C_FIELD(temp_r3_4, u8 ***, 4);
        if (temp_r4_4 != 0) {
            *temp_r4_4 = M2C_FIELD(temp_r3_4, u8 **, 0);
        }
        temp_r4_5 = M2C_FIELD(temp_r3_4, u8 **, 0);
        if (temp_r4_5 != 0) {
            M2C_FIELD(temp_r4_5, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_4, u8 ***, 4);
        }
        if ((u8 *) lbl_8_bss_2C == temp_r3_4) {
            lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_4, u8 **, 0));
        }
        temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
        var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
            var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
        }
        if ((u8 *) lbl_8_bss_18 == (u8 *) (temp_r3_4 + var_r6_2)) {
            lbl_8_bss_18 = (unsigned int)(temp_r3_4);
            lbl_8_bss_1C += var_r6_2;
            return;
        }
        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
            if ((u8 *) lbl_8_bss_28 != 0) {
                M2C_FIELD(lbl_8_bss_28, u8 **, 4) = temp_r3_4;
            }
            M2C_FIELD(temp_r3_4, u8 ***, 4) = 0;
            M2C_FIELD(temp_r3_4, u8 **, 0) = (u8 *) lbl_8_bss_28;
            lbl_8_bss_28 = temp_r3_4;
            return;
        }
        M2C_FIELD(temp_r3_4, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char)(temp_r3_4);
    }
}
