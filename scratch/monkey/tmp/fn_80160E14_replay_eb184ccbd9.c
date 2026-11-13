#include "types.h"


u32 fn_80160E14(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0_2;
    u16 var_r5;
    u32 temp_r3;
    u32 var_r30;
    u8 temp_r0;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    void *temp_r3_4;
    void *temp_r4;

    var_r30 = arg1;
    temp_r3 = fn_80169320((s32) arg0);
    if (temp_r3 != 0) {
        goto block_2;
    }
    return 0U;
block_2:
    temp_r0 = M2C_FIELD(temp_r3, u8 *, 8);
    if ((s32) temp_r0 >= 4) {
        goto block_11;
    }
    if ((s32) temp_r0 >= 1) {
        goto block_5;
    }
    goto block_11;
block_5:
    temp_r3_2 = M2C_FIELD(temp_r3, void **, 0xC);
    var_r5 = M2C_FIELD(temp_r3_2, u16 *, 0xA);
    temp_r3_3 = temp_r3_2 + 0x20;
    if ((s32) var_r30 != -1) {
        goto block_7;
    }
    var_r30 = 0;
block_7:
    if ((s32) var_r30 < (s32) var_r5) {
        goto block_9;
    }
    return 0U;
block_9:
    if (arg2 == 0) {
        goto block_17;
    }
    temp_r0_2 = var_r30 << 7;
    temp_r3_4 = temp_r3_3 + temp_r0_2;
    M2C_FIELD(arg2, f32 *, 0) = (f32) *(temp_r3_3 + temp_r0_2);
    M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(temp_r3_4, f32 *, 4);
    M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(temp_r3_4, f32 *, 8);
    M2C_FIELD(arg2, f32 *, 0xC) = (f32) M2C_FIELD(temp_r3_4, f32 *, 0xC);
    goto block_17;
block_11:
    var_r5 = M2C_FIELD(temp_r3, u16 *, 0xA);
    if ((s32) var_r30 < (s32) var_r5) {
        goto block_13;
    }
    return 0U;
block_13:
    if (arg2 == 0) {
        goto block_17;
    }
    if ((s32) var_r30 != -1) {
        goto block_16;
    }
    M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x10);
    M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
    M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x18);
    M2C_FIELD(arg2, f32 *, 0xC) = (f32) M2C_FIELD(temp_r3, f32 *, 0x1C);
    goto block_17;
block_16:
    temp_r4 = (void *) (temp_r3 + 0x20 + (var_r30 << 7));
    M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(temp_r4, f32 *, 0);
    M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
    M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
    M2C_FIELD(arg2, f32 *, 0xC) = (f32) M2C_FIELD(temp_r4, f32 *, 0xC);
block_17:
    return (u32) var_r5;
}
