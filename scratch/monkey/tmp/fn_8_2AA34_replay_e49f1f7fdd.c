#include "types.h"

void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern f32 fn_8_7634();                    /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_11E4;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_2AA34(u8 *arg0) {
    s32 *sp10;
    void **spC;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 *temp_r4;
    s32 *temp_r4_4;
    s32 *temp_r4_5;
    s32 *temp_r4_8;
    s32 *temp_r5;
    s32 *temp_r5_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    void **temp_r3_3;
    void **temp_r3_6;
    void **temp_r4_2;
    void **temp_r4_6;
    void **temp_r4_9;
    void *temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_7;
    void *temp_r4_10;
    void *temp_r4_3;
    void *temp_r4_7;
    s32 phi_r6;
    s32 phi_r6_2;
    f32 phi_f1;
    s32 phi_r6_3;

    temp_f1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), f32 (**)(), 0x2C)();
    temp_r3 = M2C_FIELD(arg0, void **, 0x148);
    temp_r30 = temp_r3 + 8;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if ((void *) (arg0 + 0x10C) != temp_r30) {
        temp_r4 = M2C_FIELD(arg0, s32 **, 0x110);
        if (temp_r4 != NULL) {
            temp_r0 = *temp_r4 - 1;
            *temp_r4 = temp_r0;
            if (temp_r0 == 0) {
                temp_r5 = M2C_FIELD(arg0, s32 **, 0x110);
                if (temp_r5 != NULL) {
                    temp_r3_2 = temp_r5 - 0x10;
                    if ((s32) temp_r3_2 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((temp_r5 < (u32) lbl_8_bss_10) || (temp_r5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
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
                        phi_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7 >= (u32) lbl_8_bss_34) {
                            phi_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((void *) lbl_8_bss_18 == (void *) (temp_r3_2 + phi_r6)) {
                            lbl_8_bss_18 = temp_r3_2;
                            lbl_8_bss_1C += phi_r6;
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
                temp_r3_3 = M2C_FIELD(arg0, void ***, 0x10C);
                if (temp_r3_3 != NULL) {
                    M2C_FIELD(*temp_r3_3, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            M2C_FIELD(arg0, s32 **, 0x110) = NULL;
            M2C_FIELD(arg0, void ***, 0x10C) = NULL;
        }
        M2C_FIELD(arg0, void ***, 0x10C) = (void **) M2C_FIELD(temp_r3, void ***, 8);
        M2C_FIELD(arg0, s32 **, 0x110) = (s32 *) M2C_FIELD(temp_r30, s32 **, 4);
        temp_r4_4 = M2C_FIELD(arg0, s32 **, 0x110);
        if (temp_r4_4 != NULL) {
            *temp_r4_4 += 1;
        }
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), M2C_UNK (**)(void *, M2C_UNK), 0x58)(arg0, -1);
    M2C_FIELD(arg0, s32 *, 0x140) = (s32) M2C_FIELD(arg0, s32 *, 0x13C);
    temp_r3_4 = fn_8_4AB4(0x18);
    if (temp_r3_4 != NULL) {
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_4, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_11E4;
        M2C_FIELD(temp_r3_4, s32 *, 8) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_4, u8 *, 0x10) = sp8;
        M2C_FIELD(temp_r3_4, void **, 0x14) = (void *) (temp_r3_4 + 0xC);
    }
    temp_f1_2 = fn_8_7634(&spC, temp_r3_4);
    phi_f1 = temp_f1_2;
    if ((void *) (arg0 + 0xFC) != &spC) {
        temp_r4_5 = M2C_FIELD(arg0, s32 **, 0x100);
        if (temp_r4_5 != NULL) {
            temp_r0_2 = *temp_r4_5 - 1;
            *temp_r4_5 = temp_r0_2;
            if (temp_r0_2 == 0) {
                temp_r5_2 = M2C_FIELD(arg0, s32 **, 0x100);
                if (temp_r5_2 != NULL) {
                    temp_r3_5 = temp_r5_2 - 0x10;
                    if ((s32) temp_r3_5 & 0xF) {
                        __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw1);
                    } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                        __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw2);
                    } else if ((temp_r5_2 < (u32) lbl_8_bss_10) || (temp_r5_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw3);
                    } else {
                        temp_r4_6 = M2C_FIELD(temp_r3_5, void ***, 4);
                        if (temp_r4_6 != NULL) {
                            *temp_r4_6 = M2C_FIELD(temp_r3_5, void **, 0);
                        }
                        temp_r4_7 = M2C_FIELD(temp_r3_5, void **, 0);
                        if (temp_r4_7 != NULL) {
                            M2C_FIELD(temp_r4_7, void ***, 4) = (void **) M2C_FIELD(temp_r3_5, void ***, 4);
                        }
                        if ((void *) lbl_8_bss_2C == temp_r3_5) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_5, void **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_5, u32 *, 8);
                        phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((void *) lbl_8_bss_18 == (void *) (temp_r3_5 + phi_r6_2)) {
                            lbl_8_bss_18 = temp_r3_5;
                            lbl_8_bss_1C += phi_r6_2;
                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((void *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_5;
                            }
                            M2C_FIELD(temp_r3_5, void ***, 4) = NULL;
                            M2C_FIELD(temp_r3_5, void **, 0) = (void *) lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_5;
                        } else {
                            M2C_FIELD(temp_r3_5, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = temp_r3_5;
                        }
                    }
                }
                temp_r3_6 = M2C_FIELD(arg0, void ***, 0xFC);
                if (temp_r3_6 != NULL) {
                    phi_f1 = M2C_FIELD(*temp_r3_6, f32 (**)(M2C_UNK), 8)(1);
                }
            }
            M2C_FIELD(arg0, s32 **, 0x100) = NULL;
            M2C_FIELD(arg0, void ***, 0xFC) = NULL;
        }
        M2C_FIELD(arg0, void ***, 0xFC) = spC;
        M2C_FIELD(arg0, s32 **, 0x100) = sp10;
        temp_r4_8 = M2C_FIELD(arg0, s32 **, 0x100);
        if (temp_r4_8 != NULL) {
            *temp_r4_8 += 1;
        }
    }
    if (sp10 != NULL) {
        temp_r0_3 = *sp10 - 1;
        *sp10 = temp_r0_3;
        if (temp_r0_3 == 0) {
            if (sp10 != NULL) {
                temp_r3_7 = sp10 - 0x10;
                if ((s32) temp_r3_7 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((sp10 < (u32) lbl_8_bss_10) || (sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_9 = M2C_FIELD(temp_r3_7, void ***, 4);
                    if (temp_r4_9 != NULL) {
                        *temp_r4_9 = M2C_FIELD(temp_r3_7, void **, 0);
                    }
                    temp_r4_10 = M2C_FIELD(temp_r3_7, void **, 0);
                    if (temp_r4_10 != NULL) {
                        M2C_FIELD(temp_r4_10, void ***, 4) = (void **) M2C_FIELD(temp_r3_7, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_7) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_7, void **, 0);
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_7, u32 *, 8);
                    phi_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        phi_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_7 + phi_r6_3)) {
                        lbl_8_bss_18 = temp_r3_7;
                        lbl_8_bss_1C += phi_r6_3;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_7;
                        }
                        M2C_FIELD(temp_r3_7, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_7, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_7;
                    } else {
                        M2C_FIELD(temp_r3_7, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = temp_r3_7;
                    }
                }
            }
            if (spC != NULL) {
                M2C_FIELD(*spC, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp10 = NULL;
        spC = NULL;
    }
}