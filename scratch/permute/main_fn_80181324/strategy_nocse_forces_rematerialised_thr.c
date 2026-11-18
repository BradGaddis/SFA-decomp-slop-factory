#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FCB08;
extern const f32 lbl_8038AEE0;
extern f32 lbl_8038AEE4;

void fn_80181324(u32 arg0) {
    f32 temp_f1;
    f32 __attribute__((aligned(16))) temp_f2;
    s32 __attribute__((aligned(16))) temp_r0;
    s32 __attribute__((aligned(16))) temp_r4;
    s32 temp_r5;
    u16 var_r0;
    u16 var_r0_2;
    u16 var_r0_3;
    u16 var_r0_4;
    u16 var_r0_5;
    u16 var_r0_6;
    u32 var_r30;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r4_2;
    u8 temp_r3_2;
    void *temp_r3;

    M2C_FIELD(arg0, s32 *, 4) = 0;
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x10);
    temp_r3 = (u8 *)&lbl_802FCB08 + (M2C_FIELD(arg0, s32 *, 0x38) * 0xC);
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) M2C_FIELD(temp_r3, u16 *, 0);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x10);
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) ~(temp_r0 | temp_r0);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x10);
    M2C_FIELD(arg0, s32 *, 8) = (s32) (temp_r4 & (temp_r4 ^ temp_r5));
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) & (M2C_FIELD(arg0, s32 *, 0x10) ^ temp_r5));
    temp_r0_2 = M2C_FIELD(temp_r3, u8 *, 4);
    if ((s8) temp_r0_2 >= -0x4A) {
        goto block_2;
    }
    var_r0 = -0x100U;
    goto block_5;
block_2:
    if ((s8) temp_r0_2 < 0x4A) {
        goto block_4;
    }
    var_r0 = 0xFF;
    goto block_5;
block_4:
    var_r0 = ((s8) temp_r0_2 << 8) / 74;
block_5:
    M2C_FIELD(arg0, u16 *, 0x18) = var_r0;
    temp_r0_3 = M2C_FIELD(temp_r3, u8 *, 5);
    if ((s8) temp_r0_3 >= -0x4A) {
        goto block_7;
    }
    var_r0_2 = -0x100U;
    goto block_10;
block_7:
    if ((s8) temp_r0_3 < 0x4A) {
        goto block_9;
    }
    var_r0_2 = 0xFF;
    goto block_10;
block_9:
    var_r0_2 = ((s8) temp_r0_3 << 8) / 74;
block_10:
    M2C_FIELD(arg0, u16 *, 0x1A) = var_r0_2;
    temp_r0_4 = M2C_FIELD(temp_r3, u8 *, 2);
    if ((s8) temp_r0_4 >= -0x57) {
        goto block_12;
    }
    var_r0_3 = -0x100U;
    goto block_15;
block_12:
    if ((s8) temp_r0_4 < 0x57) {
        goto block_14;
    }
    var_r0_3 = 0xFF;
    goto block_15;
block_14:
    var_r0_3 = ((s8) temp_r0_4 << 8) / 87;
block_15:
    M2C_FIELD(arg0, u16 *, 0x1C) = var_r0_3;
    temp_r0_5 = M2C_FIELD(temp_r3, u8 *, 3);
    if ((s8) temp_r0_5 >= -0x57) {
        goto block_17;
    }
    var_r0_4 = -0x100U;
    goto block_20;
block_17:
    if ((s8) temp_r0_5 < 0x57) {
        goto block_19;
    }
    var_r0_4 = 0xFF;
    goto block_20;
block_19:
    var_r0_4 = ((s8) temp_r0_5 << 8) / 87;
block_20:
    M2C_FIELD(arg0, u16 *, 0x1E) = var_r0_4;
    temp_r4_2 = M2C_FIELD(temp_r3, u8 *, 6);
    if ((s32) temp_r4_2 >= 0x1E) {
        goto block_22;
    }
    var_r0_5 = 0;
    goto block_25;
block_22:
    if ((s32) temp_r4_2 < 0xB4) {
        goto block_24;
    }
    var_r0_5 = 0xFF;
    goto block_25;
block_24:
    var_r0_5 = ((temp_r4_2 - 0x1E) << 8) / 150;
block_25:
    M2C_FIELD(arg0, u16 *, 0x30) = var_r0_5;
    temp_r3_2 = M2C_FIELD(temp_r3, u8 *, 7);
    if ((s32) temp_r3_2 >= 0x1E) {
        goto block_27;
    }
    var_r0_6 = 0;
    goto block_30;
block_27:
    if ((s32) temp_r3_2 < 0xB4) {
        goto block_29;
    }
    var_r0_6 = 0xFF;
    goto block_30;
block_29:
    var_r0_6 = ((temp_r3_2 - 0x1E) << 8) / 150;
block_30:
    M2C_FIELD(arg0, u16 *, 0x32) = var_r0_6;
  temp_f2 = M2C_FIELD(arg0, f32 *, 0x3C);
     var_r30 = 0U;
    if (!(temp_f2 < lbl_8038AEE0)) {
        goto block_32;
    }
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_8038AEE0;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_8038AEE0;
    fn_80142CA4(M2C_FIELD(arg0, s32 *, 0x38), 2);
    goto block_35;
block_32:
    if (!(temp_f2 > lbl_8038AEE0)) {
        goto block_35;
    }
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + temp_f2);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x40);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    keep the source, add -opt nocse so lbl_8038AEE4 is reloaded per chain {
        goto block_35;
    }
    var_r30 = 1U;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (temp_f1 - lbl_8038AEE4);
block_35:
    if ((u32) M2C_FIELD(arg0, u32 *, 0x44) == var_r30) {
        goto block_37;
    }
    fn_80142CA4(M2C_FIELD(arg0, s32 *, 0x38), (s32) var_r30);
    M2C_FIELD(arg0, u32 *, 0x44) = var_r30;
block_37:
    return;
}
