#include "types.h"

__declspec(section ".data") extern s16 lbl_13_data_130;
__declspec(section ".data") extern s16 lbl_13_data_138;
__declspec(section ".data") extern f32 lbl_13_rodata_35C;
__declspec(section ".data") extern f32 lbl_13_rodata_360;

void fn_13_3BC0(u8 *arg0, s32 arg1, s32 arg2) {
    f32 temp_f1;
    f32 temp_f31;
    f32 temp_f31_2;
    s16 *var_r26;
    s16 *var_r28_2;
    s32 temp_r0;
    s32 var_r29;
    s32 var_r29_2;
    u32 temp_r4;
    u32 temp_r4_2;
    u8 *var_r26_2;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret;
    u8 *var_r27;
    u8 *var_r28;
    u8 *var_r27_2;

    __typeof__(fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */))) __m2c_bw1;
    if (!(M2C_FIELD(arg0, u8 *, 5) & 0x20)) {
        goto block_26;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA8) <= 0) {
        goto block_26;
    }
    fn_80070C78(arg0 + 0x80, arg1, arg2);
    __m2c_bw1 = (fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */)));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f1 == lbl_13_rodata_360) {
        goto block_26;
    }
    fn_8001FD28(arg0);
    fn_8015D214((s32) (arg0 + 0x40));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1 >= lbl_13_rodata_35C) {
        goto block_5;
    }
    fn_80162108();
    goto block_6;
block_5:
    fn_801621B0(M2C_FIELD(arg0, s32 *, 0xA8), M2C_ERROR(/* Read from unset register $r4 */));
block_6:
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x170);
    if (temp_r0 == 2) {
        goto block_16;
    }
    if (temp_r0 >= 2) {
        goto block_21;
    }
    if (temp_r0 >= 1) {
        goto block_10;
    }
    goto block_21;
block_10:
    temp_f31 = lbl_13_rodata_35C;
    var_r27 = arg0;
    var_r26 = &lbl_13_data_130;
    var_r28 = arg0 + 0x1B0;
    var_r29 = 0;
loop_11:
    fn_8015CD34();
    fn_80020318(var_r28);
    temp_ret = fn_8015D660(M2C_FIELD(var_r27, u32 *, 0x1E8), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    /* add `extern f32 fn_8015D484(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_8015D484(M2C_FIELD(var_r27, u32 *, 0x1E4), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r4 = (u32) (u64) fn_8015D2A4(M2C_FIELD(var_r27, u32 *, 0x1E0), (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_2)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1 != temp_f31) {
        goto block_13;
    }
    fn_80162108();
    goto block_14;
block_13:
    fn_801621B0((s32) *var_r26, (s32) temp_r4);
block_14:
    fn_8015CD98();
    var_r29 += 1;
    var_r27 += 0xC;
    var_r26 += 2;
    var_r28 += 0xC;
    if (var_r29 < 4) {
        goto loop_11;
    }
    goto block_21;
block_16:
    temp_f31_2 = lbl_13_rodata_35C;
    var_r27_2 = arg0;
    var_r28_2 = &lbl_13_data_138;
    var_r26_2 = arg0 + 0x1B0;
    var_r29_2 = 0;
loop_17:
    fn_8015CD34();
    fn_80020318(var_r26_2);
    temp_ret_3 = fn_8015D660(M2C_FIELD(var_r27_2, u32 *, 0x1D8), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_ret_4 = fn_8015D2A4(M2C_FIELD(var_r27_2, u32 *, 0x1D0), (u32) (u64) temp_ret_3, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_3)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r4_2 = (u32) (u64) fn_8015D484(M2C_FIELD(var_r27_2, u32 *, 0x1D4), (u32) (u64) temp_ret_4, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_4)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1 != temp_f31_2) {
        goto block_19;
    }
    fn_80162108();
    goto block_20;
block_19:
    fn_801621B0((s32) *var_r28_2, (s32) temp_r4_2);
block_20:
    fn_8015CD98();
    var_r29_2 += 1;
    var_r27_2 += 0xC;
    var_r28_2 += 2;
    var_r26_2 += 0xC;
    if (var_r29_2 < 2) {
        goto loop_17;
    }
block_21:
    fn_8001FCF0(arg0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x170) == 1) {
        goto block_23;
    }
    return;
block_23:
    fn_8015D8DC(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1 >= lbl_13_rodata_35C) {
        goto block_25;
    }
    fn_80162108();
    return;
block_25:
    fn_801621B0(0x609, M2C_ERROR(/* Read from unset register $r4 */));
block_26:
    return;
}
