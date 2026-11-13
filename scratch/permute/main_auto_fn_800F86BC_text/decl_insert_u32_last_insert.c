#include "types.h"
extern u32 saved_reg_r31;

extern f32 lbl_80389BA8;
extern f32 lbl_80389BB4;
extern const f32 lbl_80389BD4;

u32 fn_800F86BC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    f32 sp30;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    M2C_UNK sp10;
    f32 temp_f0;
    f32 temp_f30;
    u32 sp38;
    f32 var_f28;
    f32 var_f29;
    u32 var_r31;
    u32 b0;

    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 saved_reg_f28;
    u32 sp34;
    f32 temp_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x40) = (f64) saved_reg_f28;
    temp_f0 = M2C_FIELD(arg4, f32 *, 0x234);
    var_f28 = temp_f0;
    if (lbl_80389BA8 == temp_f0) {
        var_f29 = lbl_80389BA8;
        var_r31 = 1U;
        sp20 = M2C_FIELD(arg0, f32 *, 0);
        sp24 = M2C_FIELD(arg0, f32 *, 4);
        sp28 = M2C_FIELD(arg0, f32 *, 8);
    } else {
        var_r31 = 0U;
        sp20 = M2C_FIELD(arg4, f32 *, 0x80);
        sp24 = M2C_FIELD(arg4, f32 *, 0x84);
        sp28 = M2C_FIELD(arg4, f32 *, 0x88);
        var_f29 = M2C_FIELD(arg4, f32 *, 0x230);
    }
    temp_f30 = lbl_80389BD4;
    temp_f31 = lbl_80389BB4;
loop_8:
    if (var_f28 < temp_f31) {
        var_f28 += temp_f30;
        var_f29 += M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(M2C_BITWISE(f32, fn_800FA944(var_f28, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        sp20 = sp30;
        sp24 = sp34;
        sp28 = sp38;
        if (var_r31 != 0U) {
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (var_f29 != M2C_FIELD(arg4, f32 *, 0x230)) {
                goto loop_8;
            }
        } else {
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (var_f29 != (M2C_FIELD(arg4, f32 *, 0x230) + M2C_FIELD(arg4, f32 *, 0x228))) {
                goto loop_8;
            }
        }
    }
    M2C_FIELD(arg4, f32 *, 0x230) = var_f29;
    return M2C_BITWISE(u32, var_f28);
}
