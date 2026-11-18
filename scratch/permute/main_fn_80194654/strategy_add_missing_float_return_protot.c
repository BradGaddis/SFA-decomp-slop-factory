#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_803358E8;
extern const M2C_UNK lbl_8038B098;
extern const M2C_UNK lbl_8038B0A0;
extern M2C_UNK lbl_8038B0A4;
extern M2C_UNK lbl_8038B0AC;

u32 fn_80194654(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    M2C_UNK *var_r8;
    s32 temp_r25;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 var_ctr;
    s32 var_r26;
    s32 var_r31;
    void *temp_r27;
    void *temp_r3_2;
    u8 *temp_r8;
    u8 *temp_r8_2;
    u8 *temp_r8_3;
    u8 *temp_r8_4;
    u8 *temp_r8_5;
    u8 *temp_r8_6;

    var_r8 = &lbl_803358E8;
    var_r31 = 0;
    var_ctr = 2;
loop_1:
    if ((s32) M2C_FIELD(var_r8, s32 *, 0x3C) == -1) {
        goto block_10;
    }
    var_r31 += 1;
    temp_r8 = (unsigned char *) (var_r8 + 0x5C);
    if ((s32) M2C_FIELD(var_r8, s32 *, 0x98) == -1) {
        goto block_10;
    }
    var_r31 += 1;
    temp_r8_2 = temp_r8 + 0x5C;
    if ((s32) M2C_FIELD(temp_r8, s32 *, 0x98) == -1) {
        goto block_10;
    }
    var_r31 += 1;
    temp_r8_3 = temp_r8_2 + 0x5C;
    if ((s32) M2C_FIELD(temp_r8_2, s32 *, 0x98) == -1) {
        goto block_10;
    }
    var_r31 += 1;
    temp_r8_4 = temp_r8_3 + 0x5C;
    if ((s32) M2C_FIELD(temp_r8_3, s32 *, 0x98) == -1) {
        goto block_10;
    }
    var_r31 += 1;
    temp_r8_5 = temp_r8_4 + 0x5C;
    if ((s32) M2C_FIELD(temp_r8_4, s32 *, 0x98) == -1) {
        goto block_10;
    }
    var_r31 += 1;
    temp_r8_6 = temp_r8_5 + 0x5C;
    if ((s32) M2C_FIELD(temp_r8_5, s32 *, 0x98) == -1) {
        goto block_10;
    }
    var_r31 += 1;
    if ((s32) M2C_FIELD(temp_r8_6, s32 *, 0x98) == -1) {
        goto block_10;
    }
    var_r8 = (int *) (temp_r8_6 + 0x5C + 0x5C);
    var_r31 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
block_10:
    if (var_r31 != 0x10) {
        goto block_12;
    }
    return -1U;
block_12:
    if (strncmp((void *) arg0, &lbl_8038B098, 4) != 0) {
        goto block_14;
    }
    var_r26 = arg0 + 4;
    M2C_FIELD(((u8 *)&lbl_803358E8 + (var_r31 * 0x5C)), s32 *, 0x58) = 0;
    goto block_21;
block_14:
    if (strncmp((void *) arg0, &lbl_8038B0A0, 3) != 0) {
        goto block_16;
    }
    var_r26 = arg0 + 3;
    M2C_FIELD(((u8 *)&lbl_803358E8 + (var_r31 * 0x5C)), s32 *, 0x58) = 1;
    goto block_21;
block_16:
    if (strncmp((void *) arg0, &lbl_8038B0A4, 5) != 0) {
        goto block_18;
    }
    var_r26 = arg0 + 5;
    M2C_FIELD(((u8 *)&lbl_803358E8 + (var_r31 * 0x5C)), s32 *, 0x58) = 2;
    goto block_21;
block_18:
    if (strncmp((void *) arg0, &lbl_8038B0AC, 5) != 0) {
        goto block_20;
    }
    var_r26 = arg0 + 5;
    M2C_FIELD(((u8 *)&lbl_803358E8 + (var_r31 * 0x5C)), s32 *, 0x58) = 3;
    goto block_21;
block_20:
    return -1U;
block_21:
    temp_r25 = var_r31 * 0x5C;
    temp_r3_2 = (u8 *)&lbl_803358E8 + temp_r25;
    M2C_FIELD(temp_r3_2, u32 *, 0x40) = arg3;
    M2C_FIELD(temp_r3_2, s32 *, 0x48) = 0;
    M2C_FIELD(temp_r3_2, u32 *, 0x44) = arg1;
    temp_r4 = M2C_FIELD(temp_r3_2, s32 *, 0x58);
    if (temp_r4 == 4) {
        goto block_26;
    }
    if ((temp_r4 >= 4) != 0) {
        goto block_35;
    }
    if (!(2 > temp_r4)) {
        goto block_32;
    }
    if (temp_r4 >= 0) {
        goto block_26;
    }
    goto block_35;
block_26:
    if (arg1 == 1) {
        goto block_28;
    }
    return -1U;
block_28:
    temp_r27 = (u8 *)&lbl_803358E8 + temp_r25;
    M2C_FIELD(temp_r27, s32 *, 0x3C) = DVDConvertPathToEntrynum((void *) var_r26);
    temp_r3_3 = DVDConvertPathToEntrynum((void *) var_r26);
    M2C_FIELD(temp_r27, s32 *, 0x3C) = temp_r3_3;
    if (temp_r3_3 < 0) {
        goto block_30;
    }
    if (DVDFastOpen(M2C_FIELD(temp_r27, s32 *, 0x3C), (u8 *)&temp_r25 + lbl_803358E8) == 1) {
        goto block_31;
    }
block_30:
    return -1U;
block_31:
    return (u32) var_r31;
block_32:
    /* add `extern f32 fn_80196FC8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_80196FC8(var_r31, temp_r4 - 2, var_r26, (s32) arg1, (s32) arg2);
    if (temp_r3 >= 0) {
        goto block_34;
    }
    return (u32) temp_r3;
block_34:
    M2C_FIELD(((u8 *)&temp_r25 + lbl_803358E8), s32 *, 0x3C) = temp_r3;
    return (u32) var_r31;
block_35:
    return (u32) var_r31;
}
