#include "types.h"

s32 fn_801E9BFC(void) {
    M2C_UNK sp50;
    u32 sp10;
    s32 spC;
    s32 sp8;
    f32 var_f1;
    s32 var_r30;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;

    fn_801EE000();
    if ((s32) M2C_ERROR(/* Read from unset register $r3 */) <= 0) {
        return -1;
    }
    temp_ret = fn_801E9944((u32) &spC, (u32) &sp8);
    MWTRACE(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_801E9844(sp8, 0);
    /* add `extern f32 fn_801EDFC4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_801EDFC4((s32) &sp10, 0x40);
    if (temp_ret_2 == 0) {
        var_f1 = M2C_BITWISE(f32, fn_801E95B0((u32) sp8, (u32) &sp10, 0x40U));
        var_r30 = spC;
        if ((sp10 - 0x40) > 0) {
            MWTRACE(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            temp_ret_3 = fn_801EDFC4((s32) &sp50, sp10 - 0x40);
            if (temp_ret_3 == 0) {
                var_f1 = M2C_BITWISE(f32, fn_801E95B0((u32) sp8, (u32) &sp50, sp10));
            } else {
                var_f1 = M2C_BITWISE(f32, fn_801E98B4(var_r30, (s32) (u32) (u64) MWTRACE(M2C_BITWISE(f32, temp_ret_3), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))));
                var_r30 = -1;
            }
        }
    } else {
        var_f1 = M2C_BITWISE(f32, fn_801E98B4(temp_ret, (s32) (u32) (u64) MWTRACE(M2C_BITWISE(f32, temp_ret_2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))));
        var_r30 = -1;
    }
    MWTRACE(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return var_r30;
}
