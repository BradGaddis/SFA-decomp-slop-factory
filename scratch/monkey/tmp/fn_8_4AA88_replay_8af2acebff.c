#include "types.h"

extern f32 fn_8_3B7D8();                  /* extern */
extern M2C_UNK memcpy();                        /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
extern M2C_UNK **lbl_8_bss_24;
extern s32 *lbl_8_bss_28;
extern s32 *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern u8 lbl_8_data_2633;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_E58;

void fn_8_4AA88(u8 *arg0, u32 arg1, u8 arg2) {
    u32 spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    f32 temp_f1;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    u32 temp_ctr;
    u32 temp_r0;
    u32 temp_r11;
    u32 temp_r3_2;
    u32 temp_r6_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u8 *temp_r4_6;
    u8 *temp_r5_2;
    M2C_UNK *phi_r3;
    u32 phi_ctr;
    s32 phi_r6;
    u32 phi_r29;
    s32 phi_r3_2;
    s32 phi_r7;
    M2C_UNK *phi_r8;
    M2C_UNK *phi_r4;
    void *phi_r28;
    s32 phi_r6_2;
    M2C_UNK **phi_r7_2;
    s32 phi_r6_3;
    s32 phi_r8_2;
    s32 phi_r5;
    u32 *phi_r3_3;

    temp_f1 = fn_8_3B7D8(&sp8, arg0);
    phi_ctr = lbl_8_bss_34;
    phi_r6 = 0;
    phi_r7_2 = lbl_8_bss_24;
    phi_r6_3 = 0;
    phi_r8_2 = lbl_8_bss_30;
    if ((u32) lbl_8_bss_34 > 0U) {
        do {
            phi_r3 = *phi_r7_2;
            phi_r5 = 0;
loop_3:
            if (phi_r3 != NULL) {
                phi_r3 = *phi_r3;
                phi_r5 += 1;
                goto loop_3;
            }
            temp_r6 = phi_r6_3 + (((1 << (phi_r8_2 + 1)) + 0x10) * phi_r5);
            temp_ctr = phi_ctr - 1;
            phi_ctr = temp_ctr;
            phi_r6 = temp_r6;
            phi_r7_2 += 4;
            phi_r6_3 = temp_r6;
            phi_r8_2 += 1;
        } while (temp_ctr != 0U);
    }
    if (arg1 > (u32) (phi_r6 + (lbl_8_bss_1C - 1))) {
        fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_E58, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        abort();
    }
    if (arg1 > (u32) M2C_FIELD(arg0, u32 *, 4)) {
        spC = 3;
        if ((u32) M2C_FIELD(arg0, u32 *, 4) < 3U) {
            phi_r3_3 = &spC;
        } else {
            phi_r3_3 = arg0 + 4;
        }
        phi_r29 = *phi_r3_3;
loop_13:
        if (phi_r29 < arg1) {
            phi_r29 = ((phi_r29 * 2) + 3) - ((phi_r29 * 2) & 2);
            goto loop_13;
        }
        temp_r5 = phi_r29 + 1;
        if (temp_r5 == 0) {
            fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            phi_r28 = NULL;
        } else {
            temp_r0 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
            if (temp_r0 == 0) {
                phi_r3_2 = 0;
            } else {
                temp_r3 = 0x1F - CLZ(temp_r0);
                phi_r3_2 = temp_r3;
                if (temp_r3 >= (s32) lbl_8_bss_34) {
                    phi_r3_2 = -1;
                }
            }
            if ((phi_r3_2 != -1) && (temp_r7 = phi_r3_2 * 4, temp_r4 = *(lbl_8_bss_24 + temp_r7), phi_r4 = temp_r4, ((temp_r4 == NULL) == 0))) {
                if ((temp_r4 < (u32) lbl_8_bss_10) || (temp_r4 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    phi_r28 = NULL;
                } else {
                    *(lbl_8_bss_24 + temp_r7) = *temp_r4;
                    goto block_46;
                }
            } else {
                phi_r7 = 1 << (lbl_8_bss_30 + (phi_r3_2 + 1));
                phi_r4 = (s32 *) lbl_8_bss_18;
                if (phi_r3_2 == -1) {
                    phi_r7 = (temp_r5 + 0xF) & 0xFFFFFFF0;
                }
                temp_r11 = phi_r7 + 0x10;
                if (temp_r11 > (u32) lbl_8_bss_1C) {
                    phi_r8 = lbl_8_bss_28;
loop_41:
                    if (phi_r8 != NULL) {
                        temp_r7_2 = M2C_FIELD(phi_r8, s32 *, 8);
                        temp_r6_2 = (((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r11;
                        if (temp_r6_2 == 0U) {
                            temp_r4_2 = M2C_FIELD(phi_r8, s32 ***, 4);
                            if (temp_r4_2 != NULL) {
                                *temp_r4_2 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            }
                            temp_r4_3 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            if (temp_r4_3 != NULL) {
                                M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(phi_r8, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_28 == phi_r8) {
                                lbl_8_bss_28 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            }
                            phi_r4 = phi_r8;
                        } else if (temp_r6_2 > 0x10U) {
                            M2C_FIELD(phi_r8, s32 *, 8) = (s32) (temp_r7_2 - temp_r11);
                            phi_r4 = phi_r8 + temp_r6_2;
                        } else {
                            phi_r8 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            goto loop_41;
                        }
                    }
                    if (phi_r8 == NULL) {
                        fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        phi_r28 = NULL;
                    } else {
                        goto block_46;
                    }
                } else {
                    temp_r7_3 = lbl_8_bss_1C - temp_r11;
                    lbl_8_bss_1C = temp_r7_3;
                    lbl_8_bss_18 += temp_r11;
                    if (temp_r7_3 < (u32) lbl_8_bss_20) {
                        lbl_8_bss_20 = temp_r7_3;
                    }
block_46:
                    if (phi_r3_2 == -1) {
                        M2C_FIELD(phi_r4, s32 *, 8) = temp_r5;
                    } else {
                        M2C_FIELD(phi_r4, s32 *, 8) = phi_r3_2;
                    }
                    M2C_FIELD(phi_r4, s32 *, 4) = 0;
                    if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                        M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = phi_r4;
                    }
                    M2C_FIELD(phi_r4, M2C_UNK **, 0) = lbl_8_bss_2C;
                    lbl_8_bss_2C = phi_r4;
                    M2C_FIELD(phi_r4, s32 *, 0xC) = 0;
                    phi_r28 = phi_r4 + 0x10;
                }
            }
        }
        if ((void *) M2C_FIELD(arg0, void **, 8) != NULL) {
            if (arg2 != 0) {
                memcpy(phi_r28, M2C_FIELD(arg0, u32 *, 0));
            }
            temp_r5_2 = M2C_FIELD(arg0, void **, 8);
            if (temp_r5_2 != NULL) {
                temp_r3_2 = temp_r5_2 - 0x10;
                if (temp_r3_2 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((temp_r5_2 < (u32) lbl_8_bss_10) || (temp_r5_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                    if (temp_r4_4 != NULL) {
                        *temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    }
                    temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    if (temp_r4_5 != NULL) {
                        M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_2) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    }
                    temp_r7_4 = M2C_FIELD(temp_r3_2, u32 *, 8);
                    phi_r6_2 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                        phi_r6_2 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u32) lbl_8_bss_18 == (u32) (temp_r3_2 + phi_r6_2)) {
                        lbl_8_bss_18 = temp_r3_2;
                        lbl_8_bss_1C += phi_r6_2;
                    } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_2;
                        }
                        M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                        lbl_8_bss_28 = (M2C_UNK *) temp_r3_2;
                    } else {
                        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (M2C_UNK *) *(lbl_8_bss_24 + (temp_r7_4 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
                    }
                }
            }
        }
        M2C_FIELD(arg0, void **, 8) = phi_r28;
        M2C_FIELD(arg0, u32 *, 4) = phi_r29;
    }
    temp_r4_6 = M2C_FIELD(arg0, void **, 8);
    if (temp_r4_6 != NULL) {
        *(temp_r4_6 + arg1) = lbl_8_data_2633;
    }
    M2C_FIELD(arg0, u32 *, 0) = arg1;
}