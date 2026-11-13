#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

M2C_UNK memcpy(s32, u32, s32);                      /* extern */

extern "C" u32 fn_800EFAA0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r29;
    u32 var_r6;
    u8 temp_r0;
    s32 var_r29;
    s32 var_r4;
    u32 temp_r3;
    u32 var_ctr;
    s32 temp_r3_2;
    u8 *var_r3;
    s32 var_ctr_2;
    u8 temp_r0_2;

    var_r29 = 0;
    var_r4 = 0;
    if (arg1 > 0) {
        temp_r3_2 = arg1 - 8;
        if ((s32) arg1 > 8) {
            var_r6 = arg2;
            var_ctr = (u32) (temp_r3_2 + 7) >> 3U;
            if (temp_r3_2 > 0) {
                do {
                    var_r4 += 8;
                    temp_r0 = M2C_FIELD(var_r6, u8 *, 0x1C);
                    temp_r29 = var_r29 + M2C_FIELD(var_r6, u8 *, 0) + M2C_FIELD(var_r6, u8 *, 4) + M2C_FIELD(var_r6, u8 *, 8) + M2C_FIELD(var_r6, u8 *, 0xC) + M2C_FIELD(var_r6, u8 *, 0x10) + M2C_FIELD(var_r6, u8 *, 0x14) + M2C_FIELD(var_r6, u8 *, 0x18);
                    var_r6 += 0x20;
                    var_r29 = temp_r29 + temp_r0;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
        }
  var_ctr_2 = arg1 - var_r4;
         var_r3 = (unsigned char *)(arg2 + (var_r4 * 4));
        if (var_r4 < (s32) arg1) {
            do {
                temp_r0_2 = *var_r3;
                var_r3 += 4;
                var_r29 += temp_r0_2;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    if (((s32) arg1 >= 0x14) || (var_r29 >= 0x3C)) {
        return 0U;
    }
    M2C_FIELD(arg0, u32 *, 0x178) = arg1;
    memcpy(arg0 + 0x34, arg2, arg1 * 4);
    if (arg3 != 0) {
        memcpy(arg0 + 0x84, arg3, var_r29 * 0xC);
    }
    temp_r3 = arg0 + 0x84;
    M2C_FIELD(arg0, u32 *, 0x174) = temp_r3;
    return temp_r3;
}
