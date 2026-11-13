#include "types.h"

extern M2C_UNK fragmentinfo_80384CC0;

u32 fn_801F14E8(u32 arg0) {
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r6_2;
    s32 var_r10;
    s32 var_r10_2;
    u16 *temp_r6_3;
    u16 temp_r3;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_r6;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r8;
    u8 *temp_r7;
    void *var_r3_3;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 *var_r7;

    var_r3_2 = arg0;
    *((u8 *)0) = 0;
    M2C_FIELD(((u8 *)0), s32 *, 8) = 0;
    if ((s32) M2C_FIELD(&fragmentinfo_80384CC0, s32 *, 8) == 0) {
        goto block_7;
    }
    var_r5 = M2C_FIELD(&fragmentinfo_80384CC0, void **, 0);
loop_2:
    temp_r0 = M2C_FIELD(var_r5, u32 *, 0xC);
    if (!(temp_r0 == 0U)) {
        return var_r3;
    }
        goto block_7;
        }
        temp_r6 = M2C_FIELD(var_r5, u32 *, 8);
        if (var_r3_2 < temp_r6) {
        goto block_6;
        }
        if (var_r3_2 >= (u32) (temp_r6 + temp_r0)) {
        goto block_6;
        }
        var_r10 = 1;
        sp8 = M2C_FIELD(var_r5, s32 *, 0);
        spC = M2C_FIELD(var_r5, s32 *, 4);
        sp10 = 0;
        sp14 = 0;
        sp18 = 0;
        sp1C = 0;
        sp20 = M2C_FIELD(&fragmentinfo_80384CC0, s32 *, 4);
        sp24 = M2C_FIELD(&fragmentinfo_80384CC0, s32 *, 8);
        goto block_8;
        block_6:
        var_r5 += 0x10;
        goto loop_2;
        block_7:
        var_r10 = 0;
        block_8:
        if (var_r10 == 0) {
        goto block_32;
        }
        var_r10_2 = 0;
        M2C_FIELD(((u8 *)0), s32 *, 0xC) = sp10;
        temp_r0_2 = var_r3_2 - sp10;
        M2C_FIELD(((u8 *)0), s32 *, 0x10) = sp18;
        M2C_FIELD(((u8 *)0), s32 *, 0x14) = sp20;
        var_r3_2 = (spC - sp8) / 12;
        var_r8 = (spC - sp8) / 12;
        loop_10:
        if (var_r10_2 > (s32) var_r8) {
        goto block_32;
        }
        temp_r5 = var_r10_2 + var_r8;
        temp_r6_2 = (s32) ((temp_r5 >> 0x1FU) + temp_r5) >> 1;
        var_r3_2 = temp_r6_2 * 0xC;
        temp_r7 = (unsigned char *) (sp8 + var_r3_2);
        temp_r5_2 = M2C_FIELD(temp_r7, u32 *, 0);
        if (temp_r0_2 >= temp_r5_2) {
        goto block_13;
        }
        var_r8 = temp_r6_2 - 1;
        goto loop_10;
        block_13:
        var_r3_2 = temp_r5_2 + (M2C_FIELD(temp_r7, u32 *, 4) & 0x7FFFFFFF);
        if (temp_r0_2 <= var_r3_2) {
        goto block_15;
        }
        var_r10_2 = temp_r6_2 + 1;
        goto loop_10;
        block_15:
        M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) (sp10 + temp_r5_2);
        if (((u32) M2C_FIELD(temp_r7, u32 *, 4) >> 0x1FU) == 0) {
        goto block_17;
        }
        var_r3_3 = temp_r7 + 8;
        goto block_18;
        block_17:
        var_r3_3 = (void *) (sp18 + M2C_FIELD(temp_r7, s32 *, 8));
        block_18:
        *((u8 *)0) = (unsigned char) (var_r3_3);
        temp_r6_3 = (unsigned short *) (*((u8 *)0));
        temp_r0_3 = temp_r0_2 - M2C_FIELD(temp_r7, u32 *, 0);
        var_r3 = ((u16) *temp_r6_3 >> 3U) & 1;
        if (var_r3 == 0) {
        goto block_26;
        }
        var_r7 = (unsigned char *) (temp_r6_3 + 4);
        goto loop_24;
        block_20:
        var_r3 = temp_r5_3 + (M2C_FIELD(var_r7, u16 *, 4) * 4);
        if (temp_r5_3 > temp_r0_3) {
        goto block_23;
        }
        if (var_r3 < temp_r0_3) {
        goto block_23;
        }
        M2C_FIELD(((u8 *)0), void **, 8) = (void *) (temp_r6_3 + M2C_FIELD(var_r7, u16 *, 6));
        return var_r3;
        block_23:
        var_r7 += 8;
        loop_24:
        temp_r5_3 = M2C_FIELD(var_r7, u32 *, 0);
        if (temp_r5_3 != 0U) {
        goto block_20;
block_26:
    var_r5_2 = (unsigned char *) (temp_r6_3 + 2);
    goto loop_31;
block_27:
    if (var_r3_2 > temp_r0_3) {
        goto block_30;
    }
    temp_r3 = M2C_FIELD(var_r5_2, u16 *, 2);
    if (temp_r3 < temp_r0_3) {
        goto block_30;
    }
    M2C_FIELD(((u8 *)0), void **, 8) = (void *) (temp_r6_3 + M2C_FIELD(var_r5_2, u16 *, 4));
    return (u32) temp_r3;
block_30:
    var_r5_2 += 6;
loop_31:
    var_r3_2 = (u32) M2C_FIELD(var_r5_2, u16 *, 0);
    if (var_r3_2 != 0) {
        goto block_27;
    }
block_32:
    return var_r3_2;
}
