#include "types.h"

extern f32 lbl_80389C48;

void fn_800FB560(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f0;
    f32 temp_f28;
    f32 temp_f29;
    u32 var_r29;
    u32 b0;
    u32 var_r28;

    *((s32 *) &var_r28) = arg1;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x20);
    var_r29 = arg2;
    if ((s32) var_r28 == -1) {
        temp_f28 = farg0 * temp_f0;
        temp_f29 = lbl_80389C48;
loop_3:
        if ((s32) var_r29 > 0) {
            M2C_FIELD(arg0, f32 *, 0x10) = (f32) ((temp_f29 * M2C_FIELD(arg0, f32 *, 0x18)) + farg1);
            M2C_FIELD(arg0, f32 *, 0x14) = farg2;
            fn_8016F89C(arg0);
            var_r29 -= 1;
            M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) - temp_f28);
            goto loop_3;
        }
        return;
    }
loop_7:
    if ((s32) var_r29 > 0) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) (farg1 + ((f32) (var_r28 % 10) * M2C_FIELD(arg0, f32 *, 0x18)));
        M2C_FIELD(arg0, f32 *, 0x14) = farg2;
        fn_8016F89C(arg0);
        var_r29 -= 1;
        M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) - (farg0 * temp_f0));
        var_r28 /= 0xA;
        goto loop_7;
    }
}
