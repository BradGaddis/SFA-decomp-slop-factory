#pragma ppc_unroll_factor_limit 1
#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u8 pad_00[0x99];
    u8 f99;
    u8 f9A;
    u8 pad_9B[0x1];
    u32 f9C;
} CObj;

typedef struct S_fn_8_BFC_0 {
    u8 * f_000;
    u8 pad_004[0x8];
    u8 * f_00C;
    u8 pad_010[0x4];
    u8 * f_014;
    s32 f_018;
    u8 pad_01C[0x7D];
    u8 f_099;
} S_fn_8_BFC_0;
typedef struct S_fn_8_BFC_1 {
    u8 f_000;
    u8 pad_001[0x98];
    u8 f_099;
    u8 f_09A;
    u8 pad_09B[0x1];
    s32 f_09C;
} S_fn_8_BFC_1;

extern "C" s32 fn_8_BFC(S_fn_8_BFC_0 *arg0, S_fn_8_BFC_1 *arg1) {
    s16 var_r29;
    s32 temp_r4_2;
    s32 var_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r4;
    u8 temp_r3;
    u8 var_r31;

    var_r31 = 0;
    var_r29 = 0;
    temp_r4 = arg0->f_014;
    temp_r3 = *temp_r4;
    arg0->f_014 = temp_r4 + 1;
    switch ((s8) temp_r3) {                         /* irregular */
    case 0:
        break;
    case 1:
        var_r31 = 1;
        break;
    case 2:
        temp_r3_2 = arg0->f_014;
        arg0->f_014 = temp_r3_2 + 2;
        var_r29 = (M2C_FIELD(temp_r3_2, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(temp_r3_2, u8 *, 1) << 8) & 0xFF00);
        break;
    case 3:
        temp_r3_3 = arg0->f_014;
        var_r31 = 1;
        arg0->f_014 = temp_r3_3 + 2;
        var_r29 = (M2C_FIELD(temp_r3_3, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(temp_r3_3, u8 *, 1) << 8) & 0xFF00);
        break;
    }
    temp_r3_4 = arg0->f_00C;
    var_r3 = M2C_FIELD(*temp_r3_4, s32 (**)(u8 *), 0x124)(temp_r3_4);
    temp_r4_2 = arg0->f_018;
    if ((u32) temp_r4_2 != 0U) {
        if (var_r3 >= 0) {
            var_r3 += var_r29;
            ((CObj *)(temp_r4_2))->f9A = 1;
            ((CObj *)(temp_r4_2))->f9C = var_r3;
            ((CObj *)(temp_r4_2))->f99 = 0;
        }
        if (var_r31 != 0) {
            var_r3 = arg0->f_018;
            M2C_FIELD(var_r3, s8 *, 0x99) = 1;
        }
    }
    return var_r3;
}
