#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK fn_801EFB1C(...);
extern "C" M2C_UNK OSSetCurrentContext(...);
extern "C" M2C_UNK OSDisableInterrupts(...);
extern "C" M2C_UNK OSReport(...);
extern "C" M2C_UNK OSRestoreInterrupts(...);
extern "C" u32 OSDumpContext(u32 arg0) {
    s16 sp1B2;
    s16 sp1B0;
    M2C_UNK sp10;
    f32 temp_f1;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s32 temp_cr0_lt;
    u32 temp_r27;
    u32 temp_r27_2;
    u32 var_r25_2;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r25;
    u32 temp_r30;
    u32 var_r25_3;
    u32 var_r25_4;
    u32 var_r26;
    u32 var_r26_2;
    u32 var_r26_3;
    u32 var_r3;
    u8 *var_r25_5;

    var_f1 = M2C_BITWISE(f32, OSReport(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    var_r25 = 0U;
    do {
        var_f1 = M2C_BITWISE(f32, OSReport(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        var_r25 += 1;
    } while (var_r25 < 0x10U);
    var_f1_2 = M2C_BITWISE(f32, OSReport(M2C_BITWISE(f32, OSReport(M2C_BITWISE(f32, OSReport(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    var_r25_2 = 0U;
    do {
        temp_ret = OSReport(var_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_f1_2 = M2C_BITWISE(f32, temp_ret);
        var_r25_2 += 1;
    } while (var_r25_2 < 4U);
    if ((u32) (M2C_FIELD(arg0, u16 *, 0x1A2) & 1) != 0) {
        temp_r3 = OSDisableInterrupts(temp_ret);
        sp1B0 = 0;
        temp_r30 = *(u32 *)0x800000D4;
        sp1B2 = 0;
        if ((u32) &sp10 == (u32) *(u32 *)0x800000D8) {
            *(u32 *)0x800000D8 = 0;
        }
        OSReport(M2C_BITWISE(f32, OSSetCurrentContext((u32) &sp10, (u32) &sp10, 0U)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r25_3 = 0U;
        var_r26 = arg0;
        do {
            temp_r27 = fn_801EFB1C((f32) M2C_FIELD(var_r26, f64 *, 0x98), ((s32)0));
            temp_f1 = M2C_BITWISE(f32, OSReport(M2C_BITWISE(f32, fn_801EFB1C((f32) M2C_FIELD(var_r26, f64 *, 0x90), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            var_r26 += 0x10;
            var_r25_3 += 2;
        } while (var_r25_3 < 0x20U);
        OSReport(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r25_4 = 0U;
        var_r26_2 = arg0;
        do {
            /* add `extern f32 fn_801EFB1C(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r27_2 = fn_801EFB1C((f32) M2C_FIELD(var_r26_2, f64 *, 0x1D0), ((s32)0));
            OSReport(M2C_BITWISE(f32, fn_801EFB1C((f32) M2C_FIELD(var_r26_2, f64 *, 0x1C8), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_r26_2 += 0x10;
            var_r25_4 += 2;
        } while (var_r25_4 < 0x20U);
        sp1B0 = 0;
        sp1B2 = 0;
        if ((u32) &sp10 == (u32) *(void **)0x800000D8) {
            *(void **)0x800000D8 = 0U;
        }
        var_f1_2 = M2C_BITWISE(f32, OSRestoreInterrupts(temp_r3, (u32) (u64) OSSetCurrentContext(temp_r30, (u32) &sp10, 0U), ((s32)0)));
    }
    temp_ret_2 = OSReport(var_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_f1_3 = M2C_BITWISE(f32, temp_ret_2);
    var_r3 = temp_ret_2;
    var_r25_5 = (unsigned char *) (M2C_FIELD(arg0, void **, 4));
    var_r26_3 = 0U;
loop_26:
    if ((var_r25_5 != NULL) && ((u32) (var_r25_5 + 0x10000) != -1U)) {
        temp_cr0_lt = var_r26_3 < 0x10U;
        var_r26_3 += 1;
        if (temp_cr0_lt != 0) {
            temp_ret_3 = OSReport(var_f1_3, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_f1_3 = M2C_BITWISE(f32, temp_ret_3);
            var_r3 = temp_ret_3;
            var_r25_5 = (unsigned char *) (M2C_FIELD(var_r25_5, void **, 0));
            goto loop_26;
        }
    }
    return var_r3;
}
