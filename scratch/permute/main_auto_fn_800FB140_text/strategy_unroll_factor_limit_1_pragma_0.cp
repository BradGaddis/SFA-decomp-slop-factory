#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);
extern "C" M2C_UNK fn_8016F89C(M2C_UNK);

extern "C" const f32 lbl_80389BE4;
extern "C" f32 lbl_80389C48;

extern "C" void fn_800FB140(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f28;
    f32 var_f31;
    u32 var_r28;
    u32 var_r29;

    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) | 0x20000);
    var_f31 = lbl_80389BE4;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x20);
    var_r29 = arg2;
    var_r28 = arg1;
    if ((s32) arg1 == -1) {
        temp_f25 = M2C_FIELD(arg0, f32 *, 0);
        temp_f27 = farg0 * temp_f0;
        temp_f26 = M2C_FIELD(arg0, f32 *, 4);
        temp_f28 = lbl_80389C48;
        M2C_FIELD(arg0, u32 *, 0x28) = arg3;
loop_3:
        if ((s32) var_r29 > 0) {
            M2C_FIELD(arg0, f32 *, 0x10) = (f32) ((temp_f28 * M2C_FIELD(arg0, f32 *, 0x18)) + farg1);
            M2C_FIELD(arg0, f32 *, 0x14) = farg2;
            fn_8016F89C(arg0);
            M2C_FIELD(arg0, f32 *, 0) = (f32) -((var_f31 * fn_8015EFD0((s32) arg3)) - temp_f25);
            temp_f0_2 = (var_f31 * fn_8015F068((s32) arg3)) + temp_f26;
            var_r29 -= 1;
            var_f31 -= temp_f27;
            M2C_FIELD(arg0, f32 *, 4) = temp_f0_2;
            goto loop_3;
        }
        return;
    }
    temp_f26_2 = M2C_FIELD(arg0, f32 *, 0);
    temp_f25_2 = M2C_FIELD(arg0, f32 *, 4);
loop_13:
    if ((s32) var_r29 > 0) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) (farg1 + ((f32) (var_r28 % 10) * M2C_FIELD(arg0, f32 *, 0x18)));
        M2C_FIELD(arg0, f32 *, 0x14) = farg2;
        M2C_FIELD(arg0, u32 *, 0x28) = arg3;
        if (((s32) var_r29 < (s32) arg2) && (M2C_FIELD(arg0, f32 *, 0x10) == farg1)) {
            if (((var_r28 / 100) != 0) || ((s32) (var_r28 % 100) >= 0xA)) {
                fn_8016F89C(arg0);
            }
        } else {
            fn_8016F89C(arg0);
        }
        var_f31 -= farg0 * temp_f0;
        var_r28 /= 0xA;
        M2C_FIELD(arg0, f32 *, 0) = (f32) ((var_f31 * fn_8015EFD0((s32) arg3)) + temp_f26_2);
        var_r29 -= 1;
        M2C_FIELD(arg0, f32 *, 4) = (f32) ((var_f31 * fn_8015F068((s32) arg3)) + temp_f25_2);
        goto loop_13;
    }
}
