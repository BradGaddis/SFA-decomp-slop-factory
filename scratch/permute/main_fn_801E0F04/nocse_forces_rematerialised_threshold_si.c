#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021AC10;

void fn_801E0F04(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp10;
    u32 b0;
    u8 *sp14;
    s32 sp8;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r28;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r28_3;
    s32 var_r28_4;

    u8 *sp24;
    u8 *sp18;
    u8 *sp20;
    s32 spC;
    u8 *sp1C;
    temp_r0 = M2C_FIELD(arg1, s32 *, 4);
    if (temp_r0 == 2) {
        goto block_7;
    }
    if (temp_r0 >= 2) {
        goto block_4;
    }
    if (!(temp_r0 < 1)) {
        goto block_6;
    }
    goto block_9;
block_4:
    keep the source, add -opt nocse so 4 is reloaded per chain {
        goto block_9;
    }
    goto block_8;
block_6:
    var_r0 = 1;
    goto block_10;
block_7:
    var_r0 = 2;
    goto block_10;
block_8:
    var_r0 = 3;
    goto block_10;
block_9:
    fn_801E0538((s32) ((u8 *)&lbl_8021AC10 + 0x514), (s32) &lbl_8021AC10);
    var_r0 = 3;
block_10:
    M2C_FIELD(arg2, s32 *, 0) = var_r0;
    temp_r4 = M2C_FIELD(arg1, s32 *, 8);
    temp_r28 = M2C_FIELD(arg1, s32 *, 0xC);
    M2C_FIELD(arg2, s32 *, 0x44) = temp_r4;
    M2C_FIELD(arg2, s32 *, 0x48) = temp_r28;
    if ((s32) M2C_FIELD(arg1, s32 *, 4) == 3) {
        goto block_12;
    }
    M2C_FIELD(arg2, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(arg2, s32 *, 8) = temp_r4;
    M2C_FIELD(arg2, s32 *, 0xC) = temp_r28;
    goto block_13;
block_12:
    fn_801DFD5C(M2C_FIELD(arg1, s32 *, 0), temp_r4, temp_r28, &sp10);
    M2C_FIELD(arg2, s32 *, 4) = sp10;
    M2C_FIELD(arg2, s32 *, 8) = (int) (sp1C);
    M2C_FIELD(arg2, s32 *, 0xC) = temp_r28;
    M2C_FIELD(arg2, s32 *, 0x14) = (int) (sp14);
    M2C_FIELD(arg2, s32 *, 0x18) = (int) (sp20);
    M2C_FIELD(arg2, s32 *, 0x1C) = temp_r28;
    M2C_FIELD(arg2, s32 *, 0x24) = (int) (sp18);
    M2C_FIELD(arg2, s32 *, 0x28) = (int) (sp24);
    M2C_FIELD(arg2, s32 *, 0x2C) = temp_r28;
block_13:
    M2C_FIELD(arg2, s32 *, 0x4C) = (s32) M2C_FIELD(arg1, s32 *, 0x30);
    fn_801AD560(M2C_FIELD(arg0, void **, 0xAC), &sp8, &spC);
    var_r28 = 3;
    M2C_FIELD(arg2, s32 *, 0x50) = sp8;
    M2C_FIELD(arg2, s32 *, 0x54) = spC;
    M2C_FIELD(arg2, s32 *, 0x58) = 0;
    M2C_FIELD(arg2, s32 *, 0x5C) = 0;
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x8C);
    if (temp_r0_2 == 2) {
        goto block_20;
    }
    if (temp_r0_2 >= 2) {
        goto block_17;
    }
    if (temp_r0_2 >= 1) {
        goto block_19;
    }
    goto block_22;
block_17:
    if (temp_r0_2 >= 4) {
        goto block_22;
    }
    goto block_23;
block_19:
    var_r28 = 1;
    goto block_23;
block_20:
    var_r28 = 2;
    goto block_23;
block_22:
    fn_801E0538((s32) ((u8 *)&lbl_8021AC10 + 0x4EC), ((s32)0));
block_23:
    M2C_FIELD(arg2, s32 *, 0x60) = var_r28;
    var_r28_2 = 1;
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x90);
    if (temp_r0_3 == 2) {
        goto block_30;
    }
    if (temp_r0_3 >= 2) {
        goto block_27;
    }
    if (temp_r0_3 >= 1) {
        goto block_33;
    }
    goto block_32;
block_27:
    if (temp_r0_3 >= 4) {
        goto block_32;
    }
    goto block_31;
block_30:
    var_r28_2 = 2;
    goto block_33;
block_31:
    var_r28_2 = 3;
    goto block_33;
block_32:
    fn_801E0538((s32) ((u8 *)&lbl_8021AC10 + 0x4C8), ((s32)0));
block_33:
    M2C_FIELD(arg2, s32 *, 0x64) = var_r28_2;
    var_r28_3 = 1;
    M2C_FIELD(arg2, s32 *, 0x68) = (s32) M2C_FIELD(arg0, s32 *, 0x94);
    M2C_FIELD(arg2, s32 *, 0x6C) = (s32) M2C_FIELD(arg0, s32 *, 0x98);
    M2C_FIELD(arg2, s32 *, 0x70) = (s32) M2C_FIELD(arg0, s32 *, 0x9C);
    temp_r0_4 = M2C_FIELD(arg0, s32 *, 0xA0);
    if (temp_r0_4 == 1) {
        goto block_40;
    }
    if (temp_r0_4 >= 1) {
        goto block_39;
    }
    if (temp_r0_4 >= 0) {
        goto block_37;
    }
    goto block_39;
block_37:
    var_r28_3 = 0;
    goto block_40;
block_39:
    fn_801E0538((s32) ((u8 *)&lbl_8021AC10 + 0x4A8), ((s32)0));
block_40:
    M2C_FIELD(arg2, s32 *, 0x74) = var_r28_3;
    var_r28_4 = 1;
    temp_r0_5 = M2C_FIELD(arg0, s32 *, 0xA4);
    if (temp_r0_5 == 1) {
        goto block_47;
    }
    if (temp_r0_5 >= 1) {
        goto block_46;
    }
    if (temp_r0_5 >= 0) {
        goto block_44;
    }
    goto block_46;
block_44:
    var_r28_4 = 0;
    goto block_47;
block_46:
    fn_801E0538((s32) ((u8 *)&lbl_8021AC10 + 0x4A8), ((s32)0));
block_47:
    M2C_FIELD(arg2, s32 *, 0x78) = var_r28_4;
    return;
}
