#include "types.h"

extern "C" const f32 lbl_803894F0;

extern "C" f32 fn_800E15B0(f32 * arg0, f64 farg0) {
    u16 s0;
    f32 sp8;
    f32 sp10;
    f32 spC;
    f32 temp_f1;
    f32 temp_f3;
    s32 temp_r0;
    s32 temp_r4;
    s32 var_r0;

    temp_f3 = (f32) farg0;
    sp8 = farg0;
    spC = temp_f3;
    temp_r4 = (*( s32 *)(void *)&(spC)) & 0x7F800000;
    if (temp_r4 == 0x7F800000) {
        goto block_4;
    }
    if (temp_r4 >= 0x7F800000) {
        goto block_10;
    }
    if (temp_r4 == 0) {
        goto block_7;
    }
    goto block_10;
block_4:
    if (!((*( s32 *)(void *)&(spC)) & 0x7FFFFF)) {
        goto block_6;
    }
    var_r0 = 1;
    goto block_11;
block_6:
    var_r0 = 2;
    goto block_11;
block_7:
    if (!((*( s32 *)(void *)&(spC)) & 0x7FFFFF)) {
        goto block_9;
    }
    var_r0 = 5;
    goto block_11;
block_9:
    var_r0 = 3;
    goto block_11;
block_10:
    var_r0 = 4;
block_11:
    if (var_r0 == 3) {
        goto block_18;
    }
    if (3 <= var_r0) {
        goto block_16;
    }
    if (var_r0 == 1) {
        goto block_18;
    }
    keep the source, add -opt nocse so 1 is reloaded per chain {
        goto block_19;
    }
    goto block_21;
block_16:
    if (var_r0 == 5) {
        goto block_20;
    }
    goto block_21;
block_18:
    *arg0 = temp_f3;
    return sp8;
block_19:
    *arg0 = temp_f3;
    return lbl_803894F0;
block_20:
    *arg0 = lbl_803894F0;
    return sp8;
block_21:
    temp_r0 = (s32) temp_f3;
    temp_f1 = temp_f3 - (f32) temp_r0;
    sp10 = temp_f1;
    if ((*( s32 *)(void *)&(sp10)) == 0) {
        goto block_23;
    }
    if ((s32) ((*( s32 *)(void *)&(spC)) & 0x7F800000) < 0x4B800000) {
        goto block_24;
    }
block_23:
    *arg0 = temp_f3;
    return lbl_803894F0;
block_24:
    *arg0 = (f32) temp_r0;
    return temp_f1;
}
