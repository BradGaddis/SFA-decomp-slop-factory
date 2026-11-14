#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct S_fn_801ED8AC_2 {
    s32 f_000;
} S_fn_801ED8AC_2;
extern "C" u16 fn_80144394();
extern "C" void * ARGetDMAStatus(M2C_UNK, M2C_UNK);
extern "C" void __ARClearInterrupt();
extern "C" void fn_80003488(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" void fn_80144064(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" void fn_801ED8AC(s32 arg0, s32 arg1, S_fn_801ED8AC_2 *arg2) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r24_3;
    s32 temp_r24_4;
    s32 temp_r24_5;
    s32 temp_r24_6;
    s32 temp_r24_7;
    s32 temp_r24_8;
    s32 temp_r24_9;
    s32 temp_r25;
    s32 temp_r27;
    s32 temp_r31;
    s32 var_r24;
    s32 var_r25;
    s32 var_r4;
    u16 temp_r29;
    u32 temp_r0;
    u32 temp_r23;
    u32 temp_r26;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r3;
    u8 *temp_ret;

    if ((u32) arg1 >= 0x4000U) {
        var_r4 = arg2->f_000;
        if ((u32) (arg1 + var_r4) > 0x08000000U) {
            return;
        }
        temp_r27 = arg1 & 0xFFFFFFE0;
        var_r24 = 0;
        temp_r26 = (var_r4 + (arg1 & 0x1F) + 0x1F) & 0xFFFFFFE0;
        var_r3 = (u32) (temp_r26 + 0x1F) >> 5U;
        if (temp_r26 > 0U) {
            temp_r0 = var_r3 >> 3U;
            var_ctr = temp_r0;
            if (temp_r0 != 0) {
                do {
                    M2C_DCACHE_CLEAN_INVALIDATE(var_r24 + arg0);
                    temp_r24 = var_r24 + 0x20;
                    M2C_DCACHE_CLEAN_INVALIDATE(temp_r24 + arg0);
                    temp_r24_2 = temp_r24 + 0x20;
                    M2C_DCACHE_CLEAN_INVALIDATE(temp_r24_2 + arg0);
                    temp_r24_3 = temp_r24_2 + 0x20;
                    M2C_DCACHE_CLEAN_INVALIDATE(temp_r24_3 + arg0);
                    temp_r24_4 = temp_r24_3 + 0x20;
                    M2C_DCACHE_CLEAN_INVALIDATE(temp_r24_4 + arg0);
                    temp_r24_5 = temp_r24_4 + 0x20;
                    M2C_DCACHE_CLEAN_INVALIDATE(temp_r24_5 + arg0);
                    temp_r24_6 = temp_r24_5 + 0x20;
                    M2C_DCACHE_CLEAN_INVALIDATE(temp_r24_6 + arg0);
                    temp_r24_7 = temp_r24_6 + 0x20;
                    M2C_DCACHE_CLEAN_INVALIDATE(temp_r24_7 + arg0);
                    var_r24 = temp_r24_7 + 0x20;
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
                    M2C_DCACHE_CLEAN_INVALIDATE(var_r24 + arg0);
                    var_r24 += 0x20;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        do {
            temp_ret = (unsigned char *) (ARGetDMAStatus((s32) var_r3, var_r4));
            var_r3 = (unsigned int)(temp_ret);
            var_r4 = (s32) (u32) (u64) temp_ret;
        } while (var_r3 != 0);
        temp_r24_8 = arg1 & 0x1F;
        temp_r29 = fn_80144394();
        var_r25 = 0x08000000;
        if (temp_r24_8 != 0) {
            var_r25 = temp_r27;
            M2C_DCACHE_INVALIDATE(&arg_sp20);
            __ARClearInterrupt();
            fn_80144064(1, (s32) &arg_sp20, temp_r27, 0x20);
            do {

            } while (fn_80144394() == 0);
            fn_80003488(arg0, (s32) &arg_sp20, temp_r24_8);
            M2C_DCACHE_CLEAN_INVALIDATE(arg0);
        }
        temp_r31 = arg1 + arg2->f_000;
        temp_r24_9 = temp_r31 & 0x1F;
        if (temp_r24_9 != 0) {
            temp_r23 = temp_r31 & 0xFFFFFFE0;
            if (temp_r23 != (u32) var_r25) {
                M2C_DCACHE_INVALIDATE(&arg_sp20);
                __ARClearInterrupt();
                fn_80144064(1, (s32) &arg_sp20, (s32) temp_r23, 0x20);
                do {

                } while (fn_80144394() == 0);
            }
            temp_r25 = arg0 + temp_r31;
            fn_80003488(temp_r25, (s32) (&arg_sp20 + temp_r24_9), 0x20 - temp_r24_9);
            M2C_DCACHE_CLEAN_INVALIDATE(temp_r25);
        }
        M2C_SYNC();
        __ARClearInterrupt();
        fn_80144064(0, arg0, temp_r27, (s32) temp_r26);
        if (temp_r29 == 0) {
            do {

            } while (fn_80144394() == 0);
            __ARClearInterrupt();
        }
    }
}
