#include "types.h"

extern M2C_UNK fn_8_39790();     /* extern */
extern M2C_UNK fn_8_39BB0();             /* extern */
extern M2C_UNK fn_8_3B644();     /* extern */
extern M2C_UNK fn_8_3B768(); /* extern */
extern M2C_UNK fn_8_4131C(); /* extern */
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

void fn_8_D93C(u8 *arg0) {
    M2C_UNK sp30;
    s32 *sp2C;
    void **sp28;
    s32 *sp24;
    void **sp20;
    void *sp1C;
    M2C_UNK sp18;
    s32 sp14;
    M2C_UNK sp10;
    s8 spD;
    s8 spC;
    M2C_UNK sp8;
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
    s32 phi_r6_2;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, s32 **, 0xC);
    sp2C = temp_r4;
    sp28 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    sp1C = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp18, arg0 + 0x134, &sp1C);
    spC = M2C_FIELD(*sp28, s8 (**)(void **), 0x60)(sp28);
    spD = 0;
    /* add `extern f32 fn_8_4AB4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_8_4AB4(0x28);
    phi_r29 = 0;
    if (temp_r3_2 != NULL) {
        fn_8_3B644(&sp30, &spC, &sp8);
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_2, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1D68;
        M2C_FIELD(temp_r3_2, s8 *, 8) = 1;
        M2C_FIELD(temp_r3_2, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x10) = -1;
        M2C_FIELD(temp_r3_2, s32 *, 0x14) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
        fn_8_3B768(temp_r3_2 + 0x1C, &sp30, 1, &lbl_8_data_1D68, 0);
        phi_r29 = 1;
    }
    fn_8_7634(&sp20, temp_r3_2);
    sp14 = (int) (arg0 + 0x138);
    fn_8_4131C(&sp10, arg0 + 0x134, &sp14, &sp20);
    if (sp24 != NULL) {
        temp_r0 = *sp24 - 1;
        *sp24 = temp_r0;
        if (temp_r0 == 0) {
            if (sp24 != NULL) {
                temp_r3_3 = (unsigned char *) (sp24 - 0x10);
                if ((s32) temp_r3_3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304);
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330);
                } else if (((unsigned int) (u32) sp24 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364);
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
            if (sp20 != NULL) {
                M2C_FIELD(*sp20, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp24 = NULL;
        sp20 = NULL;
    }
    if (phi_r29 != 0) {
        fn_8_39BB0(&sp30, -1);
    }
    if (sp2C != NULL) {
        temp_r0_2 = *sp2C - 1;
        *sp2C = temp_r0_2;
        if (temp_r0_2 == 0) {
            if (sp2C != NULL) {
                temp_r3_4 = (unsigned char *) (sp2C - 0x10);
                if ((s32) temp_r3_4 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304);
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330);
                } else if (((unsigned int) (u32) sp2C < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364);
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
            if (sp28 != NULL) {
                M2C_FIELD(*sp28, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp2C = NULL;
        sp28 = NULL;
    }
}
