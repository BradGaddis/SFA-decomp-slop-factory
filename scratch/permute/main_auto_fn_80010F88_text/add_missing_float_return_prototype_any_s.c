#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern const f32 lbl_80386C50;

u32 fn_80010F88(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r3;

    var_r3 = 0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 >= 9) {
        goto block_4;
    }
    if (6 <= temp_r0) {
        goto block_8;
    }
    if (temp_r0 >= 2) {
        goto block_7;
    }
    goto block_17;
block_4:
    if (temp_r0 >= 0xF) {
        goto block_17;
    }
    if (temp_r0 >= 0xC) {
        goto block_14;
    }
    goto block_15;
block_7:
    var_r3 = 0x10003A53;
    goto block_17;
block_8:
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 2) {
        goto block_13;
    }
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) >= 2) {
        goto block_16;
    }
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) >= 1) {
        goto block_12;
    }
    goto block_14;
block_12:
    goto block_14;
block_13:
block_14:
    var_r3 = 0x10003317;
    goto block_17;
block_15:
    var_r3 = 0x10003319;
    goto block_17;
block_16:
    var_r3 = 0x10003318;
block_17:
    if (var_r3 == 0) {
        goto block_19;
    }
    var_r3 = fn_800A12A8((u32) var_r3, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), 0U, 0U, M2C_FIELD(arg0, f32 *, 0x68), lbl_80386C50, lbl_80386C50);
block_19:
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0_2 >= 6) {
        goto block_23;
    }
    if (temp_r0_2 >= 4) {
        goto block_22;
    }
    return (u32) var_r3;
block_22:
    /* add `extern f32 fn_800A1160(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_800A1160(0x10003A54U, 0x10U, 0x167U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_FIELD(arg0, f32 *, 0x70) * M2C_FIELD(arg0, f32 *, 0x68), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
block_23:
    return (u32) var_r3;
}
