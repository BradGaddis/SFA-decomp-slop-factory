#include "types.h"

u32 fn_80144028();                                  /* extern */
u32 fn_80144374();                                  /* extern */

extern M2C_UNK fn_80144064(...);
    extern M2C_UNK fn_80144394();
u32 fn_801EDA98(u32 arg0, u32 arg1) {
    s32 temp_r31;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 temp_r5;
    s32 var_r4;
    u32 temp_r0;
    u32 temp_r29;
    u32 temp_r3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r3;
    u32 var_r3_2;

    var_r3 = arg0;
    if (!(arg1 >= 0x4000U)) {
        return var_r3;
    }
        temp_r5 = *((u8 *)0);
        temp_r3 = arg1 + temp_r5;
        if (temp_r3 > 0x08000000U) {
        return temp_r3;
        }
        var_r4 = 0;
        temp_r29 = (temp_r5 + (arg1 & 0x1F) + 0x1F) & 0xFFFFFFE0;
        var_r3_2 = (u32) (temp_r29 + 0x1F) >> 5U;
        if (temp_r29 > 0U) {
        temp_r0 = var_r3_2 >> 3U;
        var_ctr = temp_r0;
        if (temp_r0 != 0) {
        do {
        M2C_DCACHE_INVALIDATE(var_r4 + var_r3);
        temp_r4 = var_r4 + 0x20;
        M2C_DCACHE_INVALIDATE(temp_r4 + var_r3);
        temp_r4_2 = temp_r4 + 0x20;
        M2C_DCACHE_INVALIDATE(var_r3 + temp_r4_2);
        temp_r4_3 = temp_r4_2 + 0x20;
        M2C_DCACHE_INVALIDATE(temp_r4_3 + var_r3);
        temp_r4_4 = temp_r4_3 + 0x20;
        M2C_DCACHE_INVALIDATE(var_r3 + temp_r4_4);
        temp_r4_5 = temp_r4_4 + 0x20;
        M2C_DCACHE_INVALIDATE(temp_r4_5 + var_r3);
        temp_r4_6 = temp_r4_5 + 0x20;
        M2C_DCACHE_INVALIDATE(temp_r4_6 + var_r3);
        temp_r4_7 = temp_r4_6 + 0x20;
        M2C_DCACHE_INVALIDATE(temp_r4_7 + var_r3);
        var_r4 = temp_r4_7 + 0x20;
        var_ctr -= 1;
        } while (var_ctr != 0);
        var_r3_2 &= 7;
        if (var_r3_2 != 0) {
        goto block_7;
        }
        } else {
        block_7:
        var_ctr_2 = var_r3_2;
        do {
        M2C_DCACHE_INVALIDATE(var_r4 + var_r3);
        var_r4 += 0x20;
        var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
        }
        }
        do {
        } while (fn_80144028() != 0U);
        temp_r31 = fn_80144394();
        fn_80144374();
        fn_80144064(1U, var_r3, arg1 & 0xFFFFFFE0, temp_r29);
        do {
        var_r3 = fn_80144394();
        } while ((u16) var_r3 == 0);
        if ((u16) temp_r31 == 0) {
        /* add `extern f32 fn_80144374(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_80144374();
        }
        /* Duplicate return node #14. Try simplifying control flow for better match */
        return var_r3;
}
