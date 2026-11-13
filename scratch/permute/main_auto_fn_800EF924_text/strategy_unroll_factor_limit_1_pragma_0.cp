#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

u32 memcpy(s32, u32, s32);                          /* extern */

extern "C" u32 fn_800EF924(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r29;
    s32 temp_r3;
    s32 var_ctr_2;
    s32 var_r29;
    s32 var_r4;
    u32 temp_r30;
    u32 var_ctr;
    u32 var_r3;
    u32 var_r6;
    u8 temp_r0;
    u8 temp_r0_2;

    var_r3 = arg0;
    temp_r30 = var_r3;
    var_r29 = 0;
    var_r4 = 0;
    if (arg1 > 0) {
        temp_r3 = arg1 - 8;
        if ((s32) arg1 > 8) {
            var_r6 = arg2;
            var_ctr = (u32) (temp_r3 + 7) >> 3U;
            if (temp_r3 > 0) {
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
        var_r3 = arg2 + (var_r4 * 4);
        var_ctr_2 = arg1 - var_r4;
        if (var_r4 < (s32) arg1) {
            do {
                temp_r0_2 = M2C_FIELD(var_r3, M2C_UNK *, 0);
                var_r3 += 4;
                var_r29 += temp_r0_2;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    if ((s32) arg1 < 0x14) {
        if (var_r29 >= 0x3C) {
            return var_r3;
        }
        M2C_FIELD(temp_r30, u32 *, 0x178) = arg1;
        memcpy(temp_r30 + 0x34, arg2, arg1 * 4);
        var_r3 = memcpy(temp_r30 + 0x84, arg3, var_r29 * 4);
        M2C_FIELD(temp_r30, s32 *, 0x174) = 0;
        /* Duplicate return node #10. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
