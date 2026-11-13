#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_803358E8;

u32 fn_801949DC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r28;
    u32 temp_r0;
    u32 temp_r6_2;
    void *temp_r30;
    void *temp_r3;
    void *temp_r6;

    if ((s32) arg0 < 0) {
        goto block_2;
    }
    if ((s32) arg0 < 0x10) {
        goto block_3;
    }
block_2:
    return -1U;
block_3:
  temp_r0 = (arg1 << 0x1B) - temp_r6_2;
     temp_r6_2 = arg1 >> 0x1FU;
    if ((((temp_r0 << 5) | (temp_r0 >> 0x1BU)) + temp_r6_2) == 0) {
        goto block_5;
    }
    return -1U;
block_5:
    if (arg2 != 0) {
        goto block_7;
    }
    return 0U;
block_7:
    temp_r6 = (u8 *)&lbl_803358E8 + (arg0 * 0x5C);
    if ((s32) M2C_FIELD(temp_r6, s32 *, 0x3C) != -1) {
        goto block_9;
    }
    return -1U;
block_9:
    temp_r0_2 = M2C_FIELD(temp_r6, s32 *, 0x58);
    if (temp_r0_2 == 4) {
        goto block_14;
    }
    if (4 <= temp_r0_2) {
        goto block_22;
    }
    if (temp_r0_2 >= 2) {
        goto block_21;
    }
    if (temp_r0_2 >= 0) {
        goto block_14;
    }
    goto block_22;
block_14:
    temp_r5 = arg2 & 0xFFFFFFE0;
    if (temp_r5 != 0) {
        goto block_16;
    }
    return -1U;
block_16:
  temp_r30 = (u8 *)&lbl_803358E8 + temp_r4;
     temp_r4 = arg0 * 0x5C;
    if ((s32) M2C_FIELD(temp_r30, s32 *, 0x54) == 1) {
        goto block_19;
    }
    temp_r3 = (u8 *)&lbl_803358E8 + temp_r4;
    M2C_FIELD(temp_r30, s32 *, 0x54) = 1;
    /* add `extern f32 fn_8013C790(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r28 = fn_8013C790(temp_r3, (void *) arg1, temp_r5, M2C_FIELD(temp_r3, s32 *, 0x48), M2C_FIELD(temp_r3, s32 *, 0x40));
    M2C_FIELD(temp_r30, s32 *, 0x54) = 0;
    if (var_r28 < 0) {
        goto block_20;
    }
    M2C_FIELD(temp_r3, s32 *, 0x48) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x48) + var_r28);
    DCInvalidateRange((void *) arg1, var_r28);
    goto block_20;
block_19:
    var_r28 = -1;
block_20:
    return (u32) var_r28;
block_21:
    return fn_8019706C(arg0, arg1, arg2, M2C_FIELD(temp_r6, u32 *, 0x48));
block_22:
    return -1U;
}
