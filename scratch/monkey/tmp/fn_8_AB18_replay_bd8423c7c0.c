#include "types.h"

extern f32 fn_8_A744();                              /* extern */
extern M2C_UNK fn_8_B0C8();                 /* extern */
extern M2C_UNK fn_8_B314();                 /* extern */
extern M2C_UNK fn_8_B4D0();                             /* extern */
extern M2C_UNK fn_8_B4D8();                          /* extern */
extern M2C_UNK fn_8_B704();                             /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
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
    void **temp_r3_3;
    void **temp_r4_2;
    void **temp_r4_4;
    u8 *temp_r28;
    u8 *temp_r28_2;
    u8 *temp_r28_3;
    u8 *temp_r29;
    u8 *temp_r29_2;
    u8 *temp_r29_3;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_4;
    void *temp_r4_3;
    void *temp_r4_5;

    var_f1 = farg0;
    temp_r29 = M2C_FIELD(arg1, void **, 0);
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if (temp_r29 != NULL) {
        temp_r28 = M2C_FIELD(temp_r29, void **, 0);
        if (temp_r28 != NULL) {
            if ((u32) M2C_FIELD(temp_r28, u32 *, 0) != 0U) {
                fn_8_AB18();
            }
            if ((u32) M2C_FIELD(temp_r28, u32 *, 4) != 0U) {
                fn_8_AB18(arg0);
            }
            fn_8_B704(arg0);
            fn_8_B4D8(temp_r28 + 0xC);
            fn_8_B4D0(arg0);
            fn_8_B314(temp_r28, 1);
        }
        temp_r28_2 = M2C_FIELD(temp_r29, void **, 4);
        if (temp_r28_2 != NULL) {
            if ((u32) M2C_FIELD(temp_r28_2, u32 *, 0) != 0U) {
                fn_8_AB18(arg0);
            }
            if ((u32) M2C_FIELD(temp_r28_2, u32 *, 4) != 0U) {
                fn_8_AB18(arg0);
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
    temp_r28_3 = M2C_FIELD(arg1, void **, 4);
    if (temp_r28_3 != NULL) {
        temp_r29_2 = M2C_FIELD(temp_r28_3, void **, 0);
        if (temp_r29_2 != NULL) {
            if ((u32) M2C_FIELD(temp_r29_2, u32 *, 0) != 0U) {
                fn_8_AB18(arg0);
            }
            if ((u32) M2C_FIELD(temp_r29_2, u32 *, 4) != 0U) {
                fn_8_AB18(arg0);
            }
            fn_8_B704(arg0);
            fn_8_B4D8(temp_r29_2 + 0xC);
            fn_8_B4D0(arg0);
            fn_8_B314(temp_r29_2, 1);
        }
        temp_r29_3 = M2C_FIELD(temp_r28_3, void **, 4);
        if (temp_r29_3 != NULL) {
            if ((u32) M2C_FIELD(temp_r29_3, u32 *, 0) != 0U) {
                fn_8_AB18(arg0);
            }
            if ((u32) M2C_FIELD(temp_r29_3, u32 *, 4) != 0U) {
                fn_8_AB18(arg0);
            }
            fn_8_B704(arg0);
            fn_8_B4D8(temp_r29_3 + 0xC);
            fn_8_B4D0(arg0);
            fn_8_B314(temp_r29_3, 1);
        }
        fn_8_B704(arg0);
        fn_8_B0C8(temp_r28_3 + 0xC, -1);
        fn_8_B4D0(arg0);
        var_f1 = fn_8_A744(temp_r28_3);
    }
    if ((arg1 + 0xC) != NULL) {
        temp_r3 = arg1 + 0x10;
        if ((temp_r3 != NULL) && ((temp_r3 + 0x10) != NULL)) {
            temp_r4 = M2C_FIELD(arg1, s32 **, 0x24);
            if (temp_r4 != NULL) {
                temp_r0 = *temp_r4 - 1;
                *temp_r4 = temp_r0;
                if (temp_r0 == 0) {
                    temp_r5 = M2C_FIELD(arg1, s32 **, 0x24);
                    if (temp_r5 != NULL) {
                        temp_r3_2 = temp_r5 - 0x10;
                        if ((s32) temp_r3_2 & 0xF) {
                            __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            var_f1 = (*( f32 *)(void *)&__m2c_bw1);
                        } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                            __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            var_f1 = (*( f32 *)(void *)&__m2c_bw2);
                        } else if ((temp_r5 < (u32) lbl_8_bss_10) || (temp_r5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            var_f1 = (*( f32 *)(void *)&__m2c_bw3);
                        } else {
                            temp_r4_2 = M2C_FIELD(temp_r3_2, void ***, 4);
                            if (temp_r4_2 != NULL) {
                                *temp_r4_2 = M2C_FIELD(temp_r3_2, void **, 0);
                            }
                            temp_r4_3 = M2C_FIELD(temp_r3_2, void **, 0);
                            if (temp_r4_3 != NULL) {
                                M2C_FIELD(temp_r4_3, void ***, 4) = (void **) M2C_FIELD(temp_r3_2, void ***, 4);
                            }
                            if ((void *) lbl_8_bss_2C == temp_r3_2) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_2, void **, 0);
                            }
                            temp_r7 = M2C_FIELD(temp_r3_2, u32 *, 8);
                            var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7 >= (u32) lbl_8_bss_34) {
                                var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((void *) lbl_8_bss_18 == (void *) (temp_r3_2 + var_r6)) {
                                lbl_8_bss_18 = temp_r3_2;
                                lbl_8_bss_1C += var_r6;
                            } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                                if ((void *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_2;
                                }
                                M2C_FIELD(temp_r3_2, void ***, 4) = NULL;
                                M2C_FIELD(temp_r3_2, void **, 0) = (void *) lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_2;
                            } else {
                                M2C_FIELD(temp_r3_2, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
                            }
                        }
                    }
                    temp_r3_3 = M2C_FIELD(arg1, void ***, 0x20);
                    if (temp_r3_3 != NULL) {
                        var_f1 = M2C_FIELD(*temp_r3_3, f32 (**)(M2C_UNK), 8)(1);
                    }
                }
                M2C_FIELD(arg1, s32 **, 0x24) = NULL;
                M2C_FIELD(arg1, void ***, 0x20) = NULL;
            }
        }
    }
    if (arg1 != NULL) {
        temp_r3_4 = arg1 - 0x10;
        if ((s32) temp_r3_4 & 0xF) {
            fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            return;
        }
        if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
            fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            return;
        }
        if ((arg1 < (u32) lbl_8_bss_10) || (arg1 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            return;
        }
        temp_r4_4 = M2C_FIELD(temp_r3_4, void ***, 4);
        if (temp_r4_4 != NULL) {
            *temp_r4_4 = M2C_FIELD(temp_r3_4, void **, 0);
        }
        temp_r4_5 = M2C_FIELD(temp_r3_4, void **, 0);
        if (temp_r4_5 != NULL) {
            M2C_FIELD(temp_r4_5, void ***, 4) = (void **) M2C_FIELD(temp_r3_4, void ***, 4);
        }
        if ((void *) lbl_8_bss_2C == temp_r3_4) {
            lbl_8_bss_2C = M2C_FIELD(temp_r3_4, void **, 0);
        }
        temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
        var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
            var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
        }
        if ((void *) lbl_8_bss_18 == (void *) (temp_r3_4 + var_r6_2)) {
            lbl_8_bss_18 = temp_r3_4;
            lbl_8_bss_1C += var_r6_2;
            return;
        }
        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
            if ((void *) lbl_8_bss_28 != NULL) {
                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_4;
            }
            M2C_FIELD(temp_r3_4, void ***, 4) = NULL;
            M2C_FIELD(temp_r3_4, void **, 0) = (void *) lbl_8_bss_28;
            lbl_8_bss_28 = temp_r3_4;
            return;
        }
        M2C_FIELD(temp_r3_4, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
    }
}