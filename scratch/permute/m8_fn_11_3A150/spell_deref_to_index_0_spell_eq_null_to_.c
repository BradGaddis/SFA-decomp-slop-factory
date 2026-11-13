#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_1570;
__declspec(section ".data") extern f64 lbl_11_rodata_1578;
__declspec(section ".data") extern f64 lbl_11_rodata_1580;
extern f32 lbl_80385AA8;

void fn_11_3A150(void arg0[0], void *arg1) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    f32 var_f2;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    s32 temp_r3;
    s32 var_r0;

    fn_8015E904(&arg_sp20, arg1);
    var_f2 = (arg_sp20 * arg_sp20) + (arg_sp28 * arg_sp28);
    if (!(var_f2 > lbl_11_rodata_1570)) {
        goto block_2;
    }
    temp_f1 = __frsqrte(var_f2);
    temp_f1_2 = lbl_11_rodata_1578 * temp_f1 * -(((f64) var_f2 * (temp_f1 * temp_f1)) - lbl_11_rodata_1580);
    temp_f1_3 = lbl_11_rodata_1578 * temp_f1_2 * -(((f64) var_f2 * (temp_f1_2 * temp_f1_2)) - lbl_11_rodata_1580);
    var_f2 = (f32) ((f64) var_f2 * (lbl_11_rodata_1578 * temp_f1_3 * -(((f64) var_f2 * (temp_f1_3 * temp_f1_3)) - lbl_11_rodata_1580)));
    goto block_17;
block_2:
    if (!(var_f2 < lbl_11_rodata_1570)) {
        goto block_4;
    }
    var_f2 = lbl_80385AA8;
    goto block_17;
block_4:
    arg_sp10 = var_f2;
    temp_r3 = (*( s32 *)(void *)&(arg_sp10)) & 0x7F800000;
    if (temp_r3 == 0x7F800000) {
        goto block_8;
    }
    if (temp_r3 >= 0x7F800000) {
        goto block_14;
    }
    if (!temp_r3) {
        goto block_11;
    }
    goto block_14;
block_8:
    if (!((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF)) {
        goto block_10;
    }
    var_r0 = 1;
    goto block_15;
block_10:
    var_r0 = 2;
    goto block_15;
block_11:
    if (!((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF)) {
        goto block_13;
    }
    var_r0 = 5;
    goto block_15;
block_13:
    var_r0 = 3;
    goto block_15;
block_14:
    var_r0 = 4;
block_15:
    if (var_r0 != 1) {
        goto block_17;
    }
    var_f2 = lbl_80385AA8;
block_17:
    M2C_FIELD(arg0, u32 *, 0) = fn_8015F1BC(-arg_sp24, var_f2, M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(arg0, u32 *, 4) = fn_8015F1BC(arg_sp20, arg_sp28, M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(arg0, s32 *, 8) = 0;
    return;
}
