#include "types.h"

extern f32 lbl_80389BE4;
extern volatile $f32 $lbl_80389C48;

u32 fn_800FB6B8(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    f32 temp_f0;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    u32 temp_r3;
    s32 phi_r28;
    s32 phi_r28_2;
    u32 phi_r27;
    u32 phi_r3;
    u32 phi_r3_2;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x20);
    phi_r28 = (s32) arg2;
    phi_r28_2 = (s32) arg2;
    phi_r27 = arg1;
    phi_r3 = arg0;
    if ((s32) arg1 == -1) {
        temp_f29 = farg0 * temp_f0;
        temp_f31 = lbl_80389C48;
        temp_f30 = lbl_80389BE4;
loop_3:
        if (phi_r28 > 0) {
            M2C_FIELD(arg0, f32 *, 0x10) = (f32) ((temp_f31 * M2C_FIELD(arg0, f32 *, 0x18)) + temp_f30);
            M2C_FIELD(arg0, f32 *, 0x14) = temp_f30;
            temp_r3 = fn_8016F89C(arg0);
            M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) - temp_f29);
            phi_r28 -= 1;
            phi_r3 = temp_r3;
            goto loop_3;
        }
        return phi_r3;
    }
    temp_f30_2 = lbl_80389BE4;
    phi_r3_2 = 0x66660000U;
loop_7:
    if ((phi_r28_2 > 0) != 0) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f30_2 + ((f32) (phi_r27 % 10) * M2C_FIELD(arg0, f32 *, 0x18)));
        M2C_FIELD(arg0, f32 *, 0x14) = temp_f30_2;
        fn_8016F89C(arg0);
        M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) - (farg0 * temp_f0));
        phi_r28_2 -= 1;
        phi_r27 /= 0xA;
        phi_r3_2 = (u32) (phi_r27 / 10) >> 0x1FU;
        goto loop_7;
    }
    return phi_r3_2;
}
