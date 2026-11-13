#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800C5468();

__declspec(section ".data") extern M2C_UNK lbl_8029C640;
extern "C" u8 lbl_80386148;

extern "C" void fn_8001A128(void) {
    M2C_UNK *var_r6;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s32 var_ctr;
    u8 *temp_r6;
    u8 *temp_r6_2;

    if ((s8) lbl_80386148 != 0) {
        fn_800C5468();
        return;
    }
    var_r6 = &lbl_8029C640;
    var_ctr = 0x18;
    do {
        temp_r0 = M2C_FIELD(var_r6, s16 *, 0x38);
        if (temp_r0 == 2) {

        } else if (temp_r0 == 1) {

        }
        temp_r0_2 = M2C_FIELD(var_r6, s16 *, 0x7C);
        temp_r6 = (unsigned char *)(var_r6 + 0x44);
        if (temp_r0_2 == 2) {

        } else if (temp_r0_2 == 1) {

        }
        temp_r0_3 = M2C_FIELD(temp_r6, s16 *, 0x7C);
        temp_r6_2 = temp_r6 + 0x44;
        if (temp_r0_3 == 2) {

        } else if (temp_r0_3 == 1) {

        }
        temp_r0_4 = M2C_FIELD(temp_r6_2, s16 *, 0x7C);
        if (temp_r0_4 == 2) {

        } else if (temp_r0_4 == 1) {

        }
        var_r6 = (int *)(temp_r6_2 + 0x44 + 0x44);
        var_ctr -= 1;
    } while (var_ctr != 0);
}
