#include "types.h"

extern M2C_UNK fn_8_2710C();            /* extern */
extern M2C_UNK fn_8_27174();        /* extern */
extern M2C_UNK fn_8_271E0();                     /* extern */
extern M2C_UNK fn_8_39790();     /* extern */
extern f32 fn_8_39BB0();                     /* extern */
extern s32 fn_8_3A2C0();                    /* extern */
extern M2C_UNK fn_8_3B484(); /* extern */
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
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_4F8;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_644;

void fn_8_26B4C(u8 *arg0) {
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp44;
    s32 sp38;
    s32 sp2C;
    s32 *sp28;
    void **sp24;
    s32 *sp20;
    void **sp1C;
    void *sp18;
    void *sp14;
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 *temp_r4;
    s32 temp_r0;
    s32 temp_r0_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r4_2;
    void **temp_r4_4;
    void *temp_r28;
    void *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    void *temp_r4_3;
    void *temp_r4_5;
    void *phi_r28;
    M2C_UNK *phi_r4;
    s32 phi_r6;
    s32 phi_r6_2;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, s32 **, 0xC);
    sp28 = temp_r4;
    sp24 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    sp14 = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp10, arg0 + 0x134, &sp14);
    sp54 = 0;
    sp50 = 0;
    sp58 = 0;
    sp54 = 0;
    phi_r28 = M2C_FIELD(*sp24, void *(**)(void **), 0x28)(sp24);
loop_6:
    if (phi_r28 != NULL) {
        sp18 = phi_r28;
        temp_r28 = M2C_FIELD(phi_r28, void **, 0x14);
        fn_8_271E0(&sp44, fn_8_3A2C0(arg0 + 0x150, &sp18) + 4);
        phi_r28 = temp_r28;
        phi_r4 = &lbl_8_rodata_644;
        if (temp_r28 == NULL) {
            phi_r4 = &lbl_8_rodata_4F8;
        }
        fn_8_27174(&sp38, phi_r4, &sp44);
        fn_8_2710C(&sp2C, &sp38, &sp50);
        fn_8_3B484(&sp50, &sp2C, 0, -1);
        fn_8_39BB0(&sp2C, -1);
        fn_8_39BB0(&sp38, -1);
        fn_8_39BB0(&sp44, -1);
        goto loop_6;
    }
    temp_r3_2 = fn_8_4AB4(0x28);
    if (temp_r3_2 != NULL) {
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_2, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1D68;
        M2C_FIELD(temp_r3_2, s8 *, 8) = 1;
        M2C_FIELD(temp_r3_2, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x10) = -1;
        M2C_FIELD(temp_r3_2, s32 *, 0x14) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
        fn_8_3B768(temp_r3_2 + 0x1C, &sp50, 1, &lbl_8_data_1D68, 0, temp_r3_2);
    }
    fn_8_7634(&sp1C, temp_r3_2);
    spC = (int) (arg0 + 0x138);
    temp_f1 = fn_8_4131C(&sp8, arg0 + 0x134, &spC, &sp1C);
    if (sp20 != NULL) {
        temp_r0 = *sp20 - 1;
        *sp20 = temp_r0;
        if (temp_r0 == 0) {
            if (sp20 != NULL) {
                temp_r3_3 = (unsigned char *) (sp20 - 0x10);
                if ((s32) temp_r3_3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else if (((unsigned int) (u32) sp20 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp20 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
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
            if (sp1C != NULL) {
                M2C_FIELD(*sp1C, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp20 = NULL;
        *((s32 *) &sp1C) = NULL;
    }
    temp_f1_2 = fn_8_39BB0(&sp50, -1);
    if (sp28 != NULL) {
        temp_r0_2 = *sp28 - 1;
        *sp28 = temp_r0_2;
        if (temp_r0_2 == 0) {
            if (sp28 != NULL) {
                temp_r3_4 = (unsigned char *) (sp28 - 0x10);
                if ((s32) temp_r3_4 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else if (((unsigned int) (u32) sp28 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp28 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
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
            if (sp24 != NULL) {
                M2C_FIELD(*sp24, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp28 = NULL;
        sp24 = NULL;
    }
}
