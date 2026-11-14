#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D19E0;
extern s32 lbl_80386038;
extern const f32 lbl_80388E50;
extern const f32 lbl_80388E70;
extern const f32 lbl_80388E78;
extern f32 lbl_80388E7C;

u32 fn_800A9104(u32 arg0) {
    s16 var_r4;
    s16 var_r4_2;
    s16 var_r4_3;
    s16 var_r4_4;
    s32 temp_r0;
    u32 b0;
    u8 *var_r6;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r5;
    s32 temp_r5_2;
    void *temp_r6_3;
    s32 var_ctr;
    s32 var_r5;
    void *temp_r4;
    u8 *temp_r6;
    u8 *temp_r6_2;
    s32 temp_r0_2;
    s32 temp_r5_3;

    lbl_80386038 = M2C_ERROR(/* Read from unset register $r4 */);
    fn_8017BC00();
    temp_r4 = (u8 *)&lbl_802D19E0 + 0x2C0;
    M2C_FIELD(temp_r4, s32 *, 4) = 0;
    M2C_FIELD(temp_r4, s32 *, 8) = 0;
    M2C_FIELD(temp_r4, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r4, f32 *, 0x14) = (f32) lbl_80388E50;
    if (M2C_FIELD(temp_r4, f32 *, 0x14)) M2C_FIELD(temp_r4, s16 *, 0x20) = 0x10;
    M2C_FIELD(temp_r4, s16 *, 0x22) = 0x10;
    M2C_FIELD(temp_r4, f32 *, 0x18) = (f32) lbl_80388E70;
    M2C_FIELD(temp_r4, f32 *, 0x1C) = (f32) lbl_80388E70;
    M2C_FIELD(temp_r4, s8 *, 0x27) = 0xFF;
    M2C_FIELD(temp_r4, s8 *, 0x28) = 0xFF;
    M2C_FIELD(temp_r4, s8 *, 0x29) = 0xFF;
    M2C_FIELD(temp_r4, s8 *, 0x2A) = 0xFF;
    if ((s32) arg0 == 1) {
        goto block_2;
    }
    goto block_3;
block_2:
    M2C_FIELD(temp_r4, s8 *, 0x24) = 0x24;
    goto block_4;
block_3:
    M2C_FIELD(temp_r4, s8 *, 0x24) = 0x18;
block_4:
    var_r5 = 0;
    M2C_FIELD(&lbl_802D19E0, s32 *, 0x2C0) = 1;
    var_r6 = (u8 *)&lbl_802D19E0 + 0x320;
    M2C_FIELD(((u8 *)&lbl_802D19E0 + 0x2C0), s8 *, 0x25) = 0;
    var_ctr = 4;
loop_5:
    var_r4 = 0xFFFF;
    temp_r0 = var_r5 / 16;
    if (temp_r0 >= 0xE0) {
        goto block_7;
    }
    var_r4 = ((temp_r0 << 7) & 0x7000) | 0xFFF;
block_7:
    temp_r5 = var_r5 + 0xFF;
    M2C_FIELD(var_r6, s16 *, 0) = var_r4;
    var_r4_2 = 0xFFFF;
    temp_r0_2 = temp_r5 / 16;
    temp_r6 = var_r6 + 2;
    if (0xE0 <= temp_r0_2) {
        goto block_9;
    }
    var_r4_2 = ((temp_r0_2 << 7) & 0x7000) | 0xFFF;
block_9:
    temp_r5_2 = temp_r5 + 0xFF;
    M2C_FIELD(var_r6, s16 *, 2) = var_r4_2;
    var_r4_3 = 0xFFFF;
    temp_r0_3 = temp_r5_2 / 16;
    temp_r6_2 = temp_r6 + 2;
    if (temp_r0_3 >= 0xE0) {
        goto block_11;
    }
    var_r4_3 = ((temp_r0_3 << 7) & 0x7000) | 0xFFF;
block_11:
    temp_r5_3 = temp_r5_2 + 0xFF;
    M2C_FIELD(temp_r6, s16 *, 2) = var_r4_3;
    var_r4_4 = 0xFFFF;
    temp_r0_4 = temp_r5_3 / 16;
    if (temp_r0_4 >= 0xE0) {
        goto block_13;
    }
    var_r4_4 = ((temp_r0_4 << 7) & 0x7000) | 0xFFF;
block_13:
    M2C_FIELD(temp_r6_2, s16 *, 2) = var_r4_4;
    var_r5 = temp_r5_3 + 0xFF;
    var_r6 = temp_r6_2 + 2 + 2;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_5;
    }
    fn_8012F134((u32) ((u8 *)&lbl_802D19E0 + 0x320), 0x20U, (u32) var_r5);
    temp_r6_3 = (u8 *)&lbl_802D19E0 + 0x260;
    M2C_FIELD(&lbl_802D19E0, f32 *, 0x260) = (f32) lbl_80388E50;
    M2C_FIELD(temp_r6_3, f32 *, 4) = (f32) lbl_80388E50;
    M2C_FIELD(temp_r6_3, f32 *, 8) = (f32) lbl_80388E78;
    M2C_FIELD(temp_r6_3, f32 *, 0x10) = (f32) lbl_80388E50;
    M2C_FIELD(temp_r6_3, f32 *, 0x14) = (f32) lbl_80388E50;
    M2C_FIELD(temp_r6_3, f32 *, 0x18) = (f32) lbl_80388E7C;
    M2C_FIELD(temp_r6_3, f32 *, 0x1C) = (f32) lbl_80388E7C;
    M2C_FIELD(temp_r6_3, s32 *, 0x40) = 0x01000004;
    M2C_FIELD(temp_r6_3, f32 *, 0x20) = (f32) lbl_80388E70;
    M2C_FIELD(temp_r6_3, f32 *, 0x24) = (f32) lbl_80388E70;
    M2C_FIELD(temp_r6_3, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r6_3, f32 *, 0x30) = (f32) lbl_80388E70;
    M2C_FIELD(temp_r6_3, f32 *, 0x34) = (f32) lbl_80388E70;
    M2C_FIELD(temp_r6_3, f32 *, 0x38) = (f32) lbl_80388E70;
    M2C_FIELD(temp_r6_3, f32 *, 0x3C) = (f32) lbl_80388E70;
    M2C_FIELD(temp_r6_3, s32 *, 0x44) = 0x7FFFFFF0;
    M2C_FIELD(temp_r6_3, s32 *, 0x28) = 0;
    return 0x80000000U;
}
