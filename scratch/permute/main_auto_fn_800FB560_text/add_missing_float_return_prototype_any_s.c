#include "types.h"

extern const f32 lbl_80389C48;

u32 fn_800FB560(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f0;
    f32 temp_f28;
    f32 temp_f29;
    u32 temp_r3;
    s32 phi_r29;
    s32 phi_r29_2;
    u32 phi_r28;
    u32 phi_r3;
    u32 phi_r3_2;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x20);
    phi_r29 = (s32) arg2;
    phi_r29_2 = (s32) arg2;
    phi_r28 = arg1;
    phi_r3 = arg0;
    if ((s32) arg1 == -1) {
        temp_f28 = farg0 * temp_f0;
        temp_f29 = lbl_80389C48;
loop_3:
        if (phi_r29 > 0) {
            M2C_FIELD(arg0, f32 *, 0x10) = (f32) ((temp_f29 * M2C_FIELD(arg0, f32 *, 0x18)) + farg1);
            M2C_FIELD(arg0, f32 *, 0x14) = farg2;
            /* add `extern f32 fn_8016F89C(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3 = fn_8016F89C(arg0);
            M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) - temp_f28);
            phi_r29 -= 1;
            phi_r3 = temp_r3;
            goto loop_3;
        }
        return phi_r3;
    }
    phi_r3_2 = 0x66660000U;
loop_7:
    if (phi_r29_2 > 0) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) (farg1 + ((f32) (phi_r28 % 10) * M2C_FIELD(arg0, f32 *, 0x18)));
        M2C_FIELD(arg0, f32 *, 0x14) = farg2;
        fn_8016F89C(arg0);
        M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) - (farg0 * temp_f0));
        phi_r29_2 -= 1;
        phi_r28 /= 0xA;
        phi_r3_2 = (u32) (phi_r28 / 10) >> 0x1FU;
        goto loop_7;
    }
    return phi_r3_2;
}
