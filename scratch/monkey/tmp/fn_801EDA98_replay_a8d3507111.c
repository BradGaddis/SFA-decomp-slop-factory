#include "types.h"

extern u16 fn_80144394();
extern void * ARGetDMAStatus();
extern void __ARClearInterrupt();
extern void fn_80144064();

void fn_801EDA98(s32 arg0, s32 arg1, s32 *arg2) {
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 temp_r5;
    s32 var_r4;
    u16 temp_r31;
    u32 temp_r0;
    u32 temp_r29;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r3;
    void *temp_ret;

    if ((u32) arg1 >= 0x4000U) {
        temp_r5 = *arg2;
        if ((u32) (arg1 + temp_r5) > 0x08000000U) {
            return;
        }
        var_r4 = 0;
        temp_r29 = (temp_r5 + (arg1 & 0x1F) + 0x1F) & 0xFFFFFFE0;
        var_r3 = (u32) (temp_r29 + 0x1F) >> 5U;
        if (temp_r29 > 0U) {
            temp_r0 = var_r3 >> 3U;
            var_ctr = temp_r0;
            if (temp_r0 != 0) {
                do {
                    M2C_DCACHE_INVALIDATE(var_r4 + arg0);
                    temp_r4 = var_r4 + 0x20;
                    M2C_DCACHE_INVALIDATE(temp_r4 + arg0);
                    temp_r4_2 = temp_r4 + 0x20;
                    M2C_DCACHE_INVALIDATE(temp_r4_2 + arg0);
                    temp_r4_3 = temp_r4_2 + 0x20;
                    M2C_DCACHE_INVALIDATE(temp_r4_3 + arg0);
                    temp_r4_4 = temp_r4_3 + 0x20;
                    M2C_DCACHE_INVALIDATE(temp_r4_4 + arg0);
                    temp_r4_5 = temp_r4_4 + 0x20;
                    M2C_DCACHE_INVALIDATE(temp_r4_5 + arg0);
                    temp_r4_6 = temp_r4_5 + 0x20;
                    M2C_DCACHE_INVALIDATE(temp_r4_6 + arg0);
                    temp_r4_7 = temp_r4_6 + 0x20;
                    M2C_DCACHE_INVALIDATE(temp_r4_7 + arg0);
                    var_r4 = temp_r4_7 + 0x20;
                    var_ctr -= 1;
                } while (var_ctr != 0);
                var_r3 &= 7;
                if (var_r3 != 0) {
                    goto block_7;
                }
            } else {
block_7:
                var_ctr_2 = var_r3;
                do {
                    M2C_DCACHE_INVALIDATE(var_r4 + arg0);
                    var_r4 += 0x20;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        do {
            temp_ret = ARGetDMAStatus((s32) var_r3, var_r4);
            var_r3 = (unsigned int)(temp_ret);
            var_r4 = (s32) (u32) (u64) temp_ret;
        } while (var_r3 != 0);
        temp_r31 = fn_80144394();
        __ARClearInterrupt();
        fn_80144064(1, arg0, arg1 & 0xFFFFFFE0, (s32) temp_r29);
        do {

        } while (fn_80144394() == 0);
        if (temp_r31 == 0) {
            __ARClearInterrupt();
        }
    }
}
