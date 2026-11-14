#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2980;

u32 fn_8003B000(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, M2C_UNK arg_sp8) {
    u16 s0;
    u8 sp174;
    u8 sp74;
    u32 *sp70;
    M2C_UNK *sp6C;
    s32 sp68;
    f64 sp60;
    f64 sp58;
    f64 sp50;
    f64 sp48;
    f64 sp40;
    f64 sp38;
    f64 sp30;
    f64 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    s32 var_r3;
    u32 temp_r4;
    u32 temp_r4_2;
    u8 *var_r30;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 temp_r3;
    u8 temp_r3_2;

    __typeof__(fn_8009F630(M2C_FIELD(&lbl_802B2980, s32 *, 4), M2C_FIELD(&lbl_802B2980, s32 *, 8))) __m2c_bw1;
    __typeof__(fn_8015F49C(M2C_FIELD(&lbl_802B2980, s32 *, 4), M2C_FIELD(&lbl_802B2980, s32 *, 8))) __m2c_bw2;
    if (M2C_ERROR(/* Read from unset register $cr0_eq */)) {
        goto block_2;
    }
    sp28 = (f64) farg0;
    sp30 = (f64) farg1;
    sp38 = (f64) farg2;
    sp40 = (f64) farg3;
    sp48 = (f64) farg4;
    sp50 = (f64) farg5;
    sp58 = (f64) farg6;
    sp60 = (f64) farg7;
block_2:
    spC = M2C_ERROR(/* Read from unset register $r4 */);
    sp10 = M2C_ERROR(/* Read from unset register $r5 */);
    var_r30 = (u8 *)&lbl_802B2980 + 0x28;
    sp8 = arg0;
    sp14 = M2C_ERROR(/* Read from unset register $r6 */);
    sp18 = M2C_ERROR(/* Read from unset register $r7 */);
    sp1C = M2C_ERROR(/* Read from unset register $r8 */);
    sp20 = M2C_ERROR(/* Read from unset register $r9 */);
    sp24 = M2C_ERROR(/* Read from unset register $r10 */);
    sp68 = 0x01000000;
    sp6C = &arg_sp8;
    sp70 = &sp8;
    /* add `extern f32 fn_801F7400(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_801F7400(var_r30, (s32) arg0, (s32) &sp68);
    *(var_r30 + var_r3) = 0;
    if ((s32) M2C_FIELD(&lbl_802B2980, s32 *, 0) == 1) {
        goto loop_24;
    }
    if ((s32) M2C_FIELD(&lbl_802B2980, s32 *, 0) >= 1) {
        goto block_25;
    }
    if ((s32) M2C_FIELD(&lbl_802B2980, s32 *, 0) >= 0) {
        goto loop_14;
    }
    return (u32) var_r3;
block_7:
    var_r4 = &sp174;
    goto loop_9;
block_8:
    *var_r4 = temp_r3;
    var_r4 += 1;
    var_r30 += 1;
loop_9:
    temp_r3 = *var_r30;
    if ((s32) temp_r3 == 0xA) {
        goto block_11;
    }
    if ((s8) temp_r3 != 0) {
        goto block_8;
    }
block_11:
    *var_r4 = 0;
    __m2c_bw1 = (fn_8009F630(M2C_FIELD(&lbl_802B2980, s32 *, 4), M2C_FIELD(&lbl_802B2980, s32 *, 8)));
    temp_r4 = (u32) (u64) fn_8009F308((u32) &sp174, (*( f32 *)(void *)&__m2c_bw1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    if ((s32) *var_r30 != 0xA) {
        goto block_13;
    }
    var_r3 = M2C_FIELD(&lbl_802B2980, s32 *, 8);
    var_r30 += 1;
    M2C_FIELD(&lbl_802B2980, s32 *, 4) = (s32) M2C_FIELD(&lbl_802B2980, s32 *, 0x10);
    M2C_FIELD(&lbl_802B2980, s32 *, 8) = (s32) (var_r3 + 1);
    goto loop_14;
block_13:
    var_r3 = strlen((s32) &sp174, (s32) temp_r4);
    M2C_FIELD(&lbl_802B2980, s32 *, 4) = (s32) (M2C_FIELD(&lbl_802B2980, s32 *, 4) + var_r3);
loop_14:
    if ((s8) *var_r30 != 0) {
        goto block_7;
    }
    return (u32) var_r3;
block_17:
    var_r4_2 = &sp74;
    goto loop_19;
block_18:
    *var_r4_2 = temp_r3_2;
    var_r4_2 += 1;
    var_r30 += 1;
loop_19:
    temp_r3_2 = *var_r30;
    if ((s32) temp_r3_2 == 0xA) {
        goto block_21;
    }
    if ((s8) temp_r3_2 != 0) {
        goto block_18;
    }
block_21:
    *var_r4_2 = 0;
    __m2c_bw2 = (fn_8015F49C(M2C_FIELD(&lbl_802B2980, s32 *, 4), M2C_FIELD(&lbl_802B2980, s32 *, 8)));
    temp_r4_2 = (u32) (u64) fn_8015F4EC((*( f32 *)(void *)&__m2c_bw2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    if ((s32) *var_r30 != 0xA) {
        goto block_23;
    }
    var_r3 = M2C_FIELD(&lbl_802B2980, s32 *, 8);
    var_r30 += 1;
    M2C_FIELD(&lbl_802B2980, s32 *, 4) = (s32) M2C_FIELD(&lbl_802B2980, s32 *, 0x10);
    M2C_FIELD(&lbl_802B2980, s32 *, 8) = (s32) (var_r3 + 1);
    goto loop_24;
block_23:
    var_r3 = strlen((s32) &sp74, (s32) temp_r4_2);
    M2C_FIELD(&lbl_802B2980, s32 *, 4) = (s32) (M2C_FIELD(&lbl_802B2980, s32 *, 4) + var_r3);
loop_24:
    if ((s8) *var_r30 != 0) {
        goto block_17;
    }
block_25:
    return (u32) var_r3;
}
