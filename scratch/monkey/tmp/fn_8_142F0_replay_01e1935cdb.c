#include "types.h"

extern f32 fn_8_13034(); /* extern */
extern f32 fn_8_14BD0();        /* extern */
extern M2C_UNK fn_8_39790();     /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1464;
__declspec(section ".data") extern M2C_UNK lbl_8_data_FF0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

s32 fn_8_142F0(u8 *arg0, s32 arg1) {
    M2C_UNK sp30;
    s32 *sp2C;
    void **sp28;
    s32 *sp24;
    void **sp20;
    s32 *sp1C;
    void **sp18;
    s32 *sp14;
    void **sp10;
    void *spC;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_ret;
    s32 *temp_r4;
    s32 *temp_r4_4;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    u32 temp_r5;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    void **temp_r4_2;
    void **temp_r4_5;
    void **temp_r4_7;
    void **temp_r4_9;
    void *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    void *temp_r4_10;
    void *temp_r4_3;
    void *temp_r4_6;
    void *temp_r4_8;
    s32 phi_r6;
    s32 phi_r6_2;
    f32 phi_f1;
    s32 phi_r6_3;
    f32 phi_f1_2;
    s32 phi_r6_4;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, s32 **, 0xC);
    sp2C = temp_r4;
    sp28 = M2C_FIELD(temp_r3, void ***, 8);
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw4;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw5;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw6;
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    spC = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp8, arg0 + 0x134, &spC);
    M2C_FIELD(*sp28, M2C_UNK (**)(M2C_UNK *, void **, void *), 0x54)(&sp30, sp28, arg0);
    temp_f1 = fn_8_14BD0(&sp18, arg0, &sp30);
    sp24 = sp1C;
    sp20 = sp18;
    if (sp1C != NULL) {
        *sp1C += 1;
    }
    if (sp1C != NULL) {
        temp_r0 = *sp1C - 1;
        *sp1C = temp_r0;
        if (temp_r0 == 0) {
            if (sp1C != NULL) {
                temp_r3_2 = sp1C - 0x10;
                if ((s32) temp_r3_2 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((sp1C < (u32) lbl_8_bss_10) || (sp1C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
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
            if (sp18 != NULL) {
                M2C_FIELD(*sp18, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp1C = NULL;
        sp18 = NULL;
    }
    temp_r5 = fn_801EF850((u32) sp20, 0U, (u32) &lbl_8_data_1464, (u32) &lbl_8_data_FF0, 0U);
    sp10 = M2C_FIELD(arg0, void ***, 0x10C);
    temp_r4_4 = M2C_FIELD(arg0, s32 **, 0x110);
    sp14 = temp_r4_4;
    if (temp_r4_4 != NULL) {
        *temp_r4_4 += 1;
    }
    temp_ret = fn_8_13034(arg0, &sp10, temp_r5, arg1, 0);
    temp_f1_2 = temp_ret;
    phi_f1 = temp_f1_2;
    phi_f1_2 = temp_f1_2;
    if (sp14 != NULL) {
        temp_r0_2 = *sp14 - 1;
        *sp14 = temp_r0_2;
        if (temp_r0_2 == 0) {
            if (sp14 != NULL) {
                temp_r3_3 = sp14 - 0x10;
                if ((s32) temp_r3_3 & 0xF) {
                    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    temp_f1_3 = (*( f32 *)(void *)&__m2c_bw1);
                    phi_f1 = temp_f1_3;
                    phi_f1_2 = temp_f1_3;
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    temp_f1_4 = (*( f32 *)(void *)&__m2c_bw2);
                    phi_f1 = temp_f1_4;
                    phi_f1_2 = temp_f1_4;
                } else if ((sp14 < (u32) lbl_8_bss_10) || (sp14 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    temp_f1_5 = (*( f32 *)(void *)&__m2c_bw3);
                    phi_f1 = temp_f1_5;
                    phi_f1_2 = temp_f1_5;
                } else {
                    temp_r4_5 = M2C_FIELD(temp_r3_3, void ***, 4);
                    if (temp_r4_5 != NULL) {
                        *temp_r4_5 = M2C_FIELD(temp_r3_3, void **, 0);
                    }
                    temp_r4_6 = M2C_FIELD(temp_r3_3, void **, 0);
                    if (temp_r4_6 != NULL) {
                        M2C_FIELD(temp_r4_6, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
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
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
                        }
                        M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_3;
                    } else {
                        M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
                    }
                }
            }
            if (sp10 != NULL) {
                temp_f1_6 = M2C_FIELD(*sp10, f32 (**)(M2C_UNK), 8)(1);
                phi_f1 = temp_f1_6;
                phi_f1_2 = temp_f1_6;
            }
        }
        sp14 = NULL;
        sp10 = NULL;
    }
    if (sp24 != NULL) {
        temp_r0_3 = *sp24 - 1;
        *sp24 = temp_r0_3;
        if (temp_r0_3 == 0) {
            if (sp24 != NULL) {
                temp_r3_4 = sp24 - 0x10;
                if ((s32) temp_r3_4 & 0xF) {
                    __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    phi_f1_2 = (*( f32 *)(void *)&__m2c_bw4);
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    phi_f1_2 = (*( f32 *)(void *)&__m2c_bw5);
                } else if ((sp24 < (u32) lbl_8_bss_10) || (sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    phi_f1_2 = (*( f32 *)(void *)&__m2c_bw6);
                } else {
                    temp_r4_7 = M2C_FIELD(temp_r3_4, void ***, 4);
                    if (temp_r4_7 != NULL) {
                        *temp_r4_7 = M2C_FIELD(temp_r3_4, void **, 0);
                    }
                    temp_r4_8 = M2C_FIELD(temp_r3_4, void **, 0);
                    if (temp_r4_8 != NULL) {
                        M2C_FIELD(temp_r4_8, void ***, 4) = (void **) M2C_FIELD(temp_r3_4, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_4) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_4, void **, 0);
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_4, u32 *, 8);
                    phi_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        phi_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_4 + phi_r6_3)) {
                        lbl_8_bss_18 = temp_r3_4;
                        lbl_8_bss_1C += phi_r6_3;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_4;
                        }
                        M2C_FIELD(temp_r3_4, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_4, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_4;
                    } else {
                        M2C_FIELD(temp_r3_4, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
                    }
                }
            }
            if (sp20 != NULL) {
                phi_f1_2 = M2C_FIELD(*sp20, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp24 = NULL;
        sp20 = NULL;
    }
    if (sp2C != NULL) {
        temp_r0_4 = *sp2C - 1;
        *sp2C = temp_r0_4;
        if (temp_r0_4 == 0) {
            if (sp2C != NULL) {
                temp_r3_5 = sp2C - 0x10;
                if ((s32) temp_r3_5 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((sp2C < (u32) lbl_8_bss_10) || (sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_9 = M2C_FIELD(temp_r3_5, void ***, 4);
                    if (temp_r4_9 != NULL) {
                        *temp_r4_9 = M2C_FIELD(temp_r3_5, void **, 0);
                    }
                    temp_r4_10 = M2C_FIELD(temp_r3_5, void **, 0);
                    if (temp_r4_10 != NULL) {
                        M2C_FIELD(temp_r4_10, void ***, 4) = (void **) M2C_FIELD(temp_r3_5, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_5) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_5, void **, 0);
                    }
                    temp_r7_4 = M2C_FIELD(temp_r3_5, u32 *, 8);
                    phi_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                        phi_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_5 + phi_r6_4)) {
                        lbl_8_bss_18 = temp_r3_5;
                        lbl_8_bss_1C += phi_r6_4;
                    } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_5;
                        }
                        M2C_FIELD(temp_r3_5, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_5, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_5;
                    } else {
                        M2C_FIELD(temp_r3_5, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_4 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = temp_r3_5;
                    }
                }
            }
            if (sp28 != NULL) {
                M2C_FIELD(*sp28, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp2C = NULL;
        sp28 = NULL;
    }
    return (*( s32 *)(void *)&(temp_ret));
}