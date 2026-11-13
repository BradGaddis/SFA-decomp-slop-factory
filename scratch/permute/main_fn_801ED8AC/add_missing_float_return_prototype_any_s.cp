#include "types.h"






#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK __ARClearInterrupt();

extern "C" M2C_UNK ARGetDMAStatus();

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80144064(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80144394();

extern "C" M2C_UNK fn_80003488(M2C_UNK, void *, M2C_UNK);           /* extern */

extern "C" void fn_801ED8AC(u32 arg0, u32 arg1, u32 arg2) {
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
    s32 temp_r29;
    s32 temp_r31;
    s32 temp_r4;
    s32 var_r24;
    u32 temp_r0;
    u32 temp_r23;
    u32 temp_r25;
    u32 temp_r26;
    u32 temp_r27;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r25;
    u32 var_r3;

    if (arg1 < 0x4000U) {
        goto block_22;
    }
    temp_r4 = M2C_FIELD(arg2, M2C_UNK *, 0);
    if ((u32) (arg1 + temp_r4) <= 0x08000000U) {
        goto block_3;
    }
    return;
block_3:
    temp_r27 = arg1 & 0xFFFFFFE0;
    var_r24 = 0;
    temp_r26 = (temp_r4 + (arg1 & 0x1F) + 0x1F) & 0xFFFFFFE0;
    var_r3 = (u32) (temp_r26 + 0x1F) >> 5U;
    if (temp_r26 <= 0U) {
        goto loop_9;
    }
    temp_r0 = var_r3 >> 3U;
    var_ctr = temp_r0;
    if (temp_r0 == 0) {
        goto block_7;
    }
loop_5:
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
    if (var_ctr != 0) {
        goto loop_5;
    }
    var_r3 &= 7;
    if (var_r3 == 0) {
        goto loop_9;
    }
block_7:
    *((s32 *) &var_ctr_2) = var_r3;
loop_8:
    M2C_DCACHE_CLEAN_INVALIDATE(var_r24 + arg0);
    var_r24 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_8;
    }
loop_9:
    if (ARGetDMAStatus() != 0) {
        goto loop_9;
    }
  temp_r24_8 = arg1 & 0x1F;
   /* add `extern f32 fn_80144394(s32);` at file scope if retail shows a bare `bl` with no conversion */
   temp_r29 = fn_80144394();
    var_r25 = 0x08000000;
    if (temp_r24_8 == 0) {
        goto block_14;
    }
    *((s32 *) &var_r25) = temp_r27;
    M2C_DCACHE_INVALIDATE(&arg_sp20);
    __ARClearInterrupt();
    fn_80144064(1U, (u32) &arg_sp20, temp_r27, 0x20U);
loop_12:
    if (fn_80144394() == 0) {
        goto loop_12;
    }
    fn_80003488(arg0,(void *)((void *)(&arg_sp20)),temp_r24_8);
    M2C_DCACHE_CLEAN_INVALIDATE(arg0);
block_14:
  temp_r24_9 = temp_r31 & 0x1F;
     temp_r31 = arg1 + M2C_FIELD(arg2, M2C_UNK *, 0);
    if (temp_r24_9 == 0) {
        goto block_19;
    }
    temp_r23 = temp_r31 & 0xFFFFFFE0;
    if (temp_r23 == var_r25) {
        goto block_18;
    }
    M2C_DCACHE_INVALIDATE(&arg_sp20);
    __ARClearInterrupt();
    fn_80144064(1U, (u32) &arg_sp20, temp_r23, 0x20U);
loop_17:
    if (fn_80144394() == 0) {
        goto loop_17;
    }
block_18:
    temp_r25 = arg0 + temp_r31;
    fn_80003488(temp_r25,(void *)((void *)(&arg_sp20 + temp_r24_9)),0x20 - temp_r24_9);
    M2C_DCACHE_CLEAN_INVALIDATE(temp_r25);
block_19:
    M2C_SYNC();
    __ARClearInterrupt();
    fn_80144064(0U, arg0, temp_r27, temp_r26);
    if ((u16) temp_r29 != 0) {
        goto block_22;
    }
loop_20:
    if (fn_80144394() == 0) {
        goto loop_20;
    }
    __ARClearInterrupt();
block_22:
    return;
}
