#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_80389BA8;
extern f32 lbl_80389BB4;
extern f32 lbl_80389BD4;

u32 fn_800F86BC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    f32 temp_f0;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f28;
    f32 var_f29;
    u32 var_r31;

    temp_f0 = M2C_FIELD(arg4, f32 *, 0x234);
    var_f28 = temp_f0;
    if (lbl_80389BA8 != temp_f0) {
        goto block_2;
    }
    var_f29 = lbl_80389BA8;
    var_r31 = 1U;
    arg_sp20 = M2C_FIELD(arg0, f32 *, 0);
    arg_sp24 = M2C_FIELD(arg0, f32 *, 4);
    arg_sp28 = M2C_FIELD(arg0, f32 *, 8);
    goto block_3;
block_2:
    var_r31 = 0U;
    arg_sp20 = M2C_FIELD(arg4, f32 *, 0x80);
    arg_sp24 = M2C_FIELD(arg4, f32 *, 0x84);
    arg_sp28 = M2C_FIELD(arg4, f32 *, 0x88);
    var_f29 = M2C_FIELD(arg4, f32 *, 0x230);
block_3:
    temp_f30 = lbl_80389BD4;
    temp_f31 = lbl_80389BB4;
    goto loop_8;
block_4:
    var_f28 += temp_f30;
    fn_800FA944(&arg_sp30, (void *) arg0, (void *) arg1, (void *) arg2, (void *) arg3, M2C_ERROR(/* Read from unset register $r8 */));
    fn_8015E8A8(&arg_sp10, &arg_sp30, &arg_sp20);
    var_f29 += M2C_BITS_F32(fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    arg_sp20 = arg_sp30;
    arg_sp24 = arg_sp34;
    arg_sp28 = arg_sp38;
    if (var_r31 == 0U) {
        goto block_7;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (var_f29 == M2C_FIELD(arg4, f32 *, 0x230)) {
        goto block_9;
    }
    goto loop_8;
block_7:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (var_f29 == (M2C_FIELD(arg4, f32 *, 0x230) + M2C_FIELD(arg4, f32 *, 0x228))) {
        goto block_9;
    }
loop_8:
    if (var_f28 < temp_f31) {
        goto block_4;
    }
block_9:
    M2C_FIELD(arg4, f32 *, 0x230) = var_f29;
    return M2C_F32_BITS(var_f28);
}
