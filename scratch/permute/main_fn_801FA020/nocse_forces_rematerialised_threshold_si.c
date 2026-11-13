extern unsigned int unksp1B;
extern unsigned int unksp11;
extern unsigned int unkspA;
extern unsigned int unksp9;
extern unsigned int unkspB;
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021CB40;
__declspec(section ".data") extern M2C_UNK lbl_80298858;

u32 fn_801FA020(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;                                       /* compiler-managed */
    s32 sp10;
    s32 spC;
    s32 sp8;                                        /* compiler-managed */
    s32 *var_r5_2;
    s32 *var_r6;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r9;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r11;
    s32 var_r7;
    s8 var_r10;
    s8 var_r5;
    u8 temp_r0;
    u8 temp_r0_10;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r0_9;
    u8 temp_r10;
    u8 temp_r10_2;
    u8 temp_r10_3;
    u8 temp_r10_4;
    u8 temp_r10_5;
    u8 temp_r12;
    u8 temp_r5;
    u8 temp_r5_2;
    u8 temp_r5_3;
    u32 var_r3;

    var_r3 = arg0 + 1;
    var_r5 = (s8) M2C_FIELD(arg0, u8 *, 1);
    sp8 = M2C_FIELD(&lbl_8021CB40, s32 *, 0);
    spC = M2C_FIELD(&lbl_8021CB40, s32 *, 4);
    sp10 = M2C_FIELD(&lbl_8021CB40, s32 *, 8);
    sp14 = M2C_FIELD(&lbl_8021CB40, s32 *, 0xC);
    sp18 = M2C_FIELD(&lbl_8021CB40, s32 *, 0x10);
    sp1C = M2C_FIELD(&lbl_8021CB40, s32 *, 0x14);
    sp20 = M2C_FIELD(&lbl_8021CB40, s32 *, 0x18);
    sp24 = M2C_FIELD(&lbl_8021CB40, s32 *, 0x1C);
    sp28 = M2C_FIELD(&lbl_8021CB40, s32 *, 0x20);
    sp2C = M2C_FIELD(&lbl_8021CB40, s32 *, 0x24);
    if (var_r5 != 0x25) {
        goto block_2;
    }
    unkspB = var_r5;
    M2C_FIELD(arg1, s32 *, 0) = sp8;
    M2C_FIELD(arg1, s32 *, 4) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 4);
    M2C_FIELD(arg1, s32 *, 8) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 8);
    M2C_FIELD(arg1, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0xC);
    M2C_FIELD(arg1, s32 *, 0x10) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x10);
    M2C_FIELD(arg1, s32 *, 0x14) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x14);
    M2C_FIELD(arg1, s32 *, 0x18) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x18);
    M2C_FIELD(arg1, s32 *, 0x1C) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x1C);
    M2C_FIELD(arg1, s32 *, 0x20) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x20);
    M2C_FIELD(arg1, s32 *, 0x24) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x24);
    return var_r3 + 1;
block_2:
    if (var_r5 != 0x2A) {
        goto block_4;
    }
    temp_r5 = M2C_FIELD(var_r3, u8 *, 1);
    var_r3 += 1;
    sp8 = 1;
    var_r5 = (s8) temp_r5;
block_4:
    if (!(*((u8 *)&lbl_80298858 + (u8) var_r5) & 0x10)) {
        goto block_10;
    }
    spC = 0;
loop_6:
    temp_r5_2 = M2C_FIELD(var_r3, u8 *, 1);
    var_r3 += 1;
    temp_r9 = (var_r5 + (spC * 0xA)) - 0x30;
    var_r5 = (s8) temp_r5_2;
    *((s32 *) &spC) = temp_r9;
    if (*((u8 *)&lbl_80298858 + (u8) var_r5) & 0x10) {
        goto loop_6;
    }
    if (temp_r9 != 0) {
        goto block_9;
    }
    unkspB = 0xFF;
    M2C_FIELD(arg1, s32 *, 0) = (s32) sp8;
    M2C_FIELD(arg1, s32 *, 4) = temp_r9;
    M2C_FIELD(arg1, s32 *, 8) = sp10;
    M2C_FIELD(arg1, s32 *, 0xC) = sp14;
    M2C_FIELD(arg1, s32 *, 0x10) = sp18;
    M2C_FIELD(arg1, s32 *, 0x14) = sp1C;
    M2C_FIELD(arg1, s32 *, 0x18) = sp20;
    M2C_FIELD(arg1, s32 *, 0x1C) = sp24;
    M2C_FIELD(arg1, s32 *, 0x20) = sp28;
    M2C_FIELD(arg1, s32 *, 0x24) = sp2C;
    return (u32) (var_r3 + 1);
block_9:
    unksp9 = 1;
block_10:
    var_r7 = 1;
    if (var_r5 == 0x68) {
        goto block_16;
    }
    keep the source, add -opt nocse so 0x68 is reloaded per chain {
        goto block_14;
    }
    if (var_r5 == 0x4C) {
        goto block_20;
    }
    goto block_21;
block_14:
    if (var_r5 == 0x6C) {
        goto block_18;
    }
    goto block_21;
block_16:
    temp_r0 = M2C_FIELD(var_r3, u8 *, 1);
    unkspA = 2;
    if ((s8) temp_r0 != 0x68) {
        goto block_22;
    }
    var_r5 = (s8) temp_r0;
    unkspA = 1;
    var_r3 += 1;
    goto block_22;
block_18:
    temp_r0_2 = M2C_FIELD(var_r3, u8 *, 1);
    unkspA = 3;
    if ((s8) temp_r0_2 != 0x6C) {
        goto block_22;
    }
    var_r5 = (s8) temp_r0_2;
    unkspA = 4;
    var_r3 += 1;
    goto block_22;
block_20:
    unkspA = 6;
    goto block_22;
block_21:
    var_r7 = 0;
block_22:
    if (var_r7 == 0) {
        goto block_24;
    }
    temp_r5_3 = M2C_FIELD(var_r3, u8 *, 1);
    var_r3 += 1;
    var_r5 = (s8) temp_r5_3;
block_24:
    *((s32 *) &unkspB) = var_r5;
    if ((u32) (var_r5 - 0x45) > 0x33U) {
        goto block_71;
    }
    switch (var_r5) {  /* jump table: jumptable_80298DC0 */
case 0x58:
case 0x64:
case 0x69:
case 0x6F:
case 0x75:
case 0x78:
    if (unkspA != 6) {
        goto block_72;
    }
    unkspB = 0xFF;
    goto block_72;
case 0x45:
case 0x47:
case 0x61:
case 0x65:
case 0x66:
case 0x67:
    if (unkspA == 1) {
        goto block_31;
    }
    if (unkspA == 2) {
        goto block_31;
    }
    if (unkspA != 4) {
        goto block_32;
    }
block_31:
    unkspB = 0xFF;
    goto block_72;
block_32:
    if (unkspA != 3) {
        goto block_72;
    }
    unkspA = 5;
    goto block_72;
case 0x70:
    unkspA = 3;
    unkspB = 0x78;
    goto block_72;
case 0x63:
    if (unkspA != 3) {
        goto block_37;
    }
    unkspA = 7;
    goto block_72;
block_37:
    if (unkspA == 0) {
        goto block_72;
    }
    unkspB = 0xFF;
    goto block_72;
case 0x73:
    if (unkspA != 3) {
        goto block_41;
    }
    unkspA = 7;
    goto block_43;
block_41:
    if (unkspA == 0) {
        goto block_43;
    }
    unkspB = 0xFF;
block_43:
    var_r6 = &sp10;
    var_ctr = 4;
loop_44:
    M2C_FIELD(var_r6, s8 *, 0) = 0xFF;
    M2C_FIELD(var_r6, s8 *, 1) = 0xFF;
    M2C_FIELD(var_r6, s8 *, 2) = 0xFF;
    M2C_FIELD(var_r6, s8 *, 3) = 0xFF;
    M2C_FIELD(var_r6, s8 *, 4) = 0xFF;
    M2C_FIELD(var_r6, s8 *, 5) = 0xFF;
    M2C_FIELD(var_r6, s8 *, 6) = 0xFF;
    M2C_FIELD(var_r6, s8 *, 7) = 0xFF;
    var_r6 += 8;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_44;
    }
    unksp11 = 0xC1;
    sp14 = 0xFE;
    goto block_72;
case 0x5B:
    if (unkspA != 3) {
        goto block_48;
    }
    unkspA = 7;
    goto block_50;
block_48:
    if (unkspA == 0) {
        goto block_50;
    }
    unkspB = 0xFF;
block_50:
    temp_r10 = M2C_FIELD(var_r3, u8 *, 1);
    var_r3 += 1;
    var_r11 = 0;
    var_r10 = (s8) temp_r10;
    if (var_r10 != 0x5E) {
        goto block_52;
    }
    temp_r10_2 = M2C_FIELD(var_r3, u8 *, 1);
    var_r3 += 1;
    var_r11 = 1;
    var_r10 = (s8) temp_r10_2;
block_52:
    if (var_r10 != 0x5D) {
        goto block_54;
    }
    temp_r10_3 = M2C_FIELD(var_r3, u8 *, 1);
    var_r3 += 1;
    unksp1B |= 0x20;
    var_r10 = (s8) temp_r10_3;
block_54:
    goto loop_63;
block_55:
    temp_r5_4 = ((u32) var_r10 >> 3U) & 0x1F;
    M2C_FIELD(&(&sp8)[temp_r5_4], s8 *, 8) = (s8) (M2C_FIELD(&(&sp8)[temp_r5_4], u8 *, 8) | (1 << (var_r10 & 7)));
    if ((s32) M2C_FIELD(var_r3, u8 *, 1) != 0x2D) {
        goto block_62;
    }
    temp_r12 = M2C_FIELD(var_r3, u8 *, 2);
    if ((s8) temp_r12 == 0) {
        goto block_62;
    }
    if ((s8) temp_r12 == 0x5D) {
        goto block_62;
    }
    goto loop_60;
block_59:
    temp_r5_5 = ((u32) var_r10 >> 3U) & 0x1F;
    M2C_FIELD(&(&sp8)[temp_r5_5], s8 *, 8) = (s8) (M2C_FIELD(&(&sp8)[temp_r5_5], u8 *, 8) | (1 << (var_r10 & 7)));
loop_60:
    var_r10 += 1;
    if (var_r10 <= (s8) temp_r12) {
        goto block_59;
    }
    temp_r10_4 = M2C_FIELD(var_r3, u8 *, 3);
    var_r3 += 3;
    var_r10 = (s8) temp_r10_4;
    goto loop_63;
block_62:
    temp_r10_5 = M2C_FIELD(var_r3, u8 *, 1);
    var_r3 += 1;
    var_r10 = (s8) temp_r10_5;
loop_63:
    if (var_r10 == 0) {
        goto block_65;
    }
    if (var_r10 != 0x5D) {
        goto block_55;
    }
block_65:
    if (var_r10 != 0) {
        goto block_67;
    }
    unkspB = 0xFF;
    goto block_72;
block_67:
    if (var_r11 == 0) {
        goto block_72;
    }
    var_r5_2 = &sp10;
    var_ctr_2 = 4;
loop_69:
    temp_r0_3 = M2C_FIELD(var_r5_2, u8 *, 0);
    M2C_FIELD(var_r5_2, u8 *, 0) = (u8) ~(temp_r0_3 | temp_r0_3);
    temp_r0_4 = M2C_FIELD(var_r5_2, u8 *, 1);
    M2C_FIELD(var_r5_2, u8 *, 1) = (u8) ~(temp_r0_4 | temp_r0_4);
    temp_r0_5 = M2C_FIELD(var_r5_2, u8 *, 2);
    M2C_FIELD(var_r5_2, u8 *, 2) = (u8) ~(temp_r0_5 | temp_r0_5);
    temp_r0_6 = M2C_FIELD(var_r5_2, u8 *, 3);
    M2C_FIELD(var_r5_2, u8 *, 3) = (u8) ~(temp_r0_6 | temp_r0_6);
    temp_r0_7 = M2C_FIELD(var_r5_2, u8 *, 4);
    M2C_FIELD(var_r5_2, u8 *, 4) = (u8) ~(temp_r0_7 | temp_r0_7);
    temp_r0_8 = M2C_FIELD(var_r5_2, u8 *, 5);
    M2C_FIELD(var_r5_2, u8 *, 5) = (u8) ~(temp_r0_8 | temp_r0_8);
    temp_r0_9 = M2C_FIELD(var_r5_2, u8 *, 6);
    M2C_FIELD(var_r5_2, u8 *, 6) = (u8) ~(temp_r0_9 | temp_r0_9);
    temp_r0_10 = M2C_FIELD(var_r5_2, u8 *, 7);
    M2C_FIELD(var_r5_2, u8 *, 7) = (u8) ~(temp_r0_10 | temp_r0_10);
    var_r5_2 += 8;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_69;
    }
    goto block_72;
case 0x46:
case 0x48:
case 0x49:
case 0x4A:
case 0x4B:
case 0x4C:
case 0x4D:
case 0x4E:
case 0x4F:
case 0x50:
case 0x51:
case 0x52:
case 0x53:
case 0x54:
case 0x55:
case 0x56:
case 0x57:
case 0x59:
case 0x5A:
case 0x5C:
case 0x5D:
case 0x5E:
case 0x5F:
case 0x60:
case 0x62:
case 0x68:
case 0x6A:
case 0x6B:
case 0x6C:
case 0x6D:
case 0x71:
case 0x72:
case 0x74:
case 0x76:
case 0x77:
block_71:
    unkspB = 0xFF;
block_72:
    M2C_FIELD(arg1, s32 *, 0) = (s32) sp8;
    M2C_FIELD(arg1, s32 *, 4) = spC;
    M2C_FIELD(arg1, s32 *, 8) = sp10;
    M2C_FIELD(arg1, s32 *, 0xC) = (s32) sp14;
    M2C_FIELD(arg1, s32 *, 0x10) = sp18;
    M2C_FIELD(arg1, s32 *, 0x14) = sp1C;
    M2C_FIELD(arg1, s32 *, 0x18) = sp20;
    M2C_FIELD(arg1, s32 *, 0x1C) = sp24;
    M2C_FIELD(arg1, s32 *, 0x20) = sp28;
    M2C_FIELD(arg1, s32 *, 0x24) = sp2C;
    return (u32) (var_r3 + 1);
    }
}
