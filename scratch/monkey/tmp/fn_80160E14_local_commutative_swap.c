#include "types.h"


u32 fn_80160E14(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0_2;
    u16 temp_r5;
    u16 temp_r5_2;
    u32 temp_r3;
    u8 temp_r0;
    temp_r3_2 * u8;
    u8 *temp_r3_3;
    void *temp_r3_4;
    void *temp_r4;
    u32 phi_r5;
    s32 phi_r30;

    temp_r3 = fn_80169320((s32) arg0);
    phi_r30 = (s32) arg1;
    if (temp_r3 == 0) {
        return 0U;
    }
    temp_r0 = M2C_FIELD(temp_r3, u8 *, 8);
    if ((s32) temp_r0 < 4) {
        if ((s32) temp_r0 < 1) {
            goto block_11;
        }
        temp_r3_2 = M2C_FIELD(temp_r3, void **, 0xC);
        temp_r5 = M2C_FIELD(temp_r3_2, u16 *, 0xA);
        temp_r3_3 = temp_r3_2 + 0x20;
        phi_r5 = (u32) temp_r5;
        if ((s32) arg1 == -1) {
            phi_r30 = 0;
        }
        if (phi_r30 >= (s32) temp_r5) {
            return 0U;
        }
        if (arg2 != 0) {
            temp_r0_2 = phi_r30 << 7;
            temp_r3_4 = temp_r0_2 + temp_r3_3;
            M2C_FIELD(arg2, f32 *, 0) = (f32) *(temp_r3_3 + temp_r0_2);
            M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(temp_r3_4, f32 *, 4);
            M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(temp_r3_4, f32 *, 8);
            M2C_FIELD(arg2, f32 *, 0xC) = (f32) M2C_FIELD(temp_r3_4, f32 *, 0xC);
        }
        goto block_17;
    }
block_11:
    temp_r5_2 = M2C_FIELD(temp_r3, u16 *, 0xA);
    phi_r5 = (u32) temp_r5_2;
    if ((s32) arg1 >= (s32) temp_r5_2) {
        return 0U;
    }
    if (arg2 != 0) {
        if ((s32) arg1 == -1) {
            M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x10);
            M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
            M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x18);
            M2C_FIELD(arg2, f32 *, 0xC) = (f32) M2C_FIELD(temp_r3, f32 *, 0x1C);
        } else {
            temp_r4 = (void *) (temp_r3 + 0x20 + (arg1 << 7));
            M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(temp_r4, f32 *, 0);
            M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
            M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
            M2C_FIELD(arg2, f32 *, 0xC) = (f32) M2C_FIELD(temp_r4, f32 *, 0xC);
        }
    }
block_17:
    return phi_r5;
}
