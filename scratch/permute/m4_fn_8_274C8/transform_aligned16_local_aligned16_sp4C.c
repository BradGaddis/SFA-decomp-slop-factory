#include "types.h"
extern u32 sp44;
extern u32 sp40;
extern u32 sp3C;

extern f32 fn_8_27C08();            /* extern */
extern M2C_UNK fn_8_39790();     /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u8 *lbl_8_bss_24;
extern u8 *lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_274C8(u8 *arg0) {
    s32 sp54;
    s32 sp50;
    s32 __attribute__((aligned(16))) sp4C;
    s32 sp48;
    s32 sp38;
    s32 *sp34;
    u8 **sp30;
    s32 *sp2C;
    u8 **sp28;
    s32 *sp24;
    u8 **sp20;
    u8 *sp1C;
    M2C_UNK sp18;
    u8 *sp14;
    M2C_UNK sp10;
    u8 *spC;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    s32 *temp_r4;
    s32 *temp_r4_2;
    s32 *temp_r4_3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r30;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u8 **temp_r4_4;
    u8 **temp_r4_6;
    u8 **temp_r4_8;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r4_5;
    u8 *temp_r4_7;
    u8 *temp_r4_9;
    s32 phi_r6;
    f32 phi_f1;
    s32 phi_r6_2;
    f32 phi_f1_2;
    s32 phi_r6_3;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    temp_r3 = M2C_FIELD(arg0, u8 **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, s32 **, 0xC);
    sp34 = temp_r4;
    sp30 = M2C_FIELD(temp_r3, u8 ***, 8);
    if (temp_r4 != 0) {
        *temp_r4 += 1;
    }
    sp1C = M2C_FIELD(arg0, u8 **, 0x138);
    fn_8_39790(&sp18, arg0 + 0x134, &sp1C);
    temp_r3_2 = M2C_FIELD(arg0, u8 **, 0x138);
    temp_r4_2 = M2C_FIELD(temp_r3_2, s32 **, 0xC);
    sp2C = temp_r4_2;
    sp28 = M2C_FIELD(temp_r3_2, u8 ***, 8);
    if (temp_r4_2 != 0) {
        *temp_r4_2 += 1;
    }
    sp14 = M2C_FIELD(arg0, u8 **, 0x138);
    fn_8_39790(&sp10, arg0 + 0x134, &sp14);
    temp_r3_3 = M2C_FIELD(arg0, u8 **, 0x138);
    temp_r4_3 = M2C_FIELD(temp_r3_3, s32 **, 0xC);
    sp24 = temp_r4_3;
    sp20 = M2C_FIELD(temp_r3_3, u8 ***, 8);
    if (temp_r4_3 != 0) {
        *temp_r4_3 += 1;
    }
    spC = M2C_FIELD(arg0, u8 **, 0x138);
    fn_8_39790(&sp8, arg0 + 0x134, &spC);
    M2C_FIELD(*sp28, M2C_UNK (*)(s32 *, u8 **, u8 *), 0x54)(&sp38, sp28, arg0);
    sp48 = sp38;
    sp4C = sp3C;
    sp50 = sp40;
    sp54 = sp44;
    temp_r30 = M2C_FIELD(*sp30, s32 (*)(u8 **, s32, s32, s32), 0x60)(sp30, sp40, sp3C, sp38);
    temp_f1 = fn_8_27C08(arg0, M2C_FIELD(*sp20, s32 (*)(u8 **), 0x28)(sp20), &sp48, temp_r30);
    phi_f1 = temp_f1;
    phi_f1_2 = temp_f1;
    if (sp24 != 0) {
        temp_r0 = *sp24 - 1;
        *sp24 = temp_r0;
        if (temp_r0 == 0) {
            if (sp24 != 0) {
                temp_r3_4 = (unsigned char *)(sp24 - 0x10);
                if ((s32) temp_r3_4 & 0xF) {
                    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1));
                    temp_f1_2 = (*( f32 *)(u8 *)&__m2c_bw1);
                    phi_f1 = temp_f1_2;
                    phi_f1_2 = temp_f1_2;
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1));
                    temp_f1_3 = (*( f32 *)(u8 *)&__m2c_bw2);
                    phi_f1 = temp_f1_3;
                    phi_f1_2 = temp_f1_3;
                } else if (((u32)(sp24) < (u32) lbl_8_bss_10) || ((u32)(sp24) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1));
                    temp_f1_4 = (*( f32 *)(u8 *)&__m2c_bw3);
                    phi_f1 = temp_f1_4;
                    phi_f1_2 = temp_f1_4;
                } else {
                    temp_r4_4 = M2C_FIELD(temp_r3_4, u8 ***, 4);
                    if (temp_r4_4 != 0) {
                        *temp_r4_4 = M2C_FIELD(temp_r3_4, u8 **, 0);
                    }
                    temp_r4_5 = M2C_FIELD(temp_r3_4, u8 **, 0);
                    if (temp_r4_5 != 0) {
                        M2C_FIELD(temp_r4_5, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_4, u8 ***, 4);
                    }
                    if ((u8 *) lbl_8_bss_2C == temp_r3_4) {
                        lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_4, u8 **, 0));
                    }
                    temp_r7 = M2C_FIELD(temp_r3_4, u32 *, 8);
                    phi_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        phi_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u8 *) lbl_8_bss_18 == (u8 *) (temp_r3_4 + phi_r6)) {
                        lbl_8_bss_18 = (unsigned int)(temp_r3_4);
                        lbl_8_bss_1C += phi_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((u8 *) lbl_8_bss_28 != 0) {
                            M2C_FIELD(lbl_8_bss_28, u8 **, 4) = temp_r3_4;
                        }
                        M2C_FIELD(temp_r3_4, u8 ***, 4) = 0;
                        M2C_FIELD(temp_r3_4, u8 **, 0) = (u8 *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_4;
                    } else {
                        M2C_FIELD(temp_r3_4, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char)(temp_r3_4);
                    }
                }
            }
            if (sp20 != 0) {
                temp_f1_5 = M2C_FIELD(*sp20, f32 (*)(M2C_UNK), 8)(1);
                phi_f1 = temp_f1_5;
                phi_f1_2 = temp_f1_5;
            }
        }
        sp24 = 0;
        sp20 = 0;
    }
    if (sp2C != 0) {
        temp_r0_2 = *sp2C - 1;
        *sp2C = temp_r0_2;
        if (temp_r0_2 == 0) {
            if (sp2C != 0) {
                temp_r3_5 = (unsigned char *)(sp2C - 0x10);
                if ((s32) temp_r3_5 & 0xF) {
                    __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1));
                    phi_f1_2 = (*( f32 *)(u8 *)&__m2c_bw4);
                } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                    __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1));
                    phi_f1_2 = (*( f32 *)(u8 *)&__m2c_bw5);
                } else if (((u32)(sp2C) < (u32) lbl_8_bss_10) || ((u32)(sp2C) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1));
                    phi_f1_2 = (*( f32 *)(u8 *)&__m2c_bw6);
                } else {
                    temp_r4_6 = M2C_FIELD(temp_r3_5, u8 ***, 4);
                    if (temp_r4_6 != 0) {
                        *temp_r4_6 = M2C_FIELD(temp_r3_5, u8 **, 0);
                    }
                    temp_r4_7 = M2C_FIELD(temp_r3_5, u8 **, 0);
                    if (temp_r4_7 != 0) {
                        M2C_FIELD(temp_r4_7, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_5, u8 ***, 4);
                    }
                    if ((u8 *) lbl_8_bss_2C == temp_r3_5) {
                        lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_5, u8 **, 0));
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_5, u32 *, 8);
                    phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u8 *) lbl_8_bss_18 == (u8 *) (temp_r3_5 + phi_r6_2)) {
                        lbl_8_bss_18 = (unsigned int)(temp_r3_5);
                        lbl_8_bss_1C += phi_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((u8 *) lbl_8_bss_28 != 0) {
                            M2C_FIELD(lbl_8_bss_28, u8 **, 4) = temp_r3_5;
                        }
                        M2C_FIELD(temp_r3_5, u8 ***, 4) = 0;
                        M2C_FIELD(temp_r3_5, u8 **, 0) = (u8 *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_5;
                    } else {
                        M2C_FIELD(temp_r3_5, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = (unsigned char)(temp_r3_5);
                    }
                }
            }
            if (sp28 != 0) {
                phi_f1_2 = M2C_FIELD(*sp28, f32 (*)(M2C_UNK), 8)(1);
            }
        }
        sp2C = 0;
        sp28 = 0;
    }
    if (sp34 != 0) {
        temp_r0_3 = *sp34 - 1;
        *sp34 = temp_r0_3;
        if (temp_r0_3 == 0) {
            if (sp34 != 0) {
                temp_r3_6 = (unsigned char *)(sp34 - 0x10);
                if ((s32) temp_r3_6 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1_2);
                } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1_2);
                } else if (((u32)(sp34) < (u32) lbl_8_bss_10) || ((u32)(sp34) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1_2);
                } else {
                    temp_r4_8 = M2C_FIELD(temp_r3_6, u8 ***, 4);
                    if (temp_r4_8 != 0) {
                        *temp_r4_8 = M2C_FIELD(temp_r3_6, u8 **, 0);
                    }
                    temp_r4_9 = M2C_FIELD(temp_r3_6, u8 **, 0);
                    if (temp_r4_9 != 0) {
                        M2C_FIELD(temp_r4_9, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_6, u8 ***, 4);
                    }
                    if ((u8 *) lbl_8_bss_2C == temp_r3_6) {
                        lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_6, u8 **, 0));
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_6, u32 *, 8);
                    phi_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        phi_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u8 *) lbl_8_bss_18 == (u8 *) (temp_r3_6 + phi_r6_3)) {
                        lbl_8_bss_18 = (unsigned int)(temp_r3_6);
                        lbl_8_bss_1C += phi_r6_3;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((u8 *) lbl_8_bss_28 != 0) {
                            M2C_FIELD(lbl_8_bss_28, u8 **, 4) = temp_r3_6;
                        }
                        M2C_FIELD(temp_r3_6, u8 ***, 4) = 0;
                        M2C_FIELD(temp_r3_6, u8 **, 0) = (u8 *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_6;
                    } else {
                        M2C_FIELD(temp_r3_6, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = (unsigned char)(temp_r3_6);
                    }
                }
            }
            if (sp30 != 0) {
                M2C_FIELD(*sp30, M2C_UNK (*)(M2C_UNK), 8)(1);
            }
        }
        sp34 = 0;
        sp30 = 0;
    }
}
