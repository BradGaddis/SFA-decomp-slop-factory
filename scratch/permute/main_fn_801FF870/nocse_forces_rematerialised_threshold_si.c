#include "types.h"

extern const f64 lbl_8038B640;
extern f64 lbl_8038B648;

void fn_801FF870(u32 arg0, f32 farg0) {
    f64 sp10;
    u8 *unkspC;
    u8 *unksp14;
    s32 var_r4;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 var_r0;
    f64 sp8;                                        /* compiler-managed */
    u32 temp_r5_2;

    sp10 = (f64) farg0;
    temp_r5 = (*( s32 *)(void *)&(sp10));
    temp_r4 = temp_r5 & 0x7FF00000;
    sp8 = (f64) farg0;
    if (temp_r4 == 0x7FF00000) {
        goto block_4;
    }
    keep the source, add -opt nocse so 0x7FF00000 is reloaded per chain {
        goto block_12;
    }
    if (temp_r4 == 0) {
        goto block_8;
    }
    goto block_12;
block_4:
    if (temp_r5 & 0xFFFFF) {
        goto block_6;
    }
    if (unksp14 == 0) {
        goto block_7;
    }
block_6:
    var_r0 = 1;
    goto block_13;
block_7:
    var_r0 = 2;
    goto block_13;
block_8:
    if (temp_r5 & 0xFFFFF) {
        goto block_10;
    }
    if (unksp14 == 0) {
        goto block_11;
    }
block_10:
    var_r0 = 5;
    goto block_13;
block_11:
    var_r0 = 3;
    goto block_13;
block_12:
    var_r0 = 4;
block_13:
    if (var_r0 <= 2) {
        goto block_32;
    }
    if ((f32) lbl_8038B640 != farg0) {
        goto block_16;
    }
    return;
block_16:
    temp_r5_2 = (*( u32 *)(void *)&(sp8));
    var_r4 = (temp_r5_2 >> 0x14U) & 0x7FF;
    if (var_r4 != 0) {
        goto block_21;
    }
    if (((u32) unkspC | (temp_r5_2 & 0x7FFFFFFF)) != 0) {
        goto block_19;
    }
    return;
block_19:
    sp8 *= lbl_8038B648;
    var_r4 = (((*( u32 *)(void *)&(sp8)) >> 0x14U) & 0x7FF) - 0x36;
    if ((s32) arg0 >= 0xFFFF3CB0) {
        goto block_21;
    }
    return;
block_21:
    if (var_r4 != 0x7FF) {
        goto block_23;
    }
    return;
block_23:
    temp_r4_2 = var_r4 + arg0;
    if (temp_r4_2 <= 0x7FE) {
        goto block_25;
    }
    copysign((s32) arg0, temp_r4_2);
    return;
block_25:
    if (temp_r4_2 <= 0) {
        goto block_27;
    }
    sp8 = ((*( u32 *)(void *)&(sp8)) & 0x800FFFFF) | (temp_r4_2 << 0x14);
    return;
block_27:
    if (temp_r4_2 > -0x36) {
        goto block_31;
    }
    if ((s32) arg0 <= 0xC350) {
        goto block_30;
    }
    copysign((s32) arg0, 0x10000);
    return;
block_30:
    copysign((s32) arg0, 0x10000);
    return;
block_31:
    sp8 = ((*( u32 *)(void *)&(sp8)) & 0x800FFFFF) | ((temp_r4_2 + 0x36) << 0x14);
block_32:
    return;
}
