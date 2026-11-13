#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B3A70;
__declspec(section ".data") extern s16 lbl_802B8270;
extern s16 lbl_80385D80;
extern s32 lbl_80385D84;
extern s32 lbl_80385D88;
extern s32 lbl_80385D8C;

void fn_800612E4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1) {
    s16 *var_r30;
    s16 temp_r31;
    s16 var_r0;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_r29;
    u32 var_r3;
    void *temp_r5;

    fn_80016560(3U, 1U, -0xF78U);
    var_r30 = &lbl_802B8270;
    var_r29 = 0;
loop_13:
    if (var_r29 < (s16) lbl_80385D80) {
        temp_r31 = *var_r30;
        lbl_80385D84 = -1;
        var_r3 = 0;
        lbl_80385D88 = -1;
        lbl_80385D8C = -1;
        if ((temp_r31 >= 0) && (temp_r31 < 0x200) && ((temp_r5 = (u8 *)&lbl_802B3A70 + (temp_r31 * 0x24), ((arg3 == 0) != 0)) || ((u32) M2C_FIELD(temp_r5, u32 *, 0xC) != arg3))) {
            temp_r4 = M2C_FIELD(temp_r5, s16 *, 0x1A) & arg4;
            if (!(temp_r4 & 0x3000) && (temp_r4 & 0xFFF)) {
                var_r3 = fn_80061478((u32) M2C_FIELD(temp_r5, s16 *, 0x18), M2C_FIELD(temp_r5, u32 *, 4), M2C_FIELD(temp_r5, u32 *, 8), arg0, arg1, 0U, farg0, farg1, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            }
        }
        if ((s32) var_r3 != 0) {
            lbl_80385D84 = (s32) temp_r31;
        }
        if ((s32) var_r3 != 0) {

        } else {
            var_r30 += 2;
            var_r29 += 1;
            goto loop_13;
        }
    }
    if (arg2 != 0) {
        M2C_FIELD(arg2, s16 *, 0) = (s16) lbl_80385D84;
        M2C_FIELD(arg2, s16 *, 4) = (s16) lbl_80385D88;
        if (((s32) lbl_80385D84 < 0) || ((s32) lbl_80385D84 >= 0x200) || (temp_r4_2 = lbl_80385D84 * 0x24, (((u32) *((u8 *)&lbl_802B3A70 + temp_r4_2) == 0U) != 0))) {
            var_r0 = -1;
        } else {
            var_r0 = M2C_FIELD(((u8 *)&lbl_802B3A70 + temp_r4_2), s16 *, 0x20);
        }
        M2C_FIELD(arg2, s16 *, 2) = var_r0;
    }
    fn_80016388(3U, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
}