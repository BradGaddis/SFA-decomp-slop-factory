#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern const f32 lbl_80388AB4;
extern const f32 lbl_80388AB8;
extern f32 lbl_80388AC0;
extern f32 lbl_80388AC4;
extern const f64 lbl_80388AF0;

void fn_800A0170(u32 arg0, u32 arg1) {
    f32 temp_f2;
    f32 temp_f31;
    s32 temp_r27;
    s32 temp_r28;
    s32 temp_r3_2;
    s32 var_r27;
    s32 var_r28;
    u8 var_r31;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r30;

    __typeof__(fn_800A8E6C(0x46, temp_r27 + 0x30 + var_r28)) __m2c_bw1;
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_2;
    }
    goto block_3;
block_2:
    var_r31 = 0x24;
    fn_800A8D94(0, 0);
    goto block_4;
block_3:
    var_r31 = 0x18;
    fn_800A8D94(0, 0);
block_4:
    temp_f31 = (f32) var_r31 * lbl_80388AC4;
    fn_800A8DA8((s32) var_r31);
    temp_r3 = fn_800A8E98(arg0, arg1, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    var_r30 = temp_r3;
    temp_r3_2 = fn_800A9068((void *) temp_r3);
    temp_r28 = var_r31 * temp_r3_2;
    temp_f2 = lbl_80388AB4 - (f32) (temp_r28 + 0x28);
    temp_r27 = (s32) (temp_f2 * lbl_80388AC0);
    fn_800A1160(0x10003A0FU, 0x38U, (u32) temp_r27, ((s32)0), ((s32)0), lbl_80388AB8, temp_f2, (f32) lbl_80388AF0, lbl_80388AB4, ((s32)0), ((s32)0), ((s32)0));
    fn_800A0FF0(0x10003A10U, 0x38U, temp_r27 + 0x28, ((s32)0), ((s32)0), lbl_80388AB8, lbl_80388AB8, temp_f31 * (f32) temp_r3_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_ret = fn_800A1160(0x10003A11U, 0x38U, temp_r27 + temp_r28 + 0x28, ((s32)0), ((s32)0), lbl_80388AB8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A70F4(temp_ret, (s32) (u32) (u64) temp_ret);
    fn_800A8DF0(((s32)0), ((s32)0));
    var_r27 = 0;
    var_r28 = 0;
    goto loop_13;
block_5:
    if (var_r27 != 1) {
        goto block_7;
    }
    fn_800A7134(((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_8;
block_7:
    fn_800A7134(((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_8:
    __m2c_bw1 = (fn_800A8E6C(0x46, temp_r27 + 0x30 + var_r28));
    fn_800A8278(0x1F4U, var_r30, 1U, (*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0));
loop_9:
    temp_r0 = M2C_FIELD(var_r30, u32 *, 4);
    var_r30 += 4;
    if (temp_r0 == 0U) {
        goto block_11;
    }
    if ((u32) (M2C_FIELD(var_r30, M2C_UNK *, 0) + 0x10000) != 0xFFFF) {
        goto loop_9;
    }
block_11:
    if ((u32) M2C_FIELD(var_r30, M2C_UNK *, 0) == 0U) {
        goto block_14;
    }
    var_r28 += var_r31;
    var_r27 += 1;
    var_r30 += 4;
loop_13:
    if ((var_r27 < temp_r3_2) != 0) {
        goto block_5;
    }
block_14:
    return;
}
