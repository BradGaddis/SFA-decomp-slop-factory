#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DA20(M2C_UNK, M2C_UNK);

extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A2E0;
extern "C" f32 lbl_8038A31C;
extern "C" f32 lbl_8038A320;
extern "C" f32 lbl_8038A324;
extern "C" f32 lbl_8038A328;
extern "C" f32 lbl_8038A32C;
extern "C" const f32 lbl_8038A330;

extern "C" void fn_801100B0(u32 arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f31;
    u32 var_r31;

    if ((s8) M2C_FIELD(arg0, u8 *, 0x144) == 0) {
        var_r31 = 0;
        temp_f31 = lbl_8038A31C;
        do {
            fn_8001DA20(var_r31, (u32) &arg_sp10);
            if ((temp_f31 < arg_sp10) && (arg_sp10 < lbl_8038A320) && (lbl_8038A324 < arg_sp14) && (arg_sp14 < lbl_8038A328) && (lbl_8038A32C < arg_sp18) && (arg_sp18 < lbl_8038A330)) {
                M2C_FIELD(arg0, u8 *, 0x145) = 1U;
            }
            var_r31 += 1;
        } while ((s32) var_r31 < 4);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x145) != 0) {
        M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x148) < lbl_8038A2E0) {
            M2C_FIELD(arg0, u8 *, 0x144) = 1U;
            M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_8038A2E0;
        }
    }
}
