#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021CBD0;

u32 fn_801FCEC0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1) {
    u8 *unkspC;
    u8 *unksp14;
    u8 sp_frame[926] __attribute__((aligned(16)));


    f64 sp10;
    f64 sp8;                                        /* compiler-managed */
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r6;
    s32 temp_r6_4;
    s32 temp_r6_7;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r9;
    s32 var_ctr;
    s32 var_r11;
    s32 var_r3_2;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r7;
    s32 var_r8;
    s32 var_r9;
    s32 var_r9_2;
    u32 temp_r0;
    u32 temp_r10_3;
    u32 temp_r6_2;
    u32 temp_r6_3;
    u32 temp_r6_5;
    u32 temp_r6_6;
    u32 var_r3;
    u32 var_r3_3;
    u32 var_r4;

    sp10 = (f64) farg1;
    sp8 = (f64) farg0;
    temp_r10 = (*( s32 *)(void *)&(sp10));
    temp_r6 = (*( s32 *)(void *)&(sp8));
    var_r5 = (int) (unksp14);
    temp_r8 = temp_r10 & 0x7FFFFFFF;
    temp_r0 = temp_r6 & 0x80000000;
    var_r4 = (unsigned int) (unkspC);
    var_r3 = temp_r8 | var_r5;
    temp_r7 = temp_r6 ^ temp_r0;
    if (var_r3 == 0) {
        goto block_3;
    }
    if (temp_r7 >= 0x7FF00000) {
        goto block_3;
    }
    var_r3 = temp_r8 | ((u32) (var_r5 | -var_r5) >> 0x1FU);
    if (var_r3 <= 0x7FF00000U) {
        goto block_4;
    }
block_3:
    return var_r3;
block_4:
    if (temp_r7 > temp_r8) {
        goto block_10;
    }
    if (temp_r8 > temp_r7) {
        goto block_7;
    }
    if (var_r4 >= (u32) var_r5) {
        goto block_8;
    }
block_7:
    return var_r3;
block_8:
    if (var_r4 != (u32) var_r5) {
        goto block_10;
    }
    return (u32) &lbl_8021CBD0;
block_10:
    keep the source, add -opt nocse so 0x100000 is reloaded per chain {
        goto block_20;
    }
    if (temp_r7 != 0) {
        goto block_16;
    }
    var_r3_3 = var_r4;
    var_r11 = -0x413;
    goto loop_14;
block_13:
    var_r3_3 *= 2;
    var_r11 -= 1;
loop_14:
    if ((s32) var_r3_3 > 0) {
        goto block_13;
    }
    goto block_21;
block_16:
    var_r3_4 = temp_r7 << 0xB;
    var_r11 = -0x3FE;
    goto loop_18;
block_17:
    var_r3_4 *= 2;
    var_r11 -= 1;
loop_18:
    if (var_r3_4 > 0) {
        goto block_17;
    }
    goto block_21;
block_20:
    var_r11 = (temp_r7 >> 0x14) - 0x3FF;
block_21:
    if (temp_r8 >= 0x100000) {
        goto block_31;
    }
    if (temp_r8 != 0) {
        goto block_27;
    }
    var_r6 = var_r5;
    var_r3_5 = -0x413;
    goto loop_25;
block_24:
    var_r6 *= 2;
    var_r3_5 -= 1;
loop_25:
    if (var_r6 > 0) {
        goto block_24;
    }
    goto block_32;
block_27:
    var_r6_2 = temp_r8 << 0xB;
    var_r3_5 = -0x3FE;
    goto loop_29;
block_28:
    var_r6_2 *= 2;
    var_r3_5 -= 1;
loop_29:
    if (var_r6_2 > 0) {
        goto block_28;
    }
    goto block_32;
block_31:
    var_r3_5 = (temp_r8 >> 0x14) - 0x3FF;
block_32:
    if (var_r11 < -0x3FE) {
        goto block_34;
    }
    var_r9 = (temp_r7 & 0xFFFFF) | 0x100000;
    goto block_37;
block_34:
    temp_r9 = -0x3FE - var_r11;
    if (temp_r9 > 0x1F) {
        goto block_36;
    }
    temp_r6_2 = var_r4 >> (0x20 - temp_r9);
    var_r4 <<= temp_r9;
    var_r9 = (temp_r7 << temp_r9) | temp_r6_2;
    goto block_37;
block_36:
    var_r9 = var_r4 << (temp_r9 - 0x20);
    var_r4 = 0;
block_37:
    if (var_r3_5 < -0x3FE) {
        goto block_39;
    }
    var_r7 = (temp_r10 & 0xFFFFF) | 0x100000;
    goto block_42;
block_39:
    temp_r10_2 = -0x3FE - var_r3_5;
    if (temp_r10_2 > 0x1F) {
        goto block_41;
    }
    temp_r6_3 = (u32) var_r5 >> (0x20 - temp_r10_2);
    var_r5 <<= temp_r10_2;
    var_r7 = (temp_r8 << temp_r10_2) | temp_r6_3;
    goto block_42;
block_41:
    var_r7 = var_r5 << (temp_r10_2 - 0x20);
    var_r5 = 0;
block_42:
    temp_r6_4 = var_r11 - var_r3_5;
    *((s32 *) &var_ctr) = temp_r6_4;
    if (temp_r6_4 == 0) {
        goto block_51;
    }
loop_43:
    var_r8 = var_r9 - var_r7;
    temp_r10_3 = var_r4 - var_r5;
    if (var_r4 >= (u32) var_r5) {
        goto block_45;
    }
    var_r8 -= 1;
block_45:
    if (var_r8 >= 0) {
        goto block_47;
    }
    temp_r6_5 = var_r4 >> 0x1FU;
    var_r4 *= 2;
    var_r9 += var_r9 + temp_r6_5;
    goto block_50;
block_47:
    if ((var_r8 | temp_r10_3) != 0) {
        goto block_49;
    }
    return (u32) &lbl_8021CBD0;
block_49:
    var_r4 = temp_r10_3 * 2;
    var_r9 = var_r8 + (var_r8 + (temp_r10_3 >> 0x1FU));
block_50:
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_43;
    }
block_51:
    var_r6_3 = var_r9 - var_r7;
    if (var_r4 >= (u32) var_r5) {
        goto block_53;
    }
    var_r6_3 -= 1;
block_53:
    if (var_r6_3 < 0) {
        goto block_55;
    }
    var_r9 = var_r6_3;
    var_r4 -= var_r5;
block_55:
    if ((var_r9 | var_r4) != 0) {
        goto block_57;
    }
    return (u32) &lbl_8021CBD0;
block_57:
    goto loop_59;
block_58:
    temp_r6_6 = var_r4 >> 0x1FU;
    var_r4 *= 2;
    var_r3_5 -= 1;
    var_r9 += var_r9 + temp_r6_6;
loop_59:
    if (var_r9 < 0x100000) {
        goto block_58;
    }
    if (var_r3_5 < -0x3FE) {
        goto block_62;
    }
    unkspC = (unsigned char *) (var_r4);
    var_r3_2 = (var_r9 + 0xFFF00000) | ((var_r3_5 + 0x3FF) << 0x14);
    sp8 = var_r3_2 | temp_r0;
    goto block_68;
block_62:
    temp_r6_7 = -0x3FE - var_r3_5;
    if (temp_r6_7 > 0x14) {
        goto block_64;
    }
    var_r9_2 = var_r9 >> temp_r6_7;
    var_r3_2 = (var_r4 >> temp_r6_7) | (var_r9 << (0x20 - temp_r6_7));
    goto block_67;
block_64:
    if (temp_r6_7 > 0x1F) {
        goto block_66;
    }
    var_r9_2 = (s32) temp_r0;
    var_r3_2 = (var_r9 << (0x20 - temp_r6_7)) | (var_r4 >> temp_r6_7);
    goto block_67;
block_66:
    var_r3_2 = var_r9 >> (temp_r6_7 - 0x20);
    var_r9_2 = (s32) temp_r0;
block_67:
    unkspC = (unsigned char *) (var_r3_2);
    sp8 = var_r9_2 | temp_r0;
block_68:
    return (u32) var_r3_2;
}
