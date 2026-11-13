#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80219DB0;

u32 fn_801AE698(u32 arg0, u32 arg1, u32 arg2) {
    u32 sp30;
    s32 sp2C;
    u32 sp28;
    u32 sp20;
    s32 sp1C;
    u32 sp18;
    u32 sp14;
    u32 sp10;
    M2C_UNK spC;
    s32 sp8;
    f32 var_f1;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 var_r28;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r4;

    u32 saved_reg_r28;
    var_r28 = saved_reg_r28;
    if (((s32) M2C_FIELD(arg0, s32 *, 0x28) != 1) || (temp_r0 = M2C_FIELD(arg0, u32 *, 0x2C), ((temp_r0 == 0U) != 0))) {
        var_r3 = 0;
    } else {
        sp28 = temp_r0;
        sp2C = M2C_FIELD(arg0, s32 *, 0x30);
        fn_801AA628((u32) &sp28, (u32) ((u8 *)&lbl_80219DB0 + 0xF8), (u32) ((u8 *)&lbl_80219DB0 + 0x100), (u32) &sp30);
        var_r3 = sp30;
    }
    if (var_r3 == 0) {
        var_r4 = 0;
        var_r28 = 0x7FFFFFFF;
    } else {
        var_f1 = M2C_BITWISE(f32, fn_801F9520(var_r3, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        if (((s32) M2C_FIELD(arg0, s32 *, 0x28) != 1) || (temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x2C), ((temp_r0_2 == 0U) != 0))) {
            var_r3_2 = 0U;
        } else {
            sp18 = temp_r0_2;
            sp1C = M2C_FIELD(arg0, s32 *, 0x30);
            var_f1 = M2C_BITWISE(f32, fn_801AA628((u32) &sp18, (u32) ((u8 *)&lbl_80219DB0 + 0x10C), (u32) ((u8 *)&lbl_80219DB0 + 0x100), (u32) &sp20));
            var_r3_2 = sp20;
        }
        if (var_r3_2 == 0U) {
            var_r4 = 0x7FFFFFFF;
        } else {
            fn_801F9520(var_r3_2 + (sp8 * arg1), var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            var_r4 = sp10;
            var_r28 = sp14;
        }
    }
    return fn_801AE208(arg0, var_r4, var_r28, arg2, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
}
