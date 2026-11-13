#include "types.h"

extern f32 fn_8_A744();                              /* extern */
extern M2C_UNK fn_8_BCD0();                 /* extern */
extern M2C_UNK fn_8_BF14();                 /* extern */
extern M2C_UNK fn_8_C0D0();                             /* extern */
extern M2C_UNK fn_8_C0D8();                          /* extern */
extern M2C_UNK fn_8_C2FC();                             /* extern */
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

void fn_8_B728(s32 arg0, u8 *arg1, f32 farg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 *temp_r4;
    s32 *temp_r5;
    s32 temp_r0;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r3_2;
    void **temp_r4_2;
    void **temp_r4_4;
    u8 *temp_r28;
    u8 *temp_r28_2;
    u8 *temp_r28_3;
    u8 *temp_r29;
    u8 *temp_r29_2;
    u8 *temp_r29_3;
    u8 *temp_r3;
    u8 *temp_r3_3;
    void *temp_r4_3;
    void *temp_r4_5;
    f32 phi_f1;
    s32 phi_r6;
    f32 phi_f1_2;
    s32 phi_r6_2;

    temp_r29 = M2C_FIELD(arg1, void **, 0);
    phi_f1 = farg0;
    phi_f1_2 = farg0;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if (temp_r29 != NULL) {
        temp_r28 = M2C_FIELD(temp_r29, void **, 0);
        if (temp_r28 != NULL) {
            if ((u32) M2C_FIELD(temp_r28, u32 *, 0) != 0U) {
                fn_8_B728();
            }
            if ((u32) M2C_FIELD(temp_r28, u32 *, 4) != 0U) {
                fn_8_B728(arg0);
            }
            fn_8_C2FC(arg0);
            fn_8_C0D8(temp_r28 + 0xC);
            fn_8_C0D0(arg0);
            fn_8_BF14(temp_r28, 1);
        }
        temp_r28_2 = M2C_FIELD(temp_r29, void **, 4);
        if (temp_r28_2 != NULL) {
            if ((u32) M2C_FIELD(temp_r28_2, u32 *, 0) != 0U) {
                fn_8_B728(arg0);
            }
            if ((u32) M2C_FIELD(temp_r28_2, u32 *, 4) != 0U) {
                fn_8_B728(arg0);
            }
            fn_8_C2FC(arg0);
            fn_8_C0D8(temp_r28_2 + 0xC);
            fn_8_C0D0(arg0);
            fn_8_BF14(temp_r28_2, 1);
        }
        fn_8_C2FC(arg0);
        fn_8_BCD0(temp_r29 + 0xC, -1);
        fn_8_C0D0(arg0);
        temp_f1 = fn_8_A744(temp_r29);
        phi_f1 = temp_f1;
        phi_f1_2 = temp_f1;
    }
    temp_r28_3 = M2C_FIELD(arg1, void **, 4);
    if (temp_r28_3 != NULL) {
        temp_r29_2 = M2C_FIELD(temp_r28_3, void **, 0);
        if (temp_r29_2 != NULL) {
            if ((u32) M2C_FIELD(temp_r29_2, u32 *, 0) != 0U) {
                fn_8_B728(arg0);
            }
            if ((u32) M2C_FIELD(temp_r29_2, u32 *, 4) != 0U) {
                fn_8_B728(arg0);
            }
            fn_8_C2FC(arg0);
            fn_8_C0D8(temp_r29_2 + 0xC);
            fn_8_C0D0(arg0);
            fn_8_BF14(temp_r29_2, 1);
        }
        temp_r29_3 = M2C_FIELD(temp_r28_3, void **, 4);
        if (temp_r29_3 != NULL) {
            if ((u32) M2C_FIELD(temp_r29_3, u32 *, 0) != 0U) {
                fn_8_B728(arg0);
            }
            if ((u32) M2C_FIELD(temp_r29_3, u32 *, 4) != 0U) {
                fn_8_B728(arg0);
            }
            fn_8_C2FC(arg0);
            fn_8_C0D8(temp_r29_3 + 0xC);
            fn_8_C0D0(arg0);
            fn_8_BF14(temp_r29_3, 1);
        }
        fn_8_C2FC(arg0);
        fn_8_BCD0(temp_r28_3 + 0xC, -1);
        fn_8_C0D0(arg0);
        temp_f1_2 = fn_8_A744(temp_r28_3);
        phi_f1 = temp_f1_2;
        phi_f1_2 = temp_f1_2;
    }
    if (((arg1 + 0xC) != NULL) && ((arg1 + 0x1C) != NULL)) {
        temp_r4 = M2C_FIELD(arg1, s32 **, 0x20);
        if (temp_r4 != NULL) {
            temp_r0 = *temp_r4 - 1;
            *temp_r4 = temp_r0;
            if (temp_r0 == 0) {
                temp_r5 = M2C_FIELD(arg1, s32 **, 0x20);
                if (temp_r5 != NULL) {
                    temp_r3 = temp_r5 - 0x10;
                    if ((s32) temp_r3 & 0xF) {
                        __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
                    } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                        __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
                    } else if ((temp_r5 < (u32) lbl_8_bss_10) || (temp_r5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1_2 = (*( f32 *)(void *)&__m2c_bw3);
                    } else {
                        temp_r4_2 = M2C_FIELD(temp_r3, void ***, 4);
                        if (temp_r4_2 != NULL) {
                            *temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
                        }
                        temp_r4_3 = M2C_FIELD(temp_r3, void **, 0);
                        if (temp_r4_3 != NULL) {
                            M2C_FIELD(temp_r4_3, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
                        }
                        if ((void *) lbl_8_bss_2C == temp_r3) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3, void **, 0);
                        }
                        temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
                        phi_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7 >= (u32) lbl_8_bss_34) {
                            phi_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((void *) lbl_8_bss_18 == (void *) (temp_r3 + phi_r6)) {
                            lbl_8_bss_18 = temp_r3;
                            lbl_8_bss_1C += phi_r6;
                        } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                            if ((void *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3;
                            }
                            M2C_FIELD(temp_r3, void ***, 4) = NULL;
                            M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3;
                        } else {
                            M2C_FIELD(temp_r3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
                        }
                    }
                }
                temp_r3_2 = M2C_FIELD(arg1, void ***, 0x1C);
                if (temp_r3_2 != NULL) {
                    phi_f1_2 = M2C_FIELD(*temp_r3_2, f32 (**)(M2C_UNK), 8)(1);
                }
            }
            M2C_FIELD(arg1, s32 **, 0x20) = NULL;
            M2C_FIELD(arg1, void ***, 0x1C) = NULL;
        }
    }
    if (arg1 != NULL) {
        temp_r3_3 = arg1 - 0x10;
        if ((s32) temp_r3_3 & 0xF) {
            fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            return;
        }
        if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
            fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            return;
        }
        if ((arg1 < (u32) lbl_8_bss_10) || (arg1 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            return;
        }
        temp_r4_4 = M2C_FIELD(temp_r3_3, void ***, 4);
        if (temp_r4_4 != NULL) {
            *temp_r4_4 = M2C_FIELD(temp_r3_3, void **, 0);
        }
        temp_r4_5 = M2C_FIELD(temp_r3_3, void **, 0);
        if (temp_r4_5 != NULL) {
            M2C_FIELD(temp_r4_5, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
        }
        if ((void *) lbl_8_bss_2C == temp_r3_3) {
            lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
        }
        temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
        phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
            phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
        }
        if ((void *) lbl_8_bss_18 == (void *) (temp_r3_3 + phi_r6_2)) {
            lbl_8_bss_18 = temp_r3_3;
            lbl_8_bss_1C += phi_r6_2;
            return;
        }
        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
            if ((void *) lbl_8_bss_28 != NULL) {
                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
            }
            M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
            M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
            lbl_8_bss_28 = temp_r3_3;
            return;
        }
        M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
    }
}