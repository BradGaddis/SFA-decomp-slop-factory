#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;
__declspec(section ".data") extern M2C_UNK lbl_80325948;
extern const f32 lbl_8038AFA4;

u32 fn_8018B190(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    f32 var_f0;
    s32 temp_cr0_lt;
    s32 temp_r0;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;
    void *temp_r3;
    void *temp_r3_3;

    if (arg1 == 0) {
        goto block_2;
    }
    temp_r6 = M2C_FIELD(arg1, s32 *, 0);
    if (temp_r6 < 0x100) {
        goto block_3;
    }
block_2:
    return 0x80000019U;
block_3:
    if (arg1 == 0) {
        goto block_5;
    }
    if (temp_r6 < 0x100) {
        goto block_6;
    }
block_5:
    var_f0 = lbl_8038AFA4;
    goto block_7;
block_6:
    var_f0 = M2C_FIELD(arg1, f32 *, 0x10);
block_7:
    *((u8 *)&lbl_80325948 + (temp_r6 * 0x10)) = -var_f0 / (f32) arg0;
    temp_r31 = M2C_FIELD(arg1, s32 *, 0);
    temp_r0 = temp_r31 * 0x10;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (*((u8 *)&lbl_80325948 + temp_r0) != lbl_8038AFA4) {
        goto block_18;
    }
    if (temp_r31 < 0) {
        goto block_12;
    }
    if (temp_r31 >= 0x100) {
        goto block_12;
    }
    if ((u32) *((u8 *)&lbl_80301848 + (temp_r31 * 4)) == 0U) {
        goto block_12;
    }
    temp_r5 = temp_r31 * 0x48;
    *((u8 *)&lbl_802FD048 + temp_r5) = 4;
    temp_r3 = (u8 *)&lbl_802FD048 + temp_r5;
    M2C_FIELD(temp_r3, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
block_12:
    fn_80194548((s32) arg1);
    temp_r3_2 = fn_8018CE38(M2C_FIELD(((u8 *)&lbl_802FD048 + (temp_r31 * 0x48)), s32 *, 0x2C), temp_r31 + 1);
    temp_cr0_lt = temp_r3_2 < 0;
    if (temp_cr0_lt != 0) {
        goto block_17;
    }
    if (temp_cr0_lt != 0) {
        goto block_17;
    }
    if (temp_r3_2 >= 0x100) {
        goto block_17;
    }
    if ((u32) *((u8 *)&lbl_80301848 + (temp_r3_2 * 4)) == 0U) {
        goto block_17;
    }
    temp_r4 = temp_r3_2 * 0x48;
    *((u8 *)&lbl_802FD048 + temp_r4) = 4;
    temp_r3_3 = (u8 *)&lbl_802FD048 + temp_r4;
    M2C_FIELD(temp_r3_3, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x14);
block_17:
    return 0U;
block_18:
    M2C_FIELD(((u8 *)&lbl_80325948 + temp_r0), u32 *, 4) = arg0;
    M2C_FIELD(((u8 *)&lbl_80325948 + (M2C_FIELD(arg1, s32 *, 0) * 0x10)), u32 *, 0xC) = arg1;
    M2C_FIELD(((u8 *)&lbl_80325948 + (M2C_FIELD(arg1, s32 *, 0) * 0x10)), s32 *, 8) = 1;
    return 0U;
}