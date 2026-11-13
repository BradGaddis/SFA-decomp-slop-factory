#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern f32 lbl_80388AB4;
extern const f32 lbl_80388AB8;
extern f32 lbl_80388AC0;
extern f32 lbl_80388AC4;
extern f32 lbl_80388AD0;
extern f32 lbl_80388AD4;
extern const f64 lbl_80388AF0;

void fn_800A03A4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0) {
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r24_3;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_ret_2;
    s32 var_r29;
    u8 var_r28;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_3;
    u32 var_r3;
    u32 var_r4;
    u32 var_r4_2;
    u32 b0;

    __typeof__(fn_800A8E6C(0x46, temp_r30_2)) __m2c_bw1;
    __typeof__(fn_800A8E6C(temp_r31, temp_r30_2)) __m2c_bw2;
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_2;
    }
    goto block_3;
block_2:
    var_r28 = 0x24;
    fn_800A8D94(0, 0);
    goto block_4;
block_3:
    var_r28 = 0x18;
    fn_800A8D94(0, 0);
block_4:
    temp_f31 = (f32) var_r28 * lbl_80388AC4;
    fn_800A8DA8((s32) var_r28);
    temp_r3 = fn_800A8E98(arg0, arg2, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    if (temp_r3 != 0) {
        goto block_6;
    }
    temp_f2 = lbl_80388AB4 - (f32) (var_r28 + 0x28);
    temp_r24 = (s32) (temp_f2 * lbl_80388AC0);
    fn_800A1160(0x10003A0FU, 0x38U, (u32) temp_r24, ((s32)0), ((s32)0), lbl_80388AB8, temp_f2, lbl_80388AB4, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A0FF0(0x10003A10U, 0x38U, temp_r24 + 0x28, ((s32)0), ((s32)0), lbl_80388AB8, lbl_80388AB8, temp_f31 * lbl_80388AB8, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A1160(0x10003A11U, 0x38U, temp_r24 + var_r28 + 0x28, ((s32)0), ((s32)0), lbl_80388AB8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A719C(0x46, temp_r24 + 0x30);
    fn_800A70F4(((s32)0), ((s32)0));
    fn_800A6CF4(0x1F4U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return;
block_6:
    var_r29 = fn_800A9068((void *) temp_r3);
    if ((s32) arg3 == 0) {
        goto block_8;
    }
    var_r29 += 1;
block_8:
    temp_r30 = var_r28 * var_r29;
    temp_f2_2 = lbl_80388AB4 - (f32) (temp_r30 + 0x28);
    temp_r24_2 = (s32) (temp_f2_2 * lbl_80388AC0);
    fn_800A1160(0x10003A0FU, 0x38U, (u32) temp_r24_2, ((s32)0), ((s32)0), lbl_80388AB8, temp_f2_2, (f32) lbl_80388AF0, lbl_80388AB4, ((s32)0), ((s32)0), ((s32)0));
    fn_800A0FF0(0x10003A10U, 0x38U, temp_r24_2 + 0x28, ((s32)0), ((s32)0), lbl_80388AB8, lbl_80388AB8, (temp_f31 * (f32) var_r29) + lbl_80388AD0, (f32) lbl_80388AF0, ((s32)0), ((s32)0), ((s32)0));
    fn_800A1160(0x10003A11U, 0x38U, (u32) (s32) (lbl_80388AD4 + (f32) (temp_r24_2 + temp_r30 + 0x28)), ((s32)0), ((s32)0), lbl_80388AB8, (f32) lbl_80388AF0, lbl_80388AD4, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r30_2 = temp_r24_2 + 0x30;
    fn_800A719C(0x46, temp_r30_2 - 0x18);
    fn_800A70F4(((s32)0), ((s32)0));
    fn_800A7134(((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((s32) arg3 == 0) {
        goto block_23;
    }
    temp_r24_3 = temp_r30_2 + ((var_r28 * (var_r29 - 1)) + 0xC);
    fn_800A719C(0xF6, temp_r24_3);
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
    goto block_21;
    }
block_11:
    fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A719C(0x164, temp_r24_3);
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        goto block_13;
    }
block_13:
    fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((s32) arg3 != 1) {
        goto block_18;
    }
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_11;
    }
    goto block_17;
block_16:
    var_r4 = 0xD8;
    goto block_22;
block_17:
    var_r4 = 0xD8;
    goto block_22;
block_18:
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_20;
    }
        goto block_16;
block_20:
    var_r4 = 0x152;
    goto block_22;
block_21:
    var_r4 = 0x149;
block_22:
    fn_800A1160(0x10003A17U, var_r4, temp_r24_3 - 4, ((s32)0), ((s32)0), farg0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_23:
    fn_800A70F4(((s32)0), ((s32)0));
    fn_800A8DF0(((s32)0), ((s32)0));
    fn_800A7134(((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if (arg1 == 0) {
        goto block_25;
    }
    if ((s8) M2C_FIELD(arg1, M2C_UNK *, 0) != 0) {
        goto block_26;
    }
block_25:
    __m2c_bw1 = (fn_800A8E6C(0x46, temp_r30_2));
    temp_ret = fn_800A8278(0x1F4U, temp_r3, (u32) var_r29, (*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0));
    var_r3 = temp_ret;
    var_r4_2 = (u32) (u64) temp_ret;
    goto block_27;
block_26:
  temp_ret_2 = fn_800A6FE8((void *) arg1);
   temp_r3_2 = temp_ret_2;
    temp_r3_3 = fn_800A8534(temp_r3, (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0));
    temp_r3_4 = (0x1E0 - temp_r3_2) - temp_r3_3;
    temp_r31 = ((s32) ((temp_r3_4 >> 0x1FU) + temp_r3_4) >> 1) + 0x38;
    __m2c_bw2 = (fn_800A8E6C(temp_r31, temp_r30_2));
    fn_800A8774(temp_r3, (u32) var_r29, ((s32)0), ((s32)0), (*( f32 *)(void *)&__m2c_bw2), ((s32)0));
    fn_800A719C(temp_r3_3 + (temp_r31 + 0xC), temp_r30_2);
    fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A719C(temp_r3_2 + (temp_r31 + temp_r3_3 + 0x18), temp_r30_2);
    /* add `extern f32 fn_800A6738(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_3 = fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r3 = temp_ret_3;
    var_r4_2 = (u32) (u64) temp_ret_3;
block_27:
    fn_800A70F4((s32) var_r3, (s32) var_r4_2);
    fn_800A8DF0(((s32)0), ((s32)0));
    return;
}
