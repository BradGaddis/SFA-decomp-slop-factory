#include "types.h"

extern M2C_UNK fn_800C25B8();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_bss_2D4;
__declspec(section ".data") extern M2C_UNK lbl_12_data_D68;
__declspec(section ".data") extern f32 lbl_12_rodata_D7C;
__declspec(section ".data") extern f32 lbl_12_rodata_D9C;
__declspec(section ".data") extern f32 lbl_12_rodata_DA0;
__declspec(section ".data") extern f32 lbl_12_rodata_DA4;
__declspec(section ".data") extern f32 lbl_12_rodata_DA8;
__declspec(section ".data") extern f32 lbl_12_rodata_DAC;
__declspec(section ".data") extern f32 lbl_12_rodata_DB0;
__declspec(section ".data") extern f32 lbl_12_rodata_DB4;
__declspec(section ".data") extern f32 lbl_12_rodata_DB8;
__declspec(section ".data") extern f32 lbl_12_rodata_DBC;
__declspec(section ".data") extern f32 lbl_12_rodata_DC0;
__declspec(section ".data") extern f32 lbl_12_rodata_DC4;
__declspec(section ".data") extern f32 lbl_12_rodata_DC8;
__declspec(section ".data") extern f32 lbl_12_rodata_DCC;
__declspec(section ".data") extern f32 lbl_12_rodata_DD0;
__declspec(section ".data") extern f32 lbl_12_rodata_DD4;
extern M2C_UNK lbl_802A2D20;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AF8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;

void fn_12_2028C(u8 *arg0, f32 farg3, f32 farg4) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f6;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r29;
    s16 temp_r5_2;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    void *temp_r4_2;
    u8 *temp_r5;
    f32 phi_f4;
    f32 phi_f4_2;
    f32 phi_f0;
    f32 phi_f5;
    f32 phi_f5_2;
    f32 phi_f4_3;
    f32 phi_f0_2;
    f32 phi_f5_3;
    s16 phi_r29;
    s32 phi_r0;
    s32 phi_r0_2;
    s32 phi_r0_3;
    s32 phi_r0_4;
    s32 phi_r0_5;
    s32 phi_r0_6;
    f32 phi_f30;
    s32 phi_r3;
    s32 phi_r3_2;

    u32 saved_reg_f30;
    phi_f4 = farg3;
    phi_f5 = farg4;
    phi_f30 = saved_reg_f30;
    if ((void *) M2C_FIELD(arg0, void **, 0xBC) != NULL) {
        temp_r0 = M2C_FIELD(arg0, s16 *, 0xB2);
        temp_f31 = lbl_80385B00 * lbl_80385B00;
        if (temp_r0 != 2) {
            if (temp_r0 < 2) {
                if (temp_r0 < 0) {

                } else {
                    M2C_FIELD(arg0, f32 *, 0x44) = (f32) (lbl_12_rodata_D9C * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0xAC)));
                    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (lbl_12_rodata_DA0 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0xAC) >> 2));
                    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) ((lbl_12_rodata_DA0 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0xAC) >> 1)) + lbl_12_rodata_DA4);
                    temp_f0 = M2C_FIELD(arg0, f32 *, 0x48) - M2C_FIELD(arg0, f32 *, 0x54);
                    temp_f4 = M2C_FIELD(arg0, f32 *, 0x44) - M2C_FIELD(arg0, f32 *, 0x50);
                    temp_f5 = M2C_FIELD(arg0, f32 *, 0x4C) - M2C_FIELD(arg0, f32 *, 0x58);
                    phi_f4 = temp_f4;
                    phi_f5 = temp_f5;
                    phi_f30 = (temp_f5 * temp_f5) + ((temp_f4 * temp_f4) + (temp_f0 * temp_f0));
                }
            } else if (temp_r0 < 4) {
                temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x3C) - M2C_FIELD(arg0, f32 *, 0x54);
                temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x38) - M2C_FIELD(arg0, f32 *, 0x50);
                temp_f5_2 = M2C_FIELD(arg0, f32 *, 0x40) - M2C_FIELD(arg0, f32 *, 0x58);
                phi_f4 = temp_f4_2;
                phi_f5 = temp_f5_2;
                phi_f30 = (temp_f5_2 * temp_f5_2) + ((temp_f4_2 * temp_f4_2) + (temp_f0_2 * temp_f0_2));
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) M2C_FIELD(&lbl_12_bss_2D4, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x48) = (f32) M2C_FIELD(&lbl_12_bss_2D4, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) lbl_12_rodata_DA8;
            temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x48) - M2C_FIELD(arg0, f32 *, 0x54);
            temp_f4_3 = M2C_FIELD(arg0, f32 *, 0x44) - M2C_FIELD(arg0, f32 *, 0x50);
            temp_f5_3 = M2C_FIELD(arg0, f32 *, 0x4C) - M2C_FIELD(arg0, f32 *, 0x58);
            phi_f4 = temp_f4_3;
            phi_f5 = temp_f5_3;
            phi_f30 = (temp_f5_3 * temp_f5_3) + ((temp_f4_3 * temp_f4_3) + (temp_f0_3 * temp_f0_3));
        }
        temp_f5_4 = phi_f5 * lbl_12_rodata_DB0;
        temp_f4_4 = phi_f4 * lbl_12_rodata_DAC;
        temp_f0_4 = ((s32)0) * lbl_12_rodata_DAC;
        phi_f4_2 = temp_f4_4;
        phi_f0 = temp_f0_4;
        phi_f5_2 = temp_f5_4;
        phi_f4_3 = temp_f4_4;
        phi_f0_2 = temp_f0_4;
        phi_f5_3 = temp_f5_4;
        if (temp_f4_4 < lbl_12_rodata_DB4) {
            phi_f4_2 = lbl_12_rodata_DB4;
            phi_f4_3 = lbl_12_rodata_DB4;
        }
        if (phi_f4_2 > lbl_12_rodata_DB8) {
            phi_f4_3 = lbl_12_rodata_DB8;
        }
        if (temp_f0_4 < lbl_12_rodata_DB4) {
            phi_f0 = lbl_12_rodata_DB4;
            phi_f0_2 = lbl_12_rodata_DB4;
        }
        if (phi_f0 > lbl_12_rodata_DB8) {
            phi_f0_2 = lbl_12_rodata_DB8;
        }
        if (temp_f5_4 < lbl_12_rodata_DBC) {
            phi_f5_2 = lbl_12_rodata_DBC;
            phi_f5_3 = lbl_12_rodata_DBC;
        }
        if (phi_f5_2 > lbl_12_rodata_DC0) {
            phi_f5_3 = lbl_12_rodata_DC0;
        }
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (M2C_FIELD(arg0, f32 *, 0x5C) + (phi_f4_3 * temp_f31));
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(arg0, f32 *, 0x60) + (phi_f0_2 * temp_f31));
        M2C_FIELD(arg0, f32 *, 0x64) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) + (phi_f5_3 * temp_f31));
        if ((s8) M2C_FIELD(arg0, u8 *, 0xBA) != 0) {
            temp_r27 = fn_80015AFC(0) << 8;
            temp_f31_2 = lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) ((temp_f31_2 * fn_8015EFD0(temp_r27)) + M2C_FIELD(arg0, f32 *, 0x5C));
            M2C_FIELD(arg0, f32 *, 0x60) = (f32) ((temp_f31_2 * fn_8015F068(temp_r27)) + M2C_FIELD(arg0, f32 *, 0x60));
        }
        temp_f4_5 = lbl_12_rodata_DC4 * lbl_80385AF8;
        temp_f3 = M2C_FIELD(arg0, f32 *, 0x5C);
        temp_r27_2 = (s32) (lbl_12_rodata_DC8 * M2C_FIELD(arg0, f32 *, 0x60) * temp_f4_5);
        temp_r30 = (s32) (lbl_12_rodata_DCC * temp_f3 * temp_f4_5);
        temp_r29 = (s16) (lbl_12_rodata_DD0 * temp_f3 * temp_f4_5);
        phi_r29 = temp_r29;
        if ((s16) M2C_FIELD(arg0, s16 *, 0xB0) < 0xC8) {
            phi_r29 = (s16) ((lbl_12_rodata_DD4 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0xA8) * 4)) + (f32) temp_r29);
        }
        temp_f6 = lbl_12_rodata_D7C * lbl_80385B00;
        M2C_FIELD(arg0, s16 *, 0x6E) = (s16) (((f32) (s16) (temp_r27_2 - M2C_FIELD(arg0, s16 *, 0x68)) * temp_f6) + (f32) M2C_FIELD(arg0, s16 *, 0x6E));
        M2C_FIELD(arg0, s16 *, 0x70) = (s16) (((f32) (s16) (temp_r30 - M2C_FIELD(arg0, s16 *, 0x6A)) * temp_f6) + (f32) M2C_FIELD(arg0, s16 *, 0x70));
        M2C_FIELD(arg0, s16 *, 0x72) = (s16) (((f32) (s16) (phi_r29 - M2C_FIELD(arg0, s16 *, 0x6C)) * temp_f6) + (f32) M2C_FIELD(arg0, s16 *, 0x72));
        temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x5C);
        temp_f4_6 = lbl_12_rodata_DBC * lbl_80385B00;
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) ((temp_f3_2 * temp_f4_6) + temp_f3_2);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x60);
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) ((temp_f1 * temp_f4_6) + temp_f1);
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x64);
        M2C_FIELD(arg0, f32 *, 0x64) = (f32) ((temp_f1_2 * temp_f4_6) + temp_f1_2);
        temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x6E);
        temp_f3_3 = lbl_12_rodata_DBC * lbl_80385B00;
        M2C_FIELD(arg0, s16 *, 0x6E) = (s16) (((f32) temp_r0_2 * temp_f3_3) + (f32) temp_r0_2);
        temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x70);
        M2C_FIELD(arg0, s16 *, 0x70) = (s16) (((f32) temp_r0_3 * temp_f3_3) + (f32) temp_r0_3);
        temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x72);
        M2C_FIELD(arg0, s16 *, 0x72) = (s16) (((f32) temp_r0_4 * temp_f3_3) + (f32) temp_r0_4);
        M2C_FIELD(arg0, f32 *, 0x50) = (f32) (M2C_FIELD(arg0, f32 *, 0x50) + M2C_FIELD(arg0, f32 *, 0x5C));
        M2C_FIELD(arg0, f32 *, 0x54) = (f32) (M2C_FIELD(arg0, f32 *, 0x54) + M2C_FIELD(arg0, f32 *, 0x60));
        M2C_FIELD(arg0, f32 *, 0x58) = (f32) (M2C_FIELD(arg0, f32 *, 0x58) + M2C_FIELD(arg0, f32 *, 0x64));
        M2C_FIELD(arg0, s16 *, 0x68) = (s16) (M2C_FIELD(arg0, s16 *, 0x68) + M2C_FIELD(arg0, s16 *, 0x6E));
        M2C_FIELD(arg0, s16 *, 0x6A) = (s16) (M2C_FIELD(arg0, s16 *, 0x6A) + M2C_FIELD(arg0, s16 *, 0x70));
        M2C_FIELD(arg0, s16 *, 0x6C) = (s16) (M2C_FIELD(arg0, s16 *, 0x6C) + M2C_FIELD(arg0, s16 *, 0x72));
        fn_800139B8((s32) (arg0 + 0x74), (s32) (arg0 + 0x68), 4, (s32) (arg0 + 0x50));
        temp_r0_5 = M2C_FIELD(arg0, s16 *, 0xB2);
        if (temp_r0_5 != 2) {
            if (temp_r0_5 < 2) {
                if (temp_r0_5 != 0) {
                    if (temp_r0_5 < 0) {

                    } else {
                        if ((s16) M2C_FIELD(arg0, s16 *, 0xB0) <= 1) {
                            temp_r0_6 = M2C_FIELD(arg0, s16 *, 0xB4) - 1;
                            phi_r0 = temp_r0_6;
                            phi_r0_2 = temp_r0_6;
                            if (temp_r0_6 < 0) {
                                phi_r0 = 0;
                                phi_r0_2 = 0;
                            }
                            if (phi_r0 > 2) {
                                phi_r0_2 = 2;
                            }
                            fn_800C25B8(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0xDC + (phi_r0_2 * 2)), s16 *, 0x12));
                            M2C_FIELD(arg0, s16 *, 0xB2) = 3;
                        } else if ((s32) M2C_FIELD(arg0, s32 *, 0xA4) <= 0) {
                            temp_r0_7 = M2C_FIELD(arg0, s16 *, 0xB4) - 1;
                            phi_r0_3 = temp_r0_7;
                            phi_r0_4 = temp_r0_7;
                            if (temp_r0_7 < 0) {
                                phi_r0_3 = 0;
                                phi_r0_4 = 0;
                            }
                            if (phi_r0_3 > 2) {
                                phi_r0_4 = 2;
                            }
                            fn_800C25B8(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0xDC + (phi_r0_4 * 2)), s16 *, 0x18));
                            M2C_FIELD(arg0, s16 *, 0xB2) = 2;
                            M2C_FIELD(arg0, s32 *, 0xA4) = 0x7800;
                            M2C_FIELD(arg0, s8 *, 0xB9) = 1;
                        } else if ((s8) M2C_FIELD(arg0, u8 *, 0xB8) != 0) {
                            temp_r3 = (fn_80015AFC(0) & 1) + 1;
                            temp_r0_8 = M2C_FIELD(arg0, s16 *, 0xB4) - 1;
                            phi_r0_5 = temp_r0_8;
                            phi_r0_6 = temp_r0_8;
                            if (temp_r0_8 < 0) {
                                phi_r0_5 = 0;
                                phi_r0_6 = 0;
                            }
                            if ((phi_r0_5 > 2) != 0) {
                                phi_r0_6 = 2;
                            }
                            temp_r4 = temp_r3 * 6;
                            fn_800C25B8(*((u8 *)&lbl_12_data_D68 + 0xDC + (temp_r4 + (phi_r0_6 * 2))), temp_r4);
                        }
                        if ((s16) M2C_FIELD(arg0, s16 *, 0xB6) <= 0) {
                            temp_r5 = M2C_FIELD(arg0, void **, 0xBC);
                            fn_80028700((s32) arg0, temp_r5 + 0x70, temp_r5 + 0x60, 0x10);
                            M2C_FIELD(arg0, s16 *, 0xB6) = (s16) ((fn_80015AFC(0) * 0x10) + 0x900);
                        }
                        goto block_59;
                    }
                } else if (phi_f30 < lbl_12_rodata_DA8) {
                    M2C_FIELD(arg0, s16 *, 0xB2) = 1;
                    M2C_FIELD(arg0, s32 *, 0xA4) = 0x4B000;
                    M2C_FIELD(arg0, s8 *, 0xB9) = 0;
                    temp_r3_2 = M2C_FIELD(arg0, s16 *, 0xB4) - 1;
                    phi_r3 = temp_r3_2;
                    phi_r3_2 = temp_r3_2;
                    if (temp_r3_2 < 0) {
                        phi_r3 = 0;
                        phi_r3_2 = 0;
                    }
                    if (phi_r3 > 2) {
                        phi_r3_2 = 2;
                    }
                    fn_800C25B8(*((u8 *)&lbl_12_data_D68 + 0xDC + (phi_r3_2 * 2)));
                }
                goto block_63;
            }
            if (temp_r0_5 < 4) {
                if (phi_f30 < lbl_12_rodata_DA8) {
                    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                    return;
                }
                goto block_63;
            }
            goto block_63;
        }
block_59:
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA4) <= 0) {
            M2C_FIELD(arg0, s16 *, 0xB2) = 3;
            fn_8005E564((s32) arg0, arg0 + 0x50, (s32) (s8) *((u8 *)&lbl_12_data_D68 + 0x354 + (M2C_FIELD(arg0, s16 *, 0xB4) & 3)));
        }
block_63:
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xBC), f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x50);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xBC), f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x54);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xBC), f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x58);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xBC), s32 *, 0x90) = (s32) M2C_FIELD(arg0, s16 *, 0x68);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xBC), s32 *, 0x94) = (s32) M2C_FIELD(arg0, s16 *, 0x6A);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xBC), s32 *, 0x98) = (s32) M2C_FIELD(arg0, s16 *, 0x6C);
        fn_80014E84((u32) (M2C_FIELD(arg0, u8 **, 0xBC) + 0x40), (u32) (arg0 + 0x68), 4U, (u32) (arg0 + 0x50));
        fn_8010B150(arg0 + 0x50, (s32) (s8) *((u8 *)&lbl_12_data_D68 + 0x34C + M2C_FIELD(arg0, s16 *, 0xB4)));
        temp_r5_2 = M2C_FIELD(arg0, s16 *, 0xB0);
        temp_r4_2 = &lbl_802A2D20 + (M2C_FIELD(arg0, s16 *, 0xB4) * 0x10) + 0x24;
        if (temp_r5_2 <= 1) {
            M2C_FIELD(temp_r4_2, s16 *, 4) = 0;
            M2C_FIELD(temp_r4_2, s8 *, 1) = 1;
        } else {
            M2C_FIELD(temp_r4_2, s16 *, 4) = temp_r5_2;
        }
        M2C_FIELD(arg0, s32 *, 0xA4) = (s32) (M2C_FIELD(arg0, s32 *, 0xA4) - lbl_80385AFC);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA4) <= 0) {
            M2C_FIELD(arg0, s32 *, 0xA4) = 0;
        }
        M2C_FIELD(arg0, s16 *, 0xB6) = (s16) (M2C_FIELD(arg0, s16 *, 0xB6) - lbl_80385AFC);
        if ((s16) M2C_FIELD(arg0, s16 *, 0xB6) <= 0) {
            M2C_FIELD(arg0, s16 *, 0xB6) = 0;
        }
        M2C_FIELD(arg0, s32 *, 0xA8) = (s32) (M2C_FIELD(arg0, s32 *, 0xA8) + lbl_80385AFC);
        M2C_FIELD(arg0, s32 *, 0xAC) = (s32) (M2C_FIELD(arg0, s32 *, 0xAC) + lbl_80385AFC);
        M2C_FIELD(arg0, u8 *, 0xB8) = 0U;
        M2C_FIELD(arg0, u8 *, 0xBA) = 0U;
    }
}
