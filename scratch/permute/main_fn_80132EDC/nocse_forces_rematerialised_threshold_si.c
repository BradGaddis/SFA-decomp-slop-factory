#include "types.h"


u32 fn_80132EDC(u32 arg0, u32 arg1) {
    s32 temp_r0;
    s32 var_r5_2;
    s32 var_r5_3;
    s32 var_r5_4;
    s32 var_r6_2;
    s32 var_r7;
    u16 var_r5;
    u32 var_r3;
    u16 var_r6;

    var_r3 = arg0;
    temp_r0 = CLZ(var_r3);
    if (temp_r0 >= 0xC) {
        goto block_6;
    }
    if (temp_r0 == 8) {
        goto block_29;
    }
    if (temp_r0 >= 8) {
        goto block_32;
    }
    if (temp_r0 >= 5) {
        goto block_22;
    }
    if (temp_r0 >= 0) {
        goto block_11;
    }
    return var_r3;
block_6:
    if (temp_r0 >= 0x11) {
        goto block_9;
    }
    if (temp_r0 >= 0xF) {
        goto block_46;
    }
    goto block_39;
block_9:
    keep the source, add -opt nocse so 0x1B is reloaded per chain {
        goto block_72;
    }
    goto block_51;
block_11:
    var_r5 = 0;
    if ((u32) (arg1 & 0x80000000) != 0) {
        goto block_13;
    }
    var_r5 = 1;
block_13:
    if ((u32) (arg1 & 0x40000000) != 0) {
        goto block_15;
    }
    var_r5 |= 2;
block_15:
    if ((u32) (arg1 & 0x20000000) != 0) {
        goto block_17;
    }
    var_r5 |= 4;
block_17:
    if ((u32) (arg1 & 0x10000000) != 0) {
        goto block_19;
    }
    var_r5 |= 8;
block_19:
    if ((u32) (arg1 & 0x08000000) != 0) {
        goto block_21;
    }
    var_r5 |= 0x10;
block_21:
    M2C_FIELD((void *)0xCC004000, u16 *, 0x1C) = var_r5;
    return var_r3 & 0x07FFFFFF;
block_22:
    var_r6 = *(u16 *)0xCC00500A & 0xFFFFFE07;
    if ((u32) (arg1 & 0x04000000) != 0) {
        goto block_24;
    }
    var_r6 |= 0x10;
block_24:
    if ((u32) (arg1 & 0x02000000) != 0) {
        goto block_26;
    }
    var_r6 |= 0x40;
block_26:
    if ((u32) (arg1 & 0x01000000) != 0) {
        goto block_28;
    }
    var_r6 |= 0x100;
block_28:
    *(u16 *)0xCC00500A = var_r6;
    return var_r3 & 0xF8FFFFFF;
block_29:
    var_r5_2 = *(s32 *)0xCC006C00 & ~0x2C;
    if ((u32) (arg1 & 0x800000) != 0) {
        goto block_41;
    }
    var_r5_2 |= 4;
block_31:
    *(void **)0xCC006C00 = (void *) (var_r5_2);
    return var_r3 & 0xFF7FFFFF;
block_32:
    var_r5_3 = *(s32 *)0xCC006800 & ~0x2C0F;
    if ((u32) (arg1 & 0x400000) != 0) {
        goto block_34;
    }
    var_r5_3 |= 1;
block_34:
    if ((u32) (arg1 & 0x200000) != 0) {
        goto block_36;
    }
    var_r5_3 |= 4;
block_36:
    if ((u32) (arg1 & 0x100000) != 0) {
        goto block_38;
    }
    var_r5_3 |= 0x400;
block_38:
    *(void **)0xCC006800 = (void *) (var_r5_3);
    return var_r3 & 0xFF8FFFFF;
block_39:
    var_r7 = *(s32 *)0xCC006814 & ~0xC0F;
    if ((u32) (arg1 & 0x80000) != 0) {
        goto block_53;
    }
    var_r7 |= 1;
block_41:
    if ((u32) (arg1 & 0x40000) != 0) {
        goto block_43;
    }
    var_r7 |= 4;
block_43:
    if ((u32) (arg1 & 0x20000) != 0) {
        goto block_45;
    }
    var_r7 |= 0x400;
block_45:
    *(s32 *)0xCC006814 = var_r7;
    return var_r3 & 0xFFF1FFFF;
block_46:
    var_r6_2 = *(s32 *)0xCC006828 & 0xFFFFFFF0;
    if ((u32) (arg1 & 0x10000) != 0) {
        goto block_48;
    }
    var_r6_2 |= 1;
block_48:
    if ((u32) (arg1 & 0x8000) != 0) {
        goto block_50;
    }
    var_r6_2 |= 4;
block_50:
    *(s32 *)0xCC006828 = var_r6_2;
    return var_r3 & 0xFFFE7FFF;
block_51:
    var_r5_4 = 0xF0;
    if ((u32) (arg1 & 0x4000) != 0) {
        goto block_31;
    }
    var_r5_4 = 0xF0 | 0x800;
block_53:
    if ((u32) (arg1 & 0x800) != 0) {
        goto block_55;
    }
    var_r5_4 |= 8;
block_55:
    if ((u32) (arg1 & 0x400) != 0) {
        goto block_57;
    }
    var_r5_4 |= 4;
block_57:
    if ((u32) (arg1 & 0x200) != 0) {
        goto block_59;
    }
    var_r5_4 |= 2;
block_59:
    if ((u32) (arg1 & 0x100) != 0) {
        goto block_61;
    }
    var_r5_4 |= 1;
block_61:
    if ((u32) (arg1 & 0x80) != 0) {
        goto block_63;
    }
    var_r5_4 |= 0x100;
block_63:
    if ((u32) (arg1 & 0x40) != 0) {
        goto block_65;
    }
    var_r5_4 |= 0x1000;
block_65:
    if ((u32) (arg1 & 0x2000) != 0) {
        goto block_67;
    }
    var_r5_4 |= 0x200;
block_67:
    if ((u32) (arg1 & 0x1000) != 0) {
        goto block_69;
    }
    var_r5_4 |= 0x400;
block_69:
    if ((u32) (arg1 & 0x20) != 0) {
        goto block_71;
    }
    var_r5_4 |= 0x2000;
block_71:
    M2C_FIELD((void *)0xCC003000, s32 *, 4) = var_r5_4;
    var_r3 &= 0xFFFF801F;
block_72:
    return var_r3;
}
