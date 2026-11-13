#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015E974(void *, void *);
extern "C" M2C_UNK fn_80160E14(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801621B0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80196AC8(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80196B38(M2C_UNK, M2C_UNK);

extern "C" u8 lbl_80386018[];
extern "C" const f32 lbl_80388BCC;

extern "C" u32 fn_800A22B4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[20] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    f32 temp_f0;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    s32 var_r28;
    s32 var_r29;
    s32 var_r31;
    u8 *var_r27;

    if ((u32) lbl_80386018 != 0U) {
        goto block_2;
    }
    return fn_801621B0((s32) arg0, ((s32)0));
block_2:
    fn_80160E14(arg0, -1U, (u32) &arg_sp10);
    fn_8015E974(&arg_sp20, &arg_sp10);
    var_r28 = 0;
    var_r31 = 0;
    var_r29 = 0;
    var_r27 = (unsigned char *) (lbl_80386018 + 0x90);
    goto loop_8;
block_3:
    if ((u32) M2C_FIELD(lbl_80386018 + (var_r31 + 0xC0), M2C_UNK *, 0) == 0U) {
        goto block_6;
    }
    temp_f3 = arg_sp20 - M2C_FIELD(var_r27, f32 *, 0);
    temp_f4 = arg_sp24 - M2C_FIELD(var_r27, f32 *, 4);
    temp_f5 = arg_sp28 - M2C_FIELD(var_r27, f32 *, 8);
    temp_f0 = arg_sp1C + lbl_80388BCC;
    if (!(((temp_f5 * temp_f5) + ((temp_f3 * temp_f3) + (temp_f4 * temp_f4))) < (temp_f0 * temp_f0))) {
        goto block_6;
    }
    fn_80196B38(var_r29, 1);
    var_r28 += 1;
    goto block_7;
block_6:
    fn_80196B38(var_r29, 0);
block_7:
    var_r31 += 4;
    var_r29 += 1;
    var_r27 += 0xC;
loop_8:
    if (var_r29 < 4) {
        goto block_3;
    }
    if (var_r28 == 0) {
        goto block_11;
    }
    return fn_80196AC8((s32) arg0, 1, ((s32)0));
block_11:
    return fn_801621B0((s32) arg0, ((s32)0));
}
