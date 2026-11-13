#include "types.h"

extern M2C_UNK fn_8_39790();     /* extern */
extern f32 fn_8_39BB0();                 /* extern */
extern M2C_UNK fn_8_3B768(); /* extern */
extern f32 fn_8_4131C(); /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern M2C_UNK fn_8_7634();                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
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

void fn_8_1CA14(u8 *arg0) {
    M2C_UNK sp28;
    s32 *sp24;
    void **sp20;
    s32 *sp1C;
    void **sp18;
    void *sp14;
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    f32 temp_f1;
    s32 *temp_r4;
    s32 temp_r0;
    s32 temp_r0_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r4_2;
    void **temp_r4_4;
    void *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    void *temp_r4_3;
    void *temp_r4_5;
    s32 phi_r6;
    s8 phi_r29;
    f32 phi_f1;
    s32 phi_r6_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, s32 **, 0xC);
    sp24 = temp_r4;
    sp20 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    sp14 = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp10, arg0 + 0x134, &sp14);
    temp_r3_2 = fn_8_4AB4(0x28);
    phi_r29 = 0;
    if (temp_r3_2 != NULL) {
        M2C_FIELD(*sp20, M2C_UNK (**)(M2C_UNK *, void **), 0x58)(&sp28, sp20);
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_2, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1D68;
        M2C_FIELD(temp_r3_2, s8 *, 8) = 1;
        M2C_FIELD(temp_r3_2, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x10) = -1;
        M2C_FIELD(temp_r3_2, s32 *, 0x14) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
        fn_8_3B768(temp_r3_2 + 0x1C, &sp28, 1, &lbl_8_data_1D68, 0);
        phi_r29 = 1;
    }
    fn_8_7634(&sp18, temp_r3_2);
    spC = (int) (arg0 + 0x138);
    temp_f1 = fn_8_4131C(&sp8, arg0 + 0x134, &spC, &sp18);
    phi_f1 = temp_f1;
    if (sp1C != NULL) {
        temp_r0 = *sp1C - 1;
        *sp1C = temp_r0;
        if (temp_r0 == 0) {
            if (sp1C != NULL) {
                temp_r3_3 = (unsigned char *) (sp1C - 0x10);
                if ((s32) temp_r3_3 & 0xF) {
                    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw1);
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw2);
                } else if (((unsigned int) (u32) sp1C < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp1C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw3);
                } else {
                    temp_r4_2 = M2C_FIELD(temp_r3_3, void ***, 4);
                    if (temp_r4_2 != NULL) {
                        *temp_r4_2 = M2C_FIELD(temp_r3_3, void **, 0);
                    }
                    temp_r4_3 = M2C_FIELD(temp_r3_3, void **, 0);
                    if (temp_r4_3 != NULL) {
                        M2C_FIELD(temp_r4_3, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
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
            if (sp18 != NULL) {
                phi_f1 = M2C_FIELD(*sp18, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp1C = NULL;
        sp18 = NULL;
    }
    if (phi_r29 != 0) {
        phi_f1 = fn_8_39BB0(&sp28, -1);
    }
    if (sp24 != NULL) {
        temp_r0_2 = *sp24 - 1;
        *sp24 = temp_r0_2;
        if (temp_r0_2 == 0) {
            if (sp24 != NULL) {
                temp_r3_4 = (unsigned char *) (sp24 - 0x10);
                if ((s32) temp_r3_4 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else if (((unsigned int) (u32) sp24 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else {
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
                    phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_4 + phi_r6_2)) {
                        lbl_8_bss_18 = temp_r3_4;
                        lbl_8_bss_1C += phi_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_4;
                        }
                        M2C_FIELD(temp_r3_4, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_4, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_4;
                    } else {
                        M2C_FIELD(temp_r3_4, void **, 0) = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7_2 * 4), M2C_UNK *, 0);
                        *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3_4, u32 *, 8) * 4)) = (unsigned char) (temp_r3_4);
                    }
                }
            }
            if (sp20 != NULL) {
                M2C_FIELD(*sp20, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        *((s32 *) &sp24) = NULL;
        sp20 = NULL;
    }
}
