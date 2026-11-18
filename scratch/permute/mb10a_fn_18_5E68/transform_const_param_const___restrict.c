#include "types.h"

__declspec(section ".data") extern s16 lbl_18_data_8;
__declspec(section ".data") extern f32 lbl_18_rodata_160;
__declspec(section ".data") extern f32 lbl_18_rodata_16C;
__declspec(section ".data") extern f32 lbl_18_rodata_74;

void fn_18_5E68(u8 const * __restrict arg0) {
    u8 *self = arg0;
    f32 sp30;
    s32 sp2C;
    s32 sp28;
    f32 sp20;
    M2C_UNK sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f1;
    f32 temp_f2;
    s16 *var_r30;
    s32 temp_r6;
    s32 var_r27;
    s32 var_r28;
    u32 *temp_r3;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *temp_r3_4;
    u32 *temp_r3_5;
    void *temp_r3_6;
    void *temp_r5;
    u8 *var_r31;
    u32 b0;

    temp_r3 = M2C_FIELD(self, u32 **, 0x3C);
    if (temp_r3 == NULL) {
        goto block_3;
    }
    if ((u32) *temp_r3 == (u32) M2C_FIELD(self, u32 *, 0x50)) {
        goto block_3;
    }
    M2C_FIELD(self, u32 **, 0x3C) = NULL;
block_3:
    temp_r3_2 = M2C_FIELD(self, u32 **, 0x40);
    if (temp_r3_2 == NULL) {
        goto block_6;
    }
    if ((u32) *temp_r3_2 == (u32) M2C_FIELD(self, u32 *, 0x54)) {
        goto block_6;
    }
    M2C_FIELD(self, u32 **, 0x40) = NULL;
block_6:
    temp_r5 = self + 8;
    temp_r3_3 = M2C_FIELD(self, u32 **, 0x44);
    if (temp_r3_3 == NULL) {
        goto block_9;
    }
    if ((u32) *temp_r3_3 == (u32) M2C_FIELD(temp_r5, u32 *, 0x50)) {
        goto block_9;
    }
    M2C_FIELD(temp_r5, s32 *, 0x3C) = 0;
block_9:
    temp_r3_4 = M2C_FIELD(temp_r5, u32 **, 0x40);
    if (temp_r3_4 == NULL) {
        goto block_12;
    }
    if ((u32) *temp_r3_4 == (u32) M2C_FIELD(temp_r5, u32 *, 0x54)) {
        goto block_12;
    }
    M2C_FIELD(temp_r5, u32 **, 0x40) = NULL;
block_12:
    temp_r3_5 = M2C_FIELD(temp_r5, u32 **, 0x44);
    if (temp_r3_5 == NULL) {
        goto block_15;
    }
    if ((u32) *temp_r3_5 == (u32) M2C_FIELD(temp_r5, u32 *, 0x58)) {
        goto block_15;
    }
    M2C_FIELD(temp_r5, u32 **, 0x44) = NULL;
block_15:
    if ((u8) M2C_FIELD(M2C_FIELD(self, void **, 0x38), u8 *, 0xE9) == 0) {
        goto block_21;
    }
    var_r31 = self;
    var_r30 = &lbl_18_data_8;
    var_r27 = 0;
    var_r28 = 0;
loop_17:
    if ((u32) M2C_FIELD(var_r31, u32 *, 0x3C) != 0) {
        goto block_19;
    }
    temp_r3_6 = M2C_FIELD(self, void **, 0x38);
    /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r6 = fn_8015F1BC(M2C_FIELD(temp_r3_6, f32 *, 0xC8), M2C_FIELD(temp_r3_6, f32 *, 0xD0), ((s32)0)) + 0x10000;
    sp2C = 0;
    sp28 = (temp_r6 + *var_r30) - 0x8000;
    sp30 = lbl_18_rodata_16C;
    fn_8003C754(&sp1C, &sp28);
    temp_f2 = sp20;
    temp_f1 = temp_f2 - lbl_18_rodata_160;
    sp8 = 0;
    spA = (s16) sp28;
    sp20 = temp_f1;
    spC = 0;
    sp18 = lbl_18_rodata_74;
    sp14 = lbl_18_rodata_74;
    sp10 = lbl_18_rodata_74;
    M2C_FIELD(var_r31, u32 *, 0x3C) = fn_80099F6C((u32) self, (u32) &sp1C, (u32) &sp8, (u32) &sp10, 0U, temp_f1, temp_f2, ((s32)0), ((s32)0), ((s32)0));
    var_r27 += 1;
    var_r30 += 2;
    M2C_FIELD(var_r31, u8 ***, 0x50) = (unsigned char **) ((s32) *M2C_FIELD(var_r31, u8 ***, 0x3C));
    if ((5 <= var_r27) != 0) {
        goto block_20;
    }
block_19:
    var_r28 += 1;
    var_r31 += 4;
    if ((var_r28 < 5) != 0) {
        goto loop_17;
    }
block_20:
    M2C_FIELD(M2C_FIELD(self, void **, 0x38), u8 *, 0xE9) = 0U;
block_21:
    return;
}
