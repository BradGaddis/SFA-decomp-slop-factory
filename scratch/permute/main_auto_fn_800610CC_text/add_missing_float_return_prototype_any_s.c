#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B3A70;
__declspec(section ".data") extern s16 lbl_802B8270;
extern s16 lbl_80385D80;
extern s32 lbl_80385D84;
extern s32 lbl_80385D88;
extern s32 lbl_80385D8C;
extern const f32 lbl_80387DA0;
extern const f32 lbl_80387DA4;
extern const f32 lbl_80387DB0;
extern f32 lbl_80387DB4;

void fn_800610CC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u16 s0;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 var_f30;
    s16 *var_r28;
    s16 temp_r29;
    s16 var_r0;
    s32 temp_r4;
    s32 var_r30;
    u32 var_r3;
    s32 temp_r4_2;
    void *temp_r5;

    temp_f4 = M2C_FIELD(arg1, f32 *, 4) - M2C_FIELD(arg0, f32 *, 4);
    temp_f5 = M2C_FIELD(arg1, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0);
    temp_f3 = M2C_FIELD(arg1, f32 *, 8) - M2C_FIELD(arg0, f32 *, 8);
    temp_f1 = (temp_f3 * temp_f3) + ((temp_f5 * temp_f5) + (temp_f4 * temp_f4));
    if (temp_f1 > lbl_80387DB0) {
        temp_f0 = (f32) __frsqrte(temp_f1);
        var_f30 = __fres(temp_f0);
        sp8 = temp_f5 * temp_f0;
        spC = temp_f4 * temp_f0;
        sp10 = temp_f3 * temp_f0;
    } else {
        sp8 = lbl_80387DA4;
        var_f30 = lbl_80387DA0;
        spC = lbl_80387DB4;
        sp10 = lbl_80387DA4;
    }
    fn_80016560(3U, 1U, -0xF78U);
    var_r28 = &lbl_802B8270;
    var_r30 = 0;
loop_16:
    if (var_r30 < (s16) lbl_80385D80) {
        temp_r29 = *var_r28;
        lbl_80385D84 = -1;
        var_r3 = 0;
        lbl_80385D88 = -1;
        lbl_80385D8C = -1;
        if ((temp_r29 >= 0) || (temp_r29 < 0x200) && ((temp_r5 = (u8 *)&lbl_802B3A70 + (temp_r29 * 0x24), ((arg3 == 0) != 0)) || ((u32) M2C_FIELD(temp_r5, u32 *, 0xC) != arg3))) {
            temp_r4 = M2C_FIELD(temp_r5, s16 *, 0x1A) & arg4;
            if (!(temp_r4 & 0x3000) && (temp_r4 & 0xFFF)) {
                /* add `extern f32 fn_80061478(s32);` at file scope if retail shows a bare `bl` with no conversion */
                var_r3 = fn_80061478((u32) M2C_FIELD(temp_r5, s16 *, 0x18), M2C_FIELD(temp_r5, u32 *, 4), M2C_FIELD(temp_r5, u32 *, 8), arg0, (u32) &sp8, 0U, farg0, var_f30, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            }
        }
        if ((s32) var_r3 != 0) {
            lbl_80385D84 = (s32) temp_r29;
        }
        if ((s32) var_r3 != 0) {

        } else {
            var_r28 += 2;
            var_r30 += 1;
            goto loop_16;
        }
    }
    if (arg2 != 0) {
        M2C_FIELD(arg2, s16 *, 0) = (s16) lbl_80385D84;
        M2C_FIELD(arg2, s16 *, 4) = (s16) lbl_80385D88;
        if (((s32) lbl_80385D84 < 0) || ((s32) lbl_80385D84 >= 0x200) || (temp_r4_2 = lbl_80385D84 * 0x24, (((s32) *((u8 *)&lbl_802B3A70 + temp_r4_2) == 0U) != 0))) {
            var_r0 = -1;
        } else {
            var_r0 = M2C_FIELD(((u8 *)&lbl_802B3A70 + temp_r4_2), s16 *, 0x20);
        }
        M2C_FIELD(arg2, s16 *, 2) = var_r0;
    }
    fn_80016388(3U, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
}
