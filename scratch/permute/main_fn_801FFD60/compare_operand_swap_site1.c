#include "types.h"
extern u32 saved_reg_r30;

extern f32 lbl_80385AA8;
extern s32 lbl_80386BE0;
extern const f64 lbl_8038B678;

extern M2C_UNK unkspC;
extern M2C_UNK unksp14;
u32 fn_801FFD60(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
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
    var_r6 = M2C_BITWISE(s32, sp8);
    var_r0 = unkspC;
    temp_r3_2 = (var_r6 & 0x7FF00000) + 0x80100000;
    if (temp_r3_2 == 0) {
        lbl_80386BE0 = 0x21;
        return temp_r3_2;
    }
    if (var_r6 <= 0) {
        temp_r3 = var_r0 | (var_r6 & 0x7FFFFFFF);
        if (temp_r3 == 0) {
            return temp_r3;
        }
        if (var_r6 < 0) {
            lbl_80386BE0 = 0x21;
            return (u32) &lbl_80385AA8;
        }
        goto block_7;
    }
block_7:
    var_r3 = var_r6 >> 0x14;
    if (var_r3 == 0) {
loop_10:
        if (var_r6 == 0) {
            temp_r4 = var_r0 >> 0xBU;
            var_r0 <<= 0x15;
            var_r6 |= temp_r4;
            var_r3 -= 0x15;
            goto loop_10;
        }
        var_r7 = 0;
loop_13:
        if (!(var_r6 & 0x100000)) {
            var_r6 *= 2;
            var_r7 += 1;
            goto loop_13;
        }
        temp_r4_2 = var_r0 >> (0x20 - var_r7);
        var_r0 <<= var_r7;
        var_r3 -= var_r7 - 1;
        var_r6 |= temp_r4_2;
    }
    var_r5 = (var_r6 & 0xFFFFF) | 0x100000;
    if ((var_r3 - 0x3FF) & 1) {
        temp_r4_3 = var_r0 >> 0x1FU;
        var_r0 *= 2;
        var_r5 += temp_r4_3 + var_r5;
    }
    var_r0_2 = var_r0 * 2;
    var_r9 = 0;
    var_r5_2 = var_r5 + ((var_r0 >> 0x1FU) + var_r5);
    var_r11 = 0;
    var_r10 = 0;
    var_r12 = 0;
    var_r6_2 = 0x200000;
loop_21:
    if (var_r6_2 != 0) {
        temp_r4_4 = var_r11 + var_r6_2;
        if (temp_r4_4 <= var_r5_2) {
            var_r11 = temp_r4_4 + var_r6_2;
            var_r5_2 -= temp_r4_4;
            var_r12 += var_r6_2;
        }
        temp_r4_5 = var_r0_2 >> 0x1FU;
        var_r0_2 *= 2;
        var_r6_2 = var_r6_2 >> 1U;
        var_r5_2 += temp_r4_5 + var_r5_2;
        goto loop_21;
    }
    var_r6_3 = 0x80000000;
loop_33:
    if (var_r6_3 != 0) {
        temp_r7 = var_r11;
        temp_r8 = var_r9 + var_r6_3;
        if ((var_r11 < var_r5_2) || ((var_r11 == var_r5_2) && (temp_r8 <= var_r0_2))) {
            var_r9 = temp_r8 + var_r6_3;
            if (((u32) ((temp_r8 & 0x80000000) + 0x80000000) == 0U) && !(var_r9 & 0x80000000)) {
                var_r11 += 1;
            }
            var_r5_2 -= temp_r7;
            if (temp_r8 > var_r0_2) {
                var_r5_2 -= 1;
            }
            var_r0_2 -= temp_r8;
            var_r10 += var_r6_3;
        }
        temp_r4_6 = var_r0_2 >> 0x1FU;
        var_r0_2 *= 2;
        var_r6_3 = var_r6_3 >> 1U;
        var_r5_2 += temp_r4_6 + var_r5_2;
        goto loop_33;
    }
    if ((var_r5_2 | var_r0_2) != 0) {
        sp10 = lbl_8038B678;
        sp10 = lbl_8038B678;
        if ((u32) (var_r10 + 0x10000) == -1U) {
            var_r10 = 0;
            var_r12 += 1;
        } else {
            var_r10 += var_r10 & 1;
        }
    }
    var_r5_3 = var_r10 >> 1U;
    if ((s32) (var_r12 & 1) == 1) {
        var_r5_3 |= 0x80000000;
    }
    unksp14 = var_r5_3;
    sp10 = (var_r12 >> 1) + 0x3FE00000 + (((s32) (var_r3 - 0x3FF) >> 1) << 0x14);
    return (u32) var_r3;
}
