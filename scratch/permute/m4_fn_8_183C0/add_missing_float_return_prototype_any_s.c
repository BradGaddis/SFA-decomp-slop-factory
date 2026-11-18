#include "types.h"

extern M2C_UNK fn_8_39790();     /* extern */
extern f32 fn_8_4131C(); /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern M2C_UNK fn_8_7634();                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 *lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_19C4;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_183C0(u8 * __restrict arg0) {
    u8 *self = arg0;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp30;
    s32 *sp2C;
    void **sp28;
    s32 *sp24;
    void **sp20;
    s32 *sp1C;
    void **sp18;
    void *sp14;
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_ret;
    s32 *temp_r4;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r3_2;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    void **temp_r3_4;
    void **temp_r4_2;
    void **temp_r4_3;
    void **temp_r4_5;
    void **temp_r4_7;
    void *temp_r3;
    u8 *temp_r3_3;
    void *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    void *temp_r4_4;
    void *temp_r4_6;
    void *temp_r4_8;
    s32 phi_r6;
    s32 phi_r6_2;
    f32 phi_f1;
    s32 phi_r6_3;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    u8 *sp3C;
    u8 *sp38;
    u8 *sp34;
    temp_r3 = M2C_FIELD(self, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, s32 **, 0xC);
    sp2C = temp_r4;
    sp28 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    sp14 = M2C_FIELD(self, void **, 0x138);
    fn_8_39790(&sp10, self + 0x134, &sp14);
    M2C_FIELD(sp28[0], M2C_UNK (**)(s32 *, void **, void *), 0x54)(&sp30, sp28, self);
    sp40 = sp30;
    sp44 = (int) (sp34);
    sp48 = (int) (sp38);
    sp4C = (int) (sp3C);
    temp_r4_2 = M2C_FIELD(self, void ***, 0x10C);
    M2C_FIELD(*temp_r4_2, M2C_UNK (**)(void ***, void **, s32 *, s32, s32), 0x38)(&sp20, temp_r4_2, &sp40, (int) sp34, sp30);
    temp_ret = M2C_FIELD(*sp20, f32 (**)(void **), 0x1C)(sp20);
    temp_f1 = temp_ret;
    temp_r3_2 = (*( s32 *)(void *)&(temp_ret));
    if (sp24 != NULL) {
        temp_r0 = *sp24 - 1;
        *sp24 = temp_r0;
        if (temp_r0 == 0) {
            if (sp24 != NULL) {
                temp_r3_3 = (unsigned char *) (sp24 - 0x10);
                if ((s32) temp_r3_3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1);
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1);
                } else if (((unsigned int) (u32) sp24 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1);
                } else {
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
                    temp_r7 = M2C_FIELD(temp_r3_3, u32 *, 8);
                    phi_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        phi_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_3 + phi_r6)) {
                        lbl_8_bss_18 = temp_r3_3;
                        lbl_8_bss_1C += phi_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
                        }
                        M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_3;
                    } else {
                        M2C_FIELD(temp_r3_3, void **, 0) = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
                        *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3_3, u32 *, 8) * 4)) = (unsigned char) (temp_r3_3);
                    }
                }
            }
            if (sp20 != NULL) {
                M2C_FIELD(*sp20, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp24 = NULL;
        sp20 = NULL;
    }
    temp_r3_4 = M2C_FIELD(self, void ***, 0x10C);
    M2C_FIELD(*temp_r3_4, M2C_UNK (**)(void **, s32 *), 0x44)(temp_r3_4, &sp40);
    temp_r3_5 = fn_8_4AB4(0xC);
    if (temp_r3_5 != NULL) {
        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_5, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_19C4;
        M2C_FIELD(temp_r3_5, s8 *, 8) = (s8) ((u32) ((3 - temp_r3_2) | (temp_r3_2 - 3)) >> 0x1FU);
    }
    fn_8_7634(&sp18, temp_r3_5);
    spC = (int) (self + 0x138);
    /* add `extern f32 fn_8_4131C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1_2 = fn_8_4131C(&sp8, self + 0x134, &spC, &sp18);
    phi_f1 = temp_f1_2;
    if (sp1C != NULL) {
        temp_r0_2 = *sp1C - 1;
        *sp1C = temp_r0_2;
        if (temp_r0_2 == 0) {
            if (sp1C != NULL) {
                temp_r3_6 = (unsigned char *) (sp1C - 0x10);
                if ((s32) temp_r3_6 & 0xF) {
                    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw1);
                } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw2);
                } else if (((unsigned int) (u32) sp1C < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp1C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw3);
                } else {
                    temp_r4_5 = M2C_FIELD(temp_r3_6, void ***, 4);
                    if (temp_r4_5 != NULL) {
                        *temp_r4_5 = M2C_FIELD(temp_r3_6, void **, 0);
                    }
                    temp_r4_6 = M2C_FIELD(temp_r3_6, void **, 0);
                    if (temp_r4_6 != NULL) {
                        M2C_FIELD(temp_r4_6, void ***, 4) = (void **) M2C_FIELD(temp_r3_6, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_6) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_6, void **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_6, u32 *, 8);
                    phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_6 + phi_r6_2)) {
                        lbl_8_bss_18 = temp_r3_6;
                        lbl_8_bss_1C += phi_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_6;
                        }
                        M2C_FIELD(temp_r3_6, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_6, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_6;
                    } else {
                        M2C_FIELD(temp_r3_6, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = (unsigned char) (temp_r3_6);
                    }
                }
            }
            if (sp18 != NULL) {
                phi_f1 = M2C_FIELD(*sp18, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp1C = NULL;
        sp18 = NULL;
    }
    if (sp2C != NULL) {
        temp_r0_3 = *sp2C - 1;
        *sp2C = temp_r0_3;
        if (temp_r0_3 == 0) {
            if (sp2C != NULL) {
                temp_r3_7 = (unsigned char *) (sp2C - 0x10);
                if ((s32) temp_r3_7 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1);
                } else if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1);
                } else if (((unsigned int) (u32) sp2C < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1);
                } else {
                    temp_r4_7 = M2C_FIELD(temp_r3_7, void ***, 4);
                    if (temp_r4_7 != NULL) {
                        *temp_r4_7 = M2C_FIELD(temp_r3_7, void **, 0);
                    }
                    temp_r4_8 = M2C_FIELD(temp_r3_7, void **, 0);
                    if (temp_r4_8 != NULL) {
                        M2C_FIELD(temp_r4_8, void ***, 4) = (void **) M2C_FIELD(temp_r3_7, void ***, 4);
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
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = (unsigned char) (temp_r3_7);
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
}
