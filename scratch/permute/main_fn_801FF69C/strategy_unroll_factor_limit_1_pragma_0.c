#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f64 lbl_8038B628;
extern f64 lbl_8038B630;

void fn_801FF69C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    u8 *unkspC;
    f64 sp8;                                        /* compiler-managed */
    s32 temp_r4;
    u32 temp_r0;
    s32 temp_r7;
    u32 temp_r4_2;
    u32 var_r5;
    u32 var_r6;

    sp8 = (f64) farg0;
    var_r5 = (*( u32 *)(void *)&(sp8));
    var_r6 = (unsigned int) (unkspC);
    temp_r7 = ((var_r5 >> 0x14U) & 0x7FF) - 0x3FF;
    if (temp_r7 < 0x14) {
        if (temp_r7 < 0) {
            if ((f32) (lbl_8038B628 + (f64) farg0) > (f32) lbl_8038B630) {
                if ((s32) var_r5 >= 0) {
                    var_r6 = 0;
                    var_r5 = 0;
                } else if (((var_r5 & 0x7FFFFFFF) | var_r6) != 0) {
                    var_r5 = 0xBFF00000;
                    var_r6 = 0;
                }
            }
            goto block_26;
        }
        temp_r4 = 0xFFFFF >> temp_r7;
        if ((var_r6 | (var_r5 & temp_r4)) == 0) {
            return;
        }
        if ((f32) (lbl_8038B628 + (f64) farg0) > (f32) lbl_8038B630) {
            if ((s32) var_r5 < 0) {
                var_r5 += 0x100000 >> temp_r7;
            }
            var_r5 &= ~temp_r4;
            var_r6 = 0;
        }
        goto block_26;
    }
    if (temp_r7 > 0x33) {
        if (temp_r7 == 0x400) {

        }
    } else {
        temp_r4_2 = -1U >> (temp_r7 - 0x14);
        if (!(temp_r4_2 & var_r6)) {
            return;
        }
        if ((f32) (lbl_8038B628 + (f64) farg0) > (f32) lbl_8038B630) {
            if ((s32) var_r5 < 0) {
                if (temp_r7 == 0x14) {
                    var_r5 += 1;
                } else {
                    temp_r0 = var_r6 + (1 << (0x34 - temp_r7));
                    if (temp_r0 < var_r6) {
                        var_r5 += 1;
                    }
                    var_r6 = temp_r0;
                }
            }
            var_r6 &= ~temp_r4_2;
        }
block_26:
        sp8 = var_r5;
        unkspC = (unsigned char *) (var_r6);
    }
}
