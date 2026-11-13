#include "types.h"

extern const f32 lbl_80389F60;
extern f32 lbl_80389F64;
extern const f32 lbl_80389F70;
extern f32 lbl_80389F80;
extern const f32 lbl_80389F84;

u32 fn_80106868(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u16 s0;
    f32 sp30;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    M2C_UNK sp10;
    f32 temp_f0;
    u32 saved_reg_f30;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f30;
    f32 var_f26;
    f32 var_f29;
    f32 var_f31;

    u32 saved_reg_f31;
    f32 temp_f0_2;
    u32 saved_reg_f29;
    u32 saved_reg_f28;
    u32 saved_reg_f27;
    u32 saved_reg_f26;
    u32 sp34;
    u32 sp38;
    u32 saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x50) = (f64) saved_reg_f27;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x60) = (f64) saved_reg_f26;
    temp_f0 = M2C_FIELD(arg4, f32 *, 0x1D0);
    var_f31 = temp_f0;
    if (lbl_80389F70 == temp_f0) {
        var_f29 = lbl_80389F70;
        sp20 = M2C_FIELD(arg0, f32 *, 0);
        sp24 = M2C_FIELD(arg0, f32 *, 4);
        sp28 = M2C_FIELD(arg0, f32 *, 8);
    } else {
        sp20 = M2C_FIELD(arg4, f32 *, 0x80);
        sp24 = M2C_FIELD(arg4, f32 *, 0x84);
        sp28 = M2C_FIELD(arg4, f32 *, 0x88);
        var_f29 = M2C_FIELD(arg4, f32 *, 0x1CC);
    }
    var_f26 = lbl_80389F80;
    temp_f30 = lbl_80389F64;
loop_10:
    if (var_f31 < temp_f30) {
        temp_f27 = var_f31;
        var_f31 += var_f26;
        temp_f28 = var_f29;
        var_f29 += M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(M2C_BITWISE(f32, fn_800FA944(var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (var_f29 == (M2C_FIELD(arg4, f32 *, 0x1CC) + M2C_FIELD(arg4, f32 *, 0x1C4))) {
            if (lbl_80389F84 != var_f26) {
                var_f29 = temp_f28;
                var_f31 = temp_f27;
                var_f26 *= lbl_80389F60;
                goto block_7;
            }
        } else {
block_7:
            temp_f0_2 = M2C_FIELD(arg4, f32 *, 0x1C8);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (var_f29 == temp_f0_2) {
                var_f29 = temp_f0_2;
                var_f31 = lbl_80389F64;
            } else {
                sp20 = sp30;
                sp24 = sp34;
                sp28 = sp38;
                goto loop_10;
            }
        }
    }
    M2C_FIELD(arg4, f32 *, 0x1CC) = var_f29;
    return M2C_BITWISE(u32, var_f31);
}
