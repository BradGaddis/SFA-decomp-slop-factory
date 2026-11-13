#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015E8A8(void *, void *, void *);
extern "C" M2C_UNK fn_8015ECE4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" const f32 lbl_80389BE4;
extern "C" f32 lbl_80389C00;
extern "C" f32 lbl_80389C04;
extern "C" f32 lbl_80389C08;

extern "C" void fn_800FA400(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 sp_frame[52] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    f32 temp_f0;
    f32 var_f28;
    f32 temp_f1_2;
    f32 temp_f26;
    f32 temp_f2;
    f32 temp_f8_2;
    f32 temp_f31;
    f32 temp_f8;
    f32 temp_f30;
    f32 temp_f9;
    f32 temp_f1;

    var_f28 = lbl_80389BE4;
    *((s32 *) &temp_f30) = lbl_80389C00;
    arg_sp20 = M2C_FIELD(arg0, f32 *, 0);
    temp_f31 = lbl_80389C04;
    temp_f26 = lbl_80389C08;
    arg_sp24 = M2C_FIELD(arg0, f32 *, 4);
    arg_sp28 = M2C_FIELD(arg0, f32 *, 8);
loop_2:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (var_f28 == farg0) {
        temp_f9 = temp_f30 - var_f28;
        temp_f8 = var_f28 * var_f28;
        temp_f1 = temp_f9 * temp_f9;
        temp_f0 = temp_f8 * var_f28;
        temp_f1_2 = temp_f1 * temp_f9;
        temp_f2 = temp_f31 * temp_f9 * temp_f8;
        temp_f8_2 = temp_f31 * temp_f1 * var_f28;
        arg_sp30 = (temp_f0 * M2C_FIELD(arg3, f32 *, 0)) + ((M2C_FIELD(arg2, f32 *, 0) * temp_f2) + ((temp_f1_2 * M2C_FIELD(arg0, f32 *, 0)) + (M2C_FIELD(arg1, f32 *, 0) * temp_f8_2)));
        arg_sp34 = (temp_f0 * M2C_FIELD(arg3, f32 *, 4)) + ((M2C_FIELD(arg2, f32 *, 4) * temp_f2) + ((temp_f1_2 * M2C_FIELD(arg0, f32 *, 4)) + (M2C_FIELD(arg1, f32 *, 4) * temp_f8_2)));
        arg_sp38 = (temp_f0 * M2C_FIELD(arg3, f32 *, 8)) + ((M2C_FIELD(arg2, f32 *, 8) * temp_f2) + ((temp_f1_2 * M2C_FIELD(arg0, f32 *, 8)) + (M2C_FIELD(arg1, f32 *, 8) * temp_f8_2)));
        fn_8015E8A8(&arg_sp10, &arg_sp30, &arg_sp20);
        fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        var_f28 += temp_f26;
        arg_sp20 = arg_sp30;
        arg_sp24 = arg_sp34;
        arg_sp28 = arg_sp38;
        goto loop_2;
    }
}

int _selftest_fixture_probe(void) { return 7; }

int _selftest_session_probe(void) { return 11; }
