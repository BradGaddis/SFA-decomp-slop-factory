#include "types.h"

extern const f64 lbl_8038B640;
extern f64 lbl_8038B648;

void fn_801FF870(u32 arg0, f32 farg0) {
    f64 sp10;
    u8 *unkspC;
    u8 *unksp14;
    f64 sp8;                                        /* compiler-managed */
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 var_r0;
    s32 var_r4;
    u32 temp_r5_2;

    sp10 = (f64) farg0;
    temp_r5 = (*( s32 *)(void *)&(sp10));
    temp_r4 = temp_r5 & ~0x800FFFFF;
    sp8 = (f64) farg0;
    if (temp_r4 != 0x7FF00000) {
        if (temp_r4 < 0x7FF00000) {
            if (temp_r4 != 0) {
                goto block_12;
            }
            if ((temp_r5 & 0xFFFFF) || (unksp14 != 0)) {
                var_r0 = 5;
            } else {
                var_r0 = 3;
            }
        } else {
block_12:
            var_r0 = 4;
        }
    } else if ((temp_r5 & 0xFFFFF) || (unksp14 != 0)) {
        var_r0 = 1;
    } else {
        var_r0 = 2;
    }
    if (var_r0 > 2) {
        if ((f32) lbl_8038B640 == farg0) {
            return;
        }
        temp_r5_2 = (*( u32 *)(void *)&(sp8));
        var_r4 = (temp_r5_2 >> 0x14U) & 0x7FF;
        if (var_r4 == 0) {
            if (((u32) unkspC | (temp_r5_2 & 0x7FFFFFFF)) == 0) {
                return;
            }
            sp8 *= lbl_8038B648;
            var_r4 = (((*( u32 *)(void *)&(sp8)) >> 0x14U) & 0x7FF) - 0x36;
            if ((s32) arg0 < 0xFFFF3CB0) {
                return;
            }
            goto block_21;
        }
block_21:
        if (var_r4 == 0x7FF) {
            return;
        }
        temp_r4_2 = var_r4 + arg0;
        if (temp_r4_2 > 0x7FE) {
            copysign((s32) arg0, temp_r4_2);
            return;
        }
        if (temp_r4_2 > 0) {
            sp8 = ((*( u32 *)(void *)&(sp8)) & 0x800FFFFF) | (temp_r4_2 << 0x14);
            return;
        }
        if (temp_r4_2 <= -0x36) {
            if ((s32) arg0 > 0xC350) {
                copysign((s32) arg0, 0x10000);
                return;
            }
            copysign((s32) arg0, 0x10000);
            return;
        }
        sp8 = ((*( u32 *)(void *)&(sp8)) & 0x800FFFFF) | ((temp_r4_2 + 0x36) << 0x14);
    }
}
