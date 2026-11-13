#include "types.h"

M2C_UNK fn_8_3A7D0(s32 *);                          /* extern */
f32 fn_8_4CC84(void *, void *, M2C_UNK, M2C_UNK, u32 *); /* extern */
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
void *fn_8_3A2C0(u8 *arg0, u32 *arg1) {
    s32 *sp38;
    void **sp34;
    s32 sp24;
    s32 *sp20;
    void **sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    f32 temp_f1;
    f32 temp_ret;
    s32 temp_r0;
    s32 temp_r0_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r4;
    void **temp_r4_3;
    u8 *temp_r3;
    u8 *temp_r3_2;
    void *temp_r4_2;
    void *temp_r4_4;
    void *phi_r5;
    u8 *phi_r4;
    void *phi_r31;
    M2C_UNK phi_r29;
    M2C_UNK phi_r28;
    s32 phi_r6;
    f32 phi_f1;
    s32 phi_r6_2;

    u8 *sp30;
    u8 *sp2C;
    u8 *sp28;
    phi_r5 = M2C_FIELD(arg0, void **, 4);
    phi_r4 = NULL;
    phi_r31 = arg0 + 4;
    phi_r29 = 1;
    phi_r28 = 1;
loop_4:
    if (phi_r5 != NULL) {
        phi_r31 = phi_r5;
        if ((u32) *arg1 < (u32) M2C_FIELD(phi_r5, u32 *, 0xC)) {
            phi_r5 = M2C_FIELD(phi_r5, void **, 0);
            phi_r29 = 1;
        } else {
            phi_r5 = M2C_FIELD(phi_r5, void **, 4);
            phi_r4 = phi_r5;
            phi_r29 = 0;
            phi_r28 = 0;
        }
        goto loop_4;
    }
    if ((phi_r4 == NULL) || ((u32) M2C_FIELD(phi_r4, u32 *, 0xC) < (u32) *arg1)) {
        fn_8_3A7D0(&sp24);
        sp8 = *arg1;
        spC = sp24;
        sp10 = (int) (sp28);
        sp14 = (int) (sp2C);
        sp18 = (int) (sp30);
        sp1C = sp34;
        sp20 = sp38;
        if (sp38 != NULL) {
            *sp38 += 1;
        }
        temp_ret = fn_8_4CC84(arg0, phi_r31, phi_r29, phi_r28, &sp8);
        *((s32 *) &temp_f1) = temp_ret;
        phi_f1 = temp_f1;
        if ((&spC != NULL) && ((&spC + 0x10) != NULL) && (sp20 != NULL)) {
            temp_r0 = *sp20 - 1;
            *sp20 = temp_r0;
            if (temp_r0 == 0) {
                if (sp20 != NULL) {
                    temp_r3 = (unsigned char *) (sp20 - 0x10);
                    if ((s32) temp_r3 & 0xF) {
                        __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw1);
                    } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                        __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw2);
                    } else if (((unsigned int) (u32) sp20 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) sp20 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw3);
                    } else {
                        temp_r4 = M2C_FIELD(temp_r3, void ***, 4);
                        if (temp_r4 != NULL) {
                            *temp_r4 = M2C_FIELD(temp_r3, void **, 0);
                        }
                        temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
                        if (temp_r4_2 != NULL) {
                            M2C_FIELD(temp_r4_2, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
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
                if (sp1C != NULL) {
                    phi_f1 = M2C_FIELD(*sp1C, f32 (**)(M2C_UNK), 8)(1);
                }
            }
            sp20 = NULL;
            sp1C = NULL;
        }
        if ((&sp34 != NULL) && (sp38 != NULL)) {
            temp_r0_2 = *sp38 - 1;
            *sp38 = temp_r0_2;
            if (temp_r0_2 == 0) {
                if (sp38 != NULL) {
                    temp_r3_2 = (unsigned char *) (sp38 - 0x10);
                    if ((s32) temp_r3_2 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else if (((unsigned int) (u32) sp38 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) sp38 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else {
                        temp_r4_3 = M2C_FIELD(temp_r3_2, void ***, 4);
                        if (temp_r4_3 != NULL) {
                            *temp_r4_3 = M2C_FIELD(temp_r3_2, void **, 0);
                        }
                        temp_r4_4 = M2C_FIELD(temp_r3_2, void **, 0);
                        if (temp_r4_4 != NULL) {
                            M2C_FIELD(temp_r4_4, void ***, 4) = (void **) M2C_FIELD(temp_r3_2, void ***, 4);
                        }
                        if ((void *) lbl_8_bss_2C == temp_r3_2) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_2, void **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
                        phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((void *) lbl_8_bss_18 == (void *) (temp_r3_2 + phi_r6_2)) {
                            lbl_8_bss_18 = temp_r3_2;
                            lbl_8_bss_1C += phi_r6_2;
                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((void *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_2;
                            }
                            M2C_FIELD(temp_r3_2, void ***, 4) = NULL;
                            M2C_FIELD(temp_r3_2, void **, 0) = (void *) lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_2;
                        } else {
                            M2C_FIELD(temp_r3_2, void **, 0) = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7_2 * 4), M2C_UNK *, 0);
                            *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3_2, u32 *, 8) * 4)) = (unsigned char) (temp_r3_2);
                        }
                    }
                }
                if (sp34 != NULL) {
                    M2C_FIELD(*sp34, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            sp38 = NULL;
            sp34 = NULL;
        }
        return (void *) ((*( s32 *)(void *)&(temp_ret)) + 0xC);
    }
    return phi_r4 + 0xC;
}
