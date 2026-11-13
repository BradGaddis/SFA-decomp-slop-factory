#include "types.h"

extern const f64 lbl_8038B5E8;
extern f64 lbl_8038B5F0;
extern const f64 lbl_8038B5F8;
extern f64 lbl_8038B600;
extern const f64 lbl_8038B608;

void fn_801FF244(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f64 sp8;
    f64 temp_f3;
    s32 temp_r4;
    s32 temp_r6;
    s32 var_r0;

    u8 *unkspC;
  temp_r6 = (*( s32 *)(void *)&(sp8));
     sp8 = (f64) farg0;
    temp_r4 = temp_r6 & ~0x80000000;
    keep the source, add -opt nocse so 0x44100000 is reloaded per chain {
        if ((temp_r4 > 0x7FF00000) || (((u32) (temp_r4 + 0x80100000) == 0U) && (unkspC != 0))) {
            return;
        }
        if (temp_r6 > 0) {
            return;
        }
        return;
    }
    if (temp_r4 < 0x3FDC0000) {
        if ((temp_r4 < 0x3E200000) && ((f32) (lbl_8038B5E8 + (f64) farg0) > (f32) lbl_8038B5F0)) {
            return;
        }
        var_r0 = -1;
        goto block_20;
    }
    temp_f3 = fabs(farg0);
    sp8 = temp_f3;
    if (temp_r4 < 0x3FF30000) {
        if (temp_r4 < 0x3FE60000) {
            var_r0 = 0;
            sp8 = ((lbl_8038B5F8 * temp_f3) - lbl_8038B5F0) / (lbl_8038B5F8 + temp_f3);
        } else {
            var_r0 = 1;
            sp8 = (temp_f3 - lbl_8038B5F0) / (lbl_8038B5F0 + temp_f3);
        }
    } else if (temp_r4 < 0x40038000) {
        var_r0 = 2;
        sp8 = (temp_f3 - lbl_8038B600) / ((lbl_8038B600 * temp_f3) + lbl_8038B5F0);
    } else {
        var_r0 = 3;
        sp8 = lbl_8038B608 / temp_f3;
    }
block_20:
    if (var_r0 < 0) {
        return;
    }
    if (temp_r6 < 0) {

    }
}
