#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" const f32 lbl_803894F0;

extern "C" u32 fn_800E15B0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f3;
    s32 temp_r0;
    s32 temp_r4;
    s32 var_r0;

    temp_f3 = (f32) farg0;
    *((s32 *) &sp8) = farg0;
    spC = temp_f3;
    temp_r4 = (*( s32 *)(void *)&(spC)) & 0x7F800000;
    if (temp_r4 == 0x7F800000) {
        goto block_4;
    }
    if (0x7F800000 <= temp_r4) {
        goto block_10;
    }
    if (!temp_r4) {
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
    if (var_r0 >= 3) {
        goto block_16;
    }
    if (var_r0 == 1) {
        goto block_18;
    }
    if (var_r0 >= 1) {
        goto block_19;
    }
    goto block_21;
block_16:
    if (var_r0 == 5) {
        goto block_20;
    }
    goto block_21;
block_18:
    M2C_FIELD(arg0, M2C_UNK *, 0) = temp_f3;
    return (*( u32 *)(void *)&(sp8));
block_19:
    M2C_FIELD(arg0, M2C_UNK *, 0) = temp_f3;
    return (*( u32 *)(void *)&(lbl_803894F0));
block_20:
    M2C_FIELD(arg0, M2C_UNK *, 0) = (f32) lbl_803894F0;
    return (*( u32 *)(void *)&(sp8));
block_21:
    temp_r0 = (s32) temp_f3;
    temp_f1 = temp_f3 - (f32) temp_r0;
    sp10 = temp_f1;
    if ((*( s32 *)(void *)&(sp10)) == 0) {
        goto block_23;
    }
    if ((s32) ((*( s32 *)(void *)&(sp8)) & 0x7F800000) < 0x4B800000) {
        goto block_24;
    }
block_23:
    M2C_FIELD(arg0, M2C_UNK *, 0) = temp_f3;
    return (*( u32 *)(void *)&(lbl_803894F0));
block_24:
    M2C_FIELD(arg0, M2C_UNK *, 0) = (f32) temp_r0;
    return (*( u32 *)(void *)&(temp_f1));
}
