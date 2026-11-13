#include "types.h"

extern f32 fn_8_2710C();            /* extern */
extern M2C_UNK fn_8_27174(); /* extern */
extern M2C_UNK fn_8_271E0();                 /* extern */
extern M2C_UNK fn_8_3B7D8(); /* extern */
extern s32 fn_8_47CCC();                       /* extern */
extern f32 fn_8_4AA88();                /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern M2C_UNK fn_8_4AFDC(); /* extern */
extern M2C_UNK fn_8_4B2A8(); /* extern */
extern f32 fn_8_7634();                         /* extern */
extern f32 memcpy();                          /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_4F8;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_644;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_ADC;

void fn_8_47400(s32 arg0, void *arg1) {
    u32 sp4C;
    s32 sp48;
    s32 sp44;
    M2C_UNK sp38;
    M2C_UNK sp2C;
    u32 sp20;
    void *sp1C;
    u32 sp18;
    u32 sp14;
    M2C_UNK sp10;
    u8 sp8;
    M2C_UNK *var_r4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f1;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 temp_cr0_eq_3;
    s32 temp_cr0_eq_4;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    u32 *var_r3;
    u32 temp_r24_2;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_6;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    void **temp_r3;
    void **temp_r4;
    void **temp_r4_3;
    void **temp_r4_5;
    void **temp_r4_7;
    void *temp_r24;
    void *temp_r24_3;
    u8 *temp_r3_5;
    void *temp_r4_2;
    void *temp_r4_4;
    void *temp_r4_6;
    void *temp_r4_8;
    void *var_r31;

    sp48 = 0;
    sp44 = 0;
    sp4C = 0U;
    sp48 = 0;
    temp_r3 = M2C_FIELD(arg1, void ***, 0x2C);
    var_r31 = M2C_FIELD(*temp_r3, void *(**)(void **), 0x28)(temp_r3);
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw4;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw5;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw6;
loop_82:
    if (var_r31 != NULL) {
        sp1C = var_r31;
        temp_r24 = M2C_FIELD(var_r31, void **, 0x14);
        var_r31 = temp_r24;
        fn_8_271E0(&sp38, fn_8_47CCC(M2C_FIELD(arg1, s32 *, 0x28) + 0x150, &sp1C));
        var_r4 = &lbl_8_rodata_644;
        if (temp_r24 == NULL) {
            var_r4 = &lbl_8_rodata_4F8;
        }
        fn_8_27174(&sp2C, var_r4, &sp38);
        temp_f1 = fn_8_2710C(&sp20, &sp2C, &sp44);
        sp14 = -1U;
        if (sp20 < 0U) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_ADC, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            abort();
        }
        var_r3 = &sp14;
        sp18 = sp20;
        if (sp20 < sp14) {
            var_r3 = &sp18;
        }
        temp_r24_2 = *var_r3;
        if (&sp44 == &sp20) {
            fn_8_4B2A8(&sp44, 0, 0, 0, 0);
            var_f1 = fn_8_4AA88(&sp44, temp_r24_2, 1);
        } else {
            fn_8_4AA88(&sp44, temp_r24_2, 0);
            var_f1 = memcpy(sp4C, sp28, temp_r24_2);
        }
        temp_cr0_eq = sp28 == 0U;
        if (temp_cr0_eq == 0) {
            if (temp_cr0_eq == 0) {
                temp_r3_2 = sp28 - 0x10;
                if (temp_r3_2 & 0xF) {
                    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
                } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
                } else if (sp28 >= (u32) lbl_8_bss_10) {
                    if (sp28 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                        goto block_18;
                    }
                    temp_r4 = M2C_FIELD(temp_r3_2, void ***, 4);
                    if (temp_r4 != NULL) {
                        *temp_r4 = M2C_FIELD(temp_r3_2, void **, 0);
                    }
                    temp_r4_2 = M2C_FIELD(temp_r3_2, void **, 0);
                    if (temp_r4_2 != NULL) {
                        M2C_FIELD(temp_r4_2, void ***, 4) = (void **) M2C_FIELD(temp_r3_2, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_2) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_2, void **, 0);
                    }
                    temp_r7 = M2C_FIELD(temp_r3_2, u32 *, 8);
                    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u32) lbl_8_bss_18 == (u32) (temp_r3_2 + var_r6)) {
                        lbl_8_bss_18 = temp_r3_2;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_2;
                        }
                        M2C_FIELD(temp_r3_2, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_2, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = (void *) temp_r3_2;
                    } else {
                        M2C_FIELD(temp_r3_2, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
                    }
                } else {
block_18:
                    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
                }
            }
        }
        temp_cr0_eq_2 = sp34 == 0U;
        if (temp_cr0_eq_2 == 0) {
            if (temp_cr0_eq_2 == 0) {
                temp_r3_3 = sp34 - 0x10;
                if (temp_r3_3 & 0xF) {
                    __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw4);
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw5);
                } else if (sp34 >= (u32) lbl_8_bss_10) {
                    if (sp34 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                        goto block_42;
                    }
                    temp_r4_3 = M2C_FIELD(temp_r3_3, void ***, 4);
                    if (temp_r4_3 != NULL) {
                        *temp_r4_3 = M2C_FIELD(temp_r3_3, void **, 0);
                    }
                    temp_r4_4 = M2C_FIELD(temp_r3_3, void **, 0);
                    if (temp_r4_4 != NULL) {
                        M2C_FIELD(temp_r4_4, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
                    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u32) lbl_8_bss_18 == (u32) (temp_r3_3 + var_r6_2)) {
                        lbl_8_bss_18 = temp_r3_3;
                        lbl_8_bss_1C += var_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_3;
                        }
                        M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = (void *) temp_r3_3;
                    } else {
                        M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
                    }
                } else {
block_42:
                    __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw6);
                }
            }
        }
        temp_cr0_eq_3 = sp40 == 0U;
        if (temp_cr0_eq_3 == 0) {
            if (temp_cr0_eq_3 == 0) {
                temp_r3_4 = sp40 - 0x10;
                if (temp_r3_4 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (sp40 >= (u32) lbl_8_bss_10) {
                    if (sp40 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                        goto block_66;
                    }
                    temp_r4_5 = M2C_FIELD(temp_r3_4, void ***, 4);
                    if (temp_r4_5 != NULL) {
                        *temp_r4_5 = M2C_FIELD(temp_r3_4, void **, 0);
                    }
                    temp_r4_6 = M2C_FIELD(temp_r3_4, void **, 0);
                    if (temp_r4_6 != NULL) {
                        M2C_FIELD(temp_r4_6, void ***, 4) = (void **) M2C_FIELD(temp_r3_4, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_4) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_4, void **, 0);
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_4, u32 *, 8);
                    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u32) lbl_8_bss_18 == (u32) (temp_r3_4 + var_r6_3)) {
                        lbl_8_bss_18 = temp_r3_4;
                        lbl_8_bss_1C += var_r6_3;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_4;
                        }
                        M2C_FIELD(temp_r3_4, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_4, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = (void *) temp_r3_4;
                    } else {
                        M2C_FIELD(temp_r3_4, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
                    }
                } else {
block_66:
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                }
            }
        }
        goto loop_82;
    }
    temp_r3_5 = fn_8_4AB4(0x28);
    if (temp_r3_5 != NULL) {
        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_128C;
        temp_r24_3 = temp_r3_5 + 0x1C;
        M2C_FIELD(temp_r3_5, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_1D68;
        M2C_FIELD(temp_r3_5, s8 *, 8) = 1;
        M2C_FIELD(temp_r3_5, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_5, s32 *, 0x10) = -1;
        M2C_FIELD(temp_r3_5, s32 *, 0x14) = 0;
        M2C_FIELD(temp_r3_5, s32 *, 0x18) = 0;
        M2C_FIELD(temp_r3_5, s32 *, 0x20) = sp48;
        fn_8_3B7D8(&sp10, temp_r24_3, 1, &lbl_8_data_1D68, 0, temp_r3_5);
        sp8 = spC;
        fn_8_4AFDC(temp_r24_3, sp4C, sp4C + sp44, &sp10, &sp8);
    }
    temp_f1_2 = fn_8_7634(arg0, temp_r3_5);
    temp_cr0_eq_4 = sp4C == 0U;
    if (temp_cr0_eq_4 == 0) {
        if (temp_cr0_eq_4 == 0) {
            temp_r3_6 = sp4C - 0x10;
            if (temp_r3_6 & 0xF) {
                fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                return;
            }
            if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                return;
            }
            if (sp4C >= (u32) lbl_8_bss_10) {
                if (sp4C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                    goto block_93;
                }
                temp_r4_7 = M2C_FIELD(temp_r3_6, void ***, 4);
                if (temp_r4_7 != NULL) {
                    *temp_r4_7 = M2C_FIELD(temp_r3_6, void **, 0);
                }
                temp_r4_8 = M2C_FIELD(temp_r3_6, void **, 0);
                if (temp_r4_8 != NULL) {
                    M2C_FIELD(temp_r4_8, void ***, 4) = (void **) M2C_FIELD(temp_r3_6, void ***, 4);
                }
                if ((void *) lbl_8_bss_2C == temp_r3_6) {
                    lbl_8_bss_2C = M2C_FIELD(temp_r3_6, void **, 0);
                }
                temp_r7_4 = M2C_FIELD(temp_r3_6, u32 *, 8);
                var_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                    var_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if ((u32) lbl_8_bss_18 == (u32) (temp_r3_6 + var_r6_4)) {
                    lbl_8_bss_18 = temp_r3_6;
                    lbl_8_bss_1C += var_r6_4;
                    return;
                }
                if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                    if ((void *) lbl_8_bss_28 != NULL) {
                        M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_6;
                    }
                    M2C_FIELD(temp_r3_6, void ***, 4) = NULL;
                    M2C_FIELD(temp_r3_6, void **, 0) = (void *) lbl_8_bss_28;
                    lbl_8_bss_28 = (void *) temp_r3_6;
                    return;
                }
                M2C_FIELD(temp_r3_6, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_4 * 4));
                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = temp_r3_6;
            } else {
block_93:
                fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            }
        }
    }
}