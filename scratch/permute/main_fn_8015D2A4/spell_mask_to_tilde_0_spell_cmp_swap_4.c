#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8026A928;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern const f32 lbl_8038AB50;

u32 fn_8015D2A4(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f10;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f7;
    s32 temp_r5;
    u16 temp_r4;
    f32 phi_f7;
    f32 phi_f1;

    temp_r5 = (arg0 >> 0xEU) & 3;
    temp_r4 = arg0 & ~0xFFFFC000;
    if (temp_r5 != 2) {
        if (2 > temp_r5) {
            if (temp_r5 != 0) {
                if (temp_r5 < 0) {
                    goto block_11;
                }
                phi_f1 = *((u8 *)&lbl_8026A928 + ((0x4000 - temp_r4) * 4));
            } else {
                phi_f1 = *((u8 *)&lbl_8026A928 + ((temp_r4 * 4) & 0x3FFFC));
            }
        } else if (temp_r5 < 4) {
            phi_f1 = -*((u8 *)&lbl_8026A928 + ((0x4000 - temp_r4) * 4));
        } else {
block_11:
            phi_f1 = lbl_8038AB50;
        }
    } else {
        phi_f1 = -*((u8 *)&lbl_8026A928 + ((temp_r4 * 4) & 0x3FFFC));
    }
    if (temp_r5 != 2) {
        if (temp_r5 < 2) {
            if (temp_r5 != 0) {
                if (temp_r5 < 0) {
                    goto block_23;
                }
                phi_f7 = -*((u8 *)&lbl_8026A928 + ((temp_r4 * 4) & 0x3FFFC));
            } else {
                phi_f7 = *((u8 *)&lbl_8026A928 + ((0x4000 - temp_r4) * 4));
            }
        } else if (temp_r5 < 4) {
            phi_f7 = *((u8 *)&lbl_8026A928 + ((temp_r4 * 4) & 0x3FFFC));
        } else {
block_23:
            phi_f7 = lbl_8038AB50;
        }
    } else {
        phi_f7 = -*((u8 *)&lbl_8026A928 + ((0x4000 - temp_r4) * 4));
    }
    temp_f30 = -phi_f1;
    temp_f31 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10);
    temp_f10 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * phi_f7) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * phi_f1);
    temp_f7 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) * phi_f7) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) * phi_f1);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = (f32) ((temp_f31 * phi_f7) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * phi_f1));
    temp_f2 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * temp_f30) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * phi_f7);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * phi_f7) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * phi_f1));
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = (f32) ((temp_f31 * temp_f30) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * phi_f7));
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) = temp_f2;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * temp_f30) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * phi_f7));
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) = (f32) ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) * temp_f30) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) * phi_f7));
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = temp_f10;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) = temp_f7;
    return (u32) &lbl_802FA0B0;
}
