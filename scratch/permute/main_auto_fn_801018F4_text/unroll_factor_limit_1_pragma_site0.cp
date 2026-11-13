#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802D80D0;
extern "C" s32 lbl_80385B04;
extern "C" s16 lbl_8038631A;
extern "C" void *lbl_80386328;
extern "C" const f32 lbl_80389D40;

extern "C" void fn_801018F4(void) {
    M2C_UNK *var_r7;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 var_ctr;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *temp_r7_3;

    var_r7 = &lbl_802D80D0;
    lbl_8038631A = 1;
    M2C_FIELD(lbl_80386328, s32 *, 0x15C) = (s32) (M2C_FIELD(lbl_80386328, s32 *, 0x15C) - (s32) (lbl_80389D40 * (f32) lbl_80385B04));
    var_ctr = 0x20;
    do {
        temp_r0 = M2C_FIELD(var_r7, s32 *, 0x18);
        if ((temp_r0 == 6) || (temp_r0 == 4) || (temp_r0 == 5)) {
            M2C_FIELD(var_r7, s32 *, 0x24) = (s32) M2C_FIELD(lbl_80386328, s32 *, 0x15C);
        }
        temp_r0_2 = M2C_FIELD(var_r7, s32 *, 0x40);
        temp_r7 = (unsigned char *)(var_r7 + 0x28);
        if ((temp_r0_2 == 6) || (temp_r0_2 == 4) || (temp_r0_2 == 5)) {
            M2C_FIELD(temp_r7, s32 *, 0x24) = (s32) M2C_FIELD(lbl_80386328, s32 *, 0x15C);
        }
        temp_r0_3 = M2C_FIELD(temp_r7, s32 *, 0x40);
        temp_r7_2 = temp_r7 + 0x28;
        if ((temp_r0_3 == 6) || (temp_r0_3 == 4) || (temp_r0_3 == 5)) {
            M2C_FIELD(temp_r7_2, s32 *, 0x24) = (s32) M2C_FIELD(lbl_80386328, s32 *, 0x15C);
        }
        temp_r0_4 = M2C_FIELD(temp_r7_2, s32 *, 0x40);
        temp_r7_3 = temp_r7_2 + 0x28;
        if ((temp_r0_4 == 6) || (temp_r0_4 == 4) || (temp_r0_4 == 5)) {
            M2C_FIELD(temp_r7_3, s32 *, 0x24) = (s32) M2C_FIELD(lbl_80386328, s32 *, 0x15C);
        }
        var_r7 = (int *)(temp_r7_3 + 0x28);
        var_ctr -= 1;
    } while (var_ctr != 0);
}
