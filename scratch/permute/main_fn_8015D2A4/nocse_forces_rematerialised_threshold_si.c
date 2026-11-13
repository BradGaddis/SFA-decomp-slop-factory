#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8026A928;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern f32 lbl_8038AB50;

u32 fn_8015D2A4(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f10;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f7;
    f32 var_f1;
    f32 var_f7;
    u16 temp_r4;
    s32 temp_r5;

    temp_r5 = (arg0 >> 0xEU) & 3;
    temp_r4 = arg0 & 0x3FFF;
    if (temp_r5 == 2) {
        goto block_9;
    }
    if (temp_r5 >= 2) {
        goto block_5;
    }
    if (temp_r5 == 0) {
        goto block_7;
    }
    if (temp_r5 >= 0) {
        goto block_8;
    }
    goto block_11;
block_5:
    if (temp_r5 >= 4) {
    goto block_24;
    }
    goto block_10;
block_7:
    var_f1 = *((u8 *)&lbl_8026A928 + ((temp_r4 * 4) & 0x3FFFC));
    goto block_12;
block_8:
    var_f1 = *((u8 *)&lbl_8026A928 + ((0x4000 - temp_r4) * 4));
    goto block_12;
block_9:
    var_f1 = -*((u8 *)&lbl_8026A928 + ((temp_r4 * 4) & 0x3FFFC));
    goto block_12;
block_10:
    var_f1 = -*((u8 *)&lbl_8026A928 + ((0x4000 - temp_r4) * 4));
    goto block_12;
block_11:
    var_f1 = lbl_8038AB50;
block_12:
    if (temp_r5 == 2) {
        goto block_21;
    }
    if (temp_r5 >= 2) {
        goto block_17;
    }
    if (temp_r5 == 0) {
        goto block_19;
    }
    if (temp_r5 >= 0) {
        goto block_20;
    }
    goto block_23;
block_17:
    keep the source, add -opt nocse so 4 is reloaded per chain {
    goto block_24;
    }
    goto block_22;
block_19:
    var_f7 = *((u8 *)&lbl_8026A928 + ((0x4000 - temp_r4) * 4));
        goto block_23;
block_20:
    var_f7 = -*((u8 *)&lbl_8026A928 + ((temp_r4 * 4) & 0x3FFFC));
        goto block_11;
block_21:
    var_f7 = -*((u8 *)&lbl_8026A928 + ((0x4000 - temp_r4) * 4));
    goto block_24;
block_22:
    var_f7 = *((u8 *)&lbl_8026A928 + ((4 * temp_r4) & 0x3FFFC));
    goto block_24;
block_23:
    *((s32 *) &var_f7) = lbl_8038AB50;
block_24:
    temp_f30 = -var_f1;
    temp_f31 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10);
  temp_f10 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * var_f7) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * var_f1);
   temp_f7 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) * var_f7) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) * var_f1);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = (f32) ((temp_f31 * var_f7) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * var_f1));
    temp_f2 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * temp_f30) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * var_f7);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * var_f7) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * var_f1));
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = (f32) ((temp_f31 * temp_f30) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * var_f7));
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) = temp_f2;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * temp_f30) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * var_f7));
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) = (f32) ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) * temp_f30) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) * var_f7));
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = temp_f10;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) = temp_f7;
    return (u32) &lbl_802FA0B0;
}
