#include "types.h"

extern f32 fn_8_4C4E4();                     /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_42200(void * __restrict arg0, M2C_UNK * __restrict *arg1) {
    void *self = arg0;
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    u32 temp_r0;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r5;
    u32 var_r3;
    f32 var_f1;
    s32 *temp_r4;
    s32 *temp_r5_2;
    s32 temp_r0_2;
    s32 temp_r3_2;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r3_5;

    temp_r3 = *arg1;
    if (temp_r3 == (M2C_UNK *) M2C_FIELD(self, M2C_UNK **, 0xC)) {
        var_r3 = (u32) (M2C_FIELD(temp_r3, M2C_UNK **, 4));
        if (var_r3 != 0) {
loop_4:
            temp_r0 = *(u32 *) var_r3;
            if (temp_r0 != 0) {
                var_r3 = temp_r0;
                goto loop_4;
            }
            *arg1 = (M2C_UNK *) var_r3;
        } else {
loop_8:
            temp_r5 = *arg1;
            temp_r3_2 = M2C_FIELD(temp_r5, s32 *, 8) & 0xFFFFFFFE;
            if ((u32) temp_r5 != *(u32 *) temp_r3_2) {
                *arg1 = (M2C_UNK *) temp_r3_2;
                goto loop_8;
            }
            *arg1 = (M2C_UNK *) temp_r3_2;
        }
        M2C_FIELD(self, M2C_UNK **, 0xC) = (M2C_UNK *) *arg1;
    }
    var_f1 = fn_8_4C4E4(temp_r3, M2C_FIELD(self, s32 *, 4));
    if ((temp_r3 + 0xC) != NULL) {
        temp_r3_3 = temp_r3 + 0x10;
        if ((temp_r3_3 != NULL) && ((temp_r3_3 + 0x10) != NULL)) {
            temp_r4 = M2C_FIELD(temp_r3, s32 **, 0x24);
            if (temp_r4 != NULL) {
                temp_r0_2 = *temp_r4 - 1;
                *temp_r4 = temp_r0_2;
                if (temp_r0_2 == 0) {
                    temp_r5_2 = M2C_FIELD(temp_r3, s32 **, 0x24);
                    if (temp_r5_2 != NULL) {
                        temp_r3_4 = temp_r5_2 - 0x10;
                        if ((s32) temp_r3_4 & 0xF) {
                            __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, 0, 0, 0, 0, 0, 0, 0));
                            var_f1 = (*( f32 *)(void *)&__m2c_bw1);
                        } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                            __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, 0, 0, 0, 0, 0, 0, 0));
                            var_f1 = (*( f32 *)(void *)&__m2c_bw2);
                        } else if (((u32) temp_r5_2 < (u32) lbl_8_bss_10) || ((u32) temp_r5_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, 0, 0, 0, 0, 0, 0, 0));
                            var_f1 = (*( f32 *)(void *)&__m2c_bw3);
                        } else {
                            temp_r4_2 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                            if (temp_r4_2 != NULL) {
                                *temp_r4_2 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                            }
                            temp_r4_3 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                            if (temp_r4_3 != NULL) {
                                M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                            }
                            temp_r7 = M2C_FIELD(temp_r3_4, u32 *, 8);
                            var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7 >= (u32) lbl_8_bss_34) {
                                var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_4 + var_r6)) {
                                lbl_8_bss_18 = temp_r3_4;
                                lbl_8_bss_1C += var_r6;
                            } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                                }
                                M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
                                M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_4;
                            } else {
                                M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (M2C_UNK *) *(u32 *) (lbl_8_bss_24 + (temp_r7 * 4));
                                *(u32 *) (lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (u32) temp_r3_4;
                            }
                        }
                    }
                    temp_r3_5 = M2C_FIELD(temp_r3, void ***, 0x20);
                    if (temp_r3_5 != NULL) {
                        var_f1 = M2C_FIELD(*temp_r3_5, f32 (**)(M2C_UNK), 8)(1);
                    }
                }
                M2C_FIELD(temp_r3, s32 **, 0x24) = NULL;
                M2C_FIELD(temp_r3, void ***, 0x20) = NULL;
            }
        }
    }
    if (temp_r3 != NULL) {
        temp_r3_6 = temp_r3 - 0x10;
        if ((s32) temp_r3_6 & 0xF) {
            fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, 0, 0, 0, 0, 0, 0, 0);
        } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
            fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, 0, 0, 0, 0, 0, 0, 0);
        } else if (((u32) temp_r3 < (u32) lbl_8_bss_10) || ((u32) temp_r3 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, 0, 0, 0, 0, 0, 0, 0);
        } else {
            temp_r4_4 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
            if (temp_r4_4 != NULL) {
                *temp_r4_4 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
            }
            temp_r4_5 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
            if (temp_r4_5 != NULL) {
                M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
            }
            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_6) {
                lbl_8_bss_2C = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
            }
            temp_r7_2 = M2C_FIELD(temp_r3_6, u32 *, 8);
            var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
            if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
            }
            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_6 + var_r6_2)) {
                lbl_8_bss_18 = temp_r3_6;
                lbl_8_bss_1C += var_r6_2;
            } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
                }
                M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = NULL;
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_28;
                lbl_8_bss_28 = temp_r3_6;
            } else {
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = (M2C_UNK *) *(u32 *) (lbl_8_bss_24 + (temp_r7_2 * 4));
                *(u32 *) (lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = (u32) temp_r3_6;
            }
        }
    }
    M2C_FIELD(self, s32 *, 0) = (s32) (M2C_FIELD(self, s32 *, 0) - 1);
}
