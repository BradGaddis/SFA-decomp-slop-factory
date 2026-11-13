#include "types.h"

extern f32 lbl_80385AA8;
extern s32 lbl_80386BE0;
extern const f64 lbl_8038B678;

u32 fn_801FFD60(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    u8 *unksp14;
    u8 *unkspC;
    f64 sp10;                                       /* compiler-managed */
    f64 sp8;
    s32 temp_r4_4;
    s32 temp_r7;
    s32 var_r11;
    s32 var_r12;
    s32 var_r3;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    s32 var_r7;
    s32 var_r9;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_5;
    u32 temp_r4_6;
    u32 temp_r8;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r10;
    u32 var_r5_3;
    u32 var_r6_2;
    u32 var_r6_3;

    sp8 = (f64) farg0;
    var_r6 = (*( s32 *)(void *)&(sp8));
    var_r0 = (unsigned int) (unkspC);
    temp_r3 = (var_r6 & 0x7FF00000) + 0x80100000;
    if (!(temp_r3 != 0)) {
        return temp_r3_2;
    }
        goto block_2;
        }
        lbl_80386BE0 = 0x21;
        return temp_r3;
        block_2:
        if (var_r6 > 0) {
        goto block_7;
        }
        temp_r3_2 = var_r0 | (var_r6 & 0x7FFFFFFF);
        if (temp_r3_2 != 0) {
        goto block_5;
block_5:
    if (var_r6 >= 0) {
        goto block_7;
    }
    lbl_80386BE0 = 0x21;
    return (u32) &lbl_80385AA8;
block_7:
    var_r3 = var_r6 >> 0x14;
    if (var_r3 != 0) {
        goto block_15;
    }
    goto loop_10;
block_9:
    temp_r4 = var_r0 >> 0xBU;
    var_r0 <<= 0x15;
    var_r6 |= temp_r4;
    var_r3 -= 0x15;
loop_10:
    if (var_r6 == 0) {
        goto block_9;
    }
    var_r7 = 0;
    goto loop_13;
block_12:
    var_r6 *= 2;
    var_r7 += 1;
loop_13:
    if (!(var_r6 & 0x100000)) {
        goto block_12;
    }
    temp_r4_2 = var_r0 >> (0x20 - var_r7);
    var_r0 <<= var_r7;
    var_r3 -= var_r7 - 1;
    var_r6 |= temp_r4_2;
block_15:
    var_r5 = (var_r6 & 0xFFFFF) | 0x100000;
    if (!((var_r3 - 0x3FF) & 1)) {
        goto block_17;
    }
    temp_r4_3 = var_r0 >> 0x1FU;
    var_r0 *= 2;
    var_r5 += temp_r4_3 + var_r5;
block_17:
    var_r0_2 = var_r0 * 2;
    var_r9 = 0;
    var_r5_2 = var_r5 + ((var_r0 >> 0x1FU) + var_r5);
    var_r11 = 0;
    var_r10 = 0;
    var_r12 = 0;
    var_r6_2 = 0x200000;
    goto loop_21;
block_18:
    temp_r4_4 = var_r11 + var_r6_2;
    if (temp_r4_4 > var_r5_2) {
        goto block_32;
    }
    var_r11 = temp_r4_4 + var_r6_2;
    var_r5_2 -= temp_r4_4;
    var_r12 += var_r6_2;
block_20:
    temp_r4_5 = var_r0_2 >> 0x1FU;
    var_r0_2 *= 2;
    var_r6_2 = var_r6_2 >> 1U;
    var_r5_2 += temp_r4_5 + var_r5_2;
loop_21:
    if (var_r6_2 != 0) {
        goto block_18;
    }
    var_r6_3 = 0x80000000;
    goto loop_33;
block_23:
    temp_r7 = var_r11;
    temp_r8 = var_r9 + var_r6_3;
    if (var_r11 < var_r5_2) {
        goto block_26;
    }
    if (var_r11 != var_r5_2) {
        goto block_20;
    }
    if (temp_r8 > var_r0_2) {
        goto block_32;
    }
block_26:
    var_r9 = temp_r8 + var_r6_3;
    if ((u32) ((temp_r8 & 0x80000000) + 0x80000000) != 0U) {
        goto block_29;
    }
    if (var_r9 & 0x80000000) {
        goto block_29;
    }
    var_r11 += 1;
block_29:
    var_r5_2 -= temp_r7;
    if (var_r0_2 >= temp_r8) {
        goto block_31;
    }
    var_r5_2 -= 1;
block_31:
    var_r0_2 -= temp_r8;
    var_r10 += var_r6_3;
block_32:
    temp_r4_6 = var_r0_2 >> 0x1FU;
    var_r0_2 *= 2;
    var_r6_3 = var_r6_3 >> 1U;
    var_r5_2 += temp_r4_6 + var_r5_2;
loop_33:
    if (var_r6_3 != 0) {
        goto block_23;
    }
    if ((var_r5_2 | var_r0_2) == 0) {
        goto block_38;
    }
    sp10 = lbl_8038B678;
    sp10 = lbl_8038B678;
    if ((u32) (var_r10 + 0x10000) != 0xFFFF) {
        goto block_37;
    }
    var_r10 = 0;
    var_r12 += 1;
    goto block_38;
block_37:
    var_r10 += var_r10 & 1;
block_38:
    var_r5_3 = var_r10 >> 1U;
    if ((s32) (var_r12 & 1) != 1) {
        goto block_40;
    }
    var_r5_3 |= 0x80000000;
block_40:
    unksp14 = (unsigned char *) (var_r5_3);
    sp10 = (var_r12 >> 1) + 0x3FE00000 + (((s32) (var_r3 - 0x3FF) >> 1) << 0x14);
    return (u32) var_r3;
}
