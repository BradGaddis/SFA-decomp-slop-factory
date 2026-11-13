#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B3A70;
__declspec(section ".data") extern s16 lbl_802B8270;
extern s16 lbl_80385D80;
extern s32 lbl_80385D84;
extern s32 lbl_80385D88;
extern s32 lbl_80385D8C;

u32 fn_800612E4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1) {
    s16 *var_r30;
    s16 temp_r31;
    s16 var_r0;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_r29;
    u32 var_r28;
    u32 var_r3;
    void *__restrict temp_r5;

    fn_80016560(3U, 1U, -0xF78U);
    var_r28 = 0;
    var_r30 = &lbl_802B8270;
    var_r29 = 0;
    goto loop_13;
block_1:
    temp_r31 = *var_r30;
    lbl_80385D84 = -1;
    var_r3 = 0;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1;
    if (temp_r31 < 0) {
        goto block_8;
    }
    if (temp_r31 >= 0x200) {
        goto block_8;
    }
    temp_r5 = (u8 *)&lbl_802B3A70 + (temp_r31 * 0x24);
    if (arg3 == 0) {
        goto block_5;
    }
    if ((u32) M2C_FIELD(temp_r5, u32 *, 0xC) == arg3) {
        goto block_8;
    }
block_5:
    temp_r4 = M2C_FIELD(temp_r5, s16 *, 0x1A) & arg4;
    if (temp_r4 & 0x3000) {
        goto block_8;
    }
    if (!(temp_r4 & 0xFFF)) {
        goto block_8;
    }
    var_r3 = fn_80061478((u32) M2C_FIELD(temp_r5, s16 *, 0x18), M2C_FIELD(temp_r5, u32 *, 4), M2C_FIELD(temp_r5, u32 *, 8), arg0, arg1, 0U, farg0, farg1, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
block_8:
    if ((s32) var_r3 == 0) {
        goto block_10;
    }
    lbl_80385D84 = (s32) temp_r31;
block_10:
    if ((s32) var_r3 == 0) {
        goto block_12;
    }
    var_r28 = 1;
    goto block_14;
block_12:
    var_r30 += 2;
    var_r29 += 1;
loop_13:
    if (var_r29 < (s16) lbl_80385D80) {
        goto block_1;
    }
block_14:
    if (arg2 == 0) {
        goto block_21;
    }
    M2C_FIELD(arg2, s16 *, 0) = (s16) lbl_80385D84;
    M2C_FIELD(arg2, s16 *, 4) = (s16) lbl_80385D88;
    if ((s32) lbl_80385D84 < 0) {
        goto block_18;
    }
    if ((s32) lbl_80385D84 >= 0x200) {
        goto block_18;
    }
    temp_r4_2 = lbl_80385D84 * 0x24;
    if ((u32) *((u8 *)&lbl_802B3A70 + temp_r4_2) != 0U) {
        goto block_19;
    }
block_18:
    var_r0 = -1;
    goto block_20;
block_19:
    var_r0 = M2C_FIELD(((u8 *)&lbl_802B3A70 + temp_r4_2), s16 *, 0x20);
block_20:
    M2C_FIELD(arg2, s16 *, 2) = var_r0;
block_21:
    fn_80016388(3U, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    return var_r28;
}
