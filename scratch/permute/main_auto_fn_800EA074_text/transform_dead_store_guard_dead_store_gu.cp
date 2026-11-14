#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D3FD4(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802FA270;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern "C" f32 lbl_803897A0;

extern "C" void fn_800EA074(f32 farg0, f32 farg1, f32 farg2) {
    f32 __attribute__((aligned(16))) sp1C;
    f32 __attribute__((aligned(16))) sp18;
    f32 __attribute__((aligned(16))) sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f7;
    f32 temp_f6;
    u32 b0;

    temp_f4 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x3F0);
    temp_f6 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x3EC);
    temp_f7 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x3F4);
    sp1C = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x38) + ((temp_f7 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28)) + ((temp_f6 * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + (temp_f4 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18))));
    sp14 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x30) + ((temp_f7 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20)) + ((temp_f6 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0)) + (temp_f4 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10))));
    sp10 = sp1C;
    sp18 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x34) + ((temp_f7 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24)) + ((temp_f6 * M2C_FIELD(&lbl_802FA2B0, f32 *, 4)) + (temp_f4 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14))));
    *((s32 *) &sp8) = sp14;
    temp_f5 = M2C_FIELD(&lbl_802FA270, f32 *, 0x2C) * sp10;
    *((s32 *) &spC) = sp18;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x2E4) = (f32) (((M2C_FIELD(&lbl_802FA270, f32 *, 0) * sp8) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x20) * sp10)) / temp_f5);
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x2E8) = (f32) (((M2C_FIELD(&lbl_802FA270, f32 *, 0x14) * spC) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x24) * sp10)) / temp_f5);
    if (M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x2E8)) M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x2EC) = (f32) lbl_803897A0;
    fn_800D3FD4(M2C_ERROR(/* Read from unset register $r3 */));
}
