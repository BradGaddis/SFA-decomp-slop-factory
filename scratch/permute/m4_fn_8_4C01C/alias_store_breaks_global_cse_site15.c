#include "types.h"

__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

    extern M2C_UNK __m2c_bw3;
    extern M2C_UNK __m2c_bw2;
    extern M2C_UNK __m2c_bw1;
    extern M2C_UNK __m2c_bw5;
    extern M2C_UNK __m2c_bw4;
    extern M2C_UNK __m2c_bw6;
void *fn_8_4C01C(void *arg0, u8 *arg1, u8 *arg2, f32 farg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    s32 *temp_r4;
    s32 *temp_r4_4;
    s32 *temp_r4_5;
    s32 *temp_r5;
    s32 *temp_r5_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r25;
    u32 temp_r31;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r3_2;
    void **temp_r3_4;
    void **temp_r4_2;
    void **temp_r4_6;
    u8 *temp_r3;
    u8 *temp_r3_3;
    void *temp_r4_3;
    void *temp_r4_7;
    u8 *phi_r27;
    u8 *phi_r26;
    f32 phi_f1;
    s32 phi_r6;
    u8 *phi_r25;
    f32 phi_f1_2;
    s32 phi_r6_2;

    phi_f1 = farg0;
    phi_f1_2 = farg0;
    if (arg1 == arg2) {
        return arg1;
    }
    temp_r31 = M2C_FIELD(arg0, s32 *, 8) + (M2C_FIELD(arg0, s32 *, 4) * 8);
    temp_r25 = (s32) (temp_r31 - (u32) arg2) / 8;
    if (temp_r25 != 0) {
        phi_r27 = arg2;
        phi_r26 = arg1;
loop_36:
        if ((u32) phi_r27 < (unsigned int) temp_r31) {
            if (phi_r26 != phi_r27) {
                temp_r4 = M2C_FIELD(phi_r26, s32 **, 4);
                if (temp_r4 != NULL) {
                    temp_r0 = *temp_r4 - 1;
                    *temp_r4 = temp_r0;
                    if (temp_r0 == 0) {
                        temp_r5 = M2C_FIELD(phi_r26, s32 **, 4);
                        if (temp_r5 != NULL) {
                            temp_r3 = (unsigned char *) (temp_r5 - 0x10);
                            if ((s32) temp_r3 & 0xF) {
                                __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                                temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
                                phi_f1 = temp_f1;
                                phi_f1_2 = temp_f1;
                            } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                                __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                                temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
                                phi_f1 = temp_f1_2;
                                phi_f1_2 = temp_f1_2;
                            } else if (((unsigned int) (u32) temp_r5 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) temp_r5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                                __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                                temp_f1_3 = (*( f32 *)(void *)&__m2c_bw3);
                                phi_f1 = temp_f1_3;
                                phi_f1_2 = temp_f1_3;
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
                                    M2C_FIELD(temp_r3, void **, 0) = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
                                    *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3, u32 *, 8) * 4)) = (unsigned char) (temp_r3);
                                }
                            }
                        }
                        temp_r3_2 = M2C_FIELD(phi_r26, void ***, 0);
                        if (temp_r3_2 != NULL) {
                            temp_f1_4 = M2C_FIELD(*temp_r3_2, f32 (**)(M2C_UNK), 8)(1);
                            phi_f1 = temp_f1_4;
                            phi_f1_2 = temp_f1_4;
                        }
                    }
                    M2C_FIELD(phi_r26, s32 **, 4) = NULL;
                    M2C_FIELD(phi_r26, void ***, 0) = NULL;
                }
                M2C_FIELD(phi_r26, void ***, 0) = (void **) M2C_FIELD(phi_r27, void ***, 0);
                M2C_FIELD(phi_r26, s32 **, 4) = (s32 *) M2C_FIELD(phi_r27, s32 **, 4);
                temp_r4_4 = M2C_FIELD(phi_r26, s32 **, 4);
                if (temp_r4_4 != NULL) {
                    *temp_r4_4 += 1;
                }
            }
            phi_r27 += 8;
            phi_r26 += 8;
            goto loop_36;
        }
    }
    phi_r25 = arg1 + (temp_r25 * 8);
loop_68:
    if ((u32) phi_r25 < (unsigned int) temp_r31) {
        if (phi_r25 != NULL) {
            temp_r4_5 = M2C_FIELD(phi_r25, s32 **, 4);
            if (temp_r4_5 != NULL) {
                temp_r0_2 = *temp_r4_5 - 1;
                *temp_r4_5 = temp_r0_2;
                if (temp_r0_2 == 0) {
                    temp_r5_2 = M2C_FIELD(phi_r25, s32 **, 4);
                    if (temp_r5_2 != NULL) {
                        temp_r3_3 = (unsigned char *) (temp_r5_2 - 0x10);
                        if ((s32) temp_r3_3 & 0xF) {
                            __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                            phi_f1_2 = (*( f32 *)(void *)&__m2c_bw4);
                        } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                            __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                            phi_f1_2 = (*( f32 *)(void *)&__m2c_bw5);
                        } else if (((unsigned int) (u32) temp_r5_2 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) temp_r5_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                            phi_f1_2 = (*( f32 *)(void *)&__m2c_bw6);
                        } else {
                            temp_r4_6 = M2C_FIELD(temp_r3_3, void ***, 4);
                            if (temp_r4_6 != NULL) {
                                *temp_r4_6 = M2C_FIELD(temp_r3_3, void **, 0);
                            }
                            temp_r4_7 = M2C_FIELD(temp_r3_3, void **, 0);
                            if (temp_r4_7 != NULL) {
                                M2C_FIELD(temp_r4_7, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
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
                                *((s32 *) &lbl_8_bss_28) = temp_r3_3;
                            } else {
                                M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = (unsigned char) (temp_r3_3);
                            }
                        }
                    }
                    temp_r3_4 = M2C_FIELD(phi_r25, void ***, 0);
                    if (temp_r3_4 != NULL) {
                        phi_f1_2 = M2C_FIELD(*temp_r3_4, f32 (**)(M2C_UNK), 8)(1);
                    }
                }
                M2C_FIELD(phi_r25, s32 **, 4) = NULL;
                M2C_FIELD(phi_r25, void ***, 0) = NULL;
            }
        }
        phi_r25 += 8;
        goto loop_68;
    }
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - ((s32) (arg2 - arg1) / 8));
    return arg1;
}
