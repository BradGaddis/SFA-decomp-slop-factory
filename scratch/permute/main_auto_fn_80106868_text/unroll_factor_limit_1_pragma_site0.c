#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_80389F60;
extern f32 lbl_80389F64;
extern const f32 lbl_80389F70;
extern f32 lbl_80389F80;
extern const f32 lbl_80389F84;

u32 fn_80106868(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f30;
    f32 var_f26;
    f32 var_f29;
    f32 var_f31;

    f32 __m2c_bw1;
    temp_f0 = M2C_FIELD(arg4, f32 *, 0x1D0);
    var_f31 = temp_f0;
    if (lbl_80389F70 != temp_f0) {
        goto block_2;
    }
    var_f29 = lbl_80389F70;
    arg_sp20 = M2C_FIELD(arg0, f32 *, 0);
    arg_sp24 = M2C_FIELD(arg0, f32 *, 4);
    arg_sp28 = M2C_FIELD(arg0, f32 *, 8);
    goto block_3;
block_2:
    arg_sp20 = M2C_FIELD(arg4, f32 *, 0x80);
    arg_sp24 = M2C_FIELD(arg4, f32 *, 0x84);
    arg_sp28 = M2C_FIELD(arg4, f32 *, 0x88);
    var_f29 = M2C_FIELD(arg4, f32 *, 0x1CC);
block_3:
    var_f26 = lbl_80389F80;
    temp_f30 = lbl_80389F64;
    goto loop_10;
block_4:
    temp_f27 = var_f31;
    var_f31 += var_f26;
    temp_f28 = var_f29;
    fn_800FA944(&arg_sp30, (void *) arg0, (void *) arg1, (void *) arg2, (void *) arg3, M2C_ERROR(/* Read from unset register $r8 */));
    fn_8015E8A8(&arg_sp10, &arg_sp30, &arg_sp20);
    __m2c_bw1 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    var_f29 += (*( f32 *)(void *)&__m2c_bw1);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (var_f29 != (M2C_FIELD(arg4, f32 *, 0x1CC) + M2C_FIELD(arg4, f32 *, 0x1C4))) {
        goto block_7;
    }
    if (lbl_80389F84 == var_f26) {
        goto block_11;
    }
    var_f29 = temp_f28;
    var_f31 = temp_f27;
    var_f26 *= lbl_80389F60;
block_7:
    temp_f0_2 = M2C_FIELD(arg4, f32 *, 0x1C8);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (var_f29 != temp_f0_2) {
        goto block_9;
    }
    var_f29 = temp_f0_2;
    var_f31 = lbl_80389F64;
    goto block_11;
block_9:
    arg_sp20 = arg_sp30;
    arg_sp24 = arg_sp34;
    arg_sp28 = arg_sp38;
loop_10:
    if (var_f31 < temp_f30) {
        goto block_4;
    }
block_11:
    M2C_FIELD(arg4, f32 *, 0x1CC) = var_f29;
    return (*( u32 *)(void *)&(var_f31));
}