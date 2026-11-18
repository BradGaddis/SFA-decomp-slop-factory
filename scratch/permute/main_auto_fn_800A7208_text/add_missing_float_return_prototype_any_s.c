#include "types.h"

extern s32 fn_8013299C();                                  /* extern */
extern M2C_UNK memcpy();       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802D1660;
extern u32 lbl_80386030;
extern const f32 lbl_80388E20;
extern const f32 lbl_80388E3C;
extern f32 lbl_80388E44;
extern f32 lbl_80388E48;

s32 fn_800A7208(void) {
    s16 var_r4;
    s16 var_r4_2;
    s16 var_r4_3;
    s16 var_r4_4;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 var_ctr;
    s32 var_r9;
    u16 temp_r5;
    u32 temp_r3;
    u8 *temp_r10;
    u8 *temp_r10_2;
    void *temp_r30;
    void *temp_r4;
    void *temp_r6;
    void *temp_r8;
    u8 *var_r10;

    if ((u32) lbl_80386030 == 0) {
        goto block_2;
    }
    return 1;
block_2:
    temp_r4 = (u8 *)&lbl_802D1660 + 0x340;
    temp_r30 = (u8 *)&lbl_802D1660 + 0x2C0 + 0x2C;
    M2C_FIELD(temp_r4, f32 *, 0x28) = (f32) lbl_80388E3C;
    M2C_FIELD(temp_r4, f32 *, 0x14) = (f32) lbl_80388E3C;
    M2C_FIELD(&lbl_802D1660, f32 *, 0x340) = (f32) lbl_80388E3C;
    M2C_FIELD(temp_r4, f32 *, 0x2C) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r4, f32 *, 0x24) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r4, f32 *, 0x20) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r4, f32 *, 0x1C) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r4, f32 *, 0x18) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r4, f32 *, 0x10) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r4, f32 *, 0xC) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r4, f32 *, 8) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r4, f32 *, 4) = (f32) lbl_80388E20;
    memcpy(temp_r30, temp_r4, 0x30, lbl_80388E3C);
    DCFlushRange(temp_r30, 0x30);
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8015FFD4(0x20120);
    lbl_80386030 = temp_r3;
    if (temp_r3 != 0) {
        goto block_4;
    }
    return -2;
block_4:
    if (fn_8013299C() != 0) {
        goto block_6;
    }
    return -3;
block_6:
    temp_r8 = (u8 *)&lbl_802D1660 + 0x2C0;
    var_r9 = 0;
    M2C_FIELD(temp_r8, s32 *, 4) = 0;
    M2C_FIELD(temp_r8, s32 *, 8) = 0;
    var_r10 = (u8 *)&lbl_802D1660 + 0x320;
    M2C_FIELD(temp_r8, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r8, f32 *, 0x14) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r8, s16 *, 0x20) = 0x10;
    M2C_FIELD(temp_r8, s16 *, 0x22) = 0x10;
    M2C_FIELD(temp_r8, s8 *, 0x27) = 0xFF;
    M2C_FIELD(temp_r8, s8 *, 0x28) = 0xFF;
    M2C_FIELD(temp_r8, s8 *, 0x29) = 0xFF;
    M2C_FIELD(temp_r8, s8 *, 0x2A) = 0xFF;
    M2C_FIELD(temp_r8, f32 *, 0x18) = (f32) lbl_80388E3C;
    M2C_FIELD(temp_r8, f32 *, 0x1C) = (f32) lbl_80388E3C;
    M2C_FIELD(temp_r8, s8 *, 0x26) = 0;
    temp_r5 = M2C_FIELD(lbl_80386030, u16 *, 0x12);
    M2C_FIELD(temp_r8, s8 *, 0x24) = (s8) temp_r5;
    M2C_FIELD(&lbl_802D1660, s32 *, 0x2C0) = 1;
    var_ctr = 4;
loop_7:
    var_r4 = 0xFFFF;
    temp_r0 = var_r9 / 16;
    if (temp_r0 >= 0xE0) {
        goto block_9;
    }
    var_r4 = ((temp_r0 << 7) & 0x7000) | 0xFFF;
block_9:
    temp_r9 = var_r9 + 0xFF;
    M2C_FIELD(var_r10, s16 *, 0) = var_r4;
    var_r4_2 = 0xFFFF;
    temp_r0_2 = temp_r9 / 16;
    temp_r10 = var_r10 + 2;
    if (temp_r0_2 >= 0xE0) {
        goto block_11;
    }
    var_r4_2 = ((temp_r0_2 << 7) & 0x7000) | 0xFFF;
block_11:
    temp_r9_2 = temp_r9 + 0xFF;
    M2C_FIELD(var_r10, s16 *, 2) = var_r4_2;
    var_r4_3 = 0xFFFF;
    temp_r0_3 = temp_r9_2 / 16;
    temp_r10_2 = temp_r10 + 2;
    if (temp_r0_3 >= 0xE0) {
        goto block_13;
    }
    var_r4_3 = ((temp_r0_3 << 7) & 0x7000) | 0xFFF;
block_13:
    temp_r9_3 = temp_r9_2 + 0xFF;
    M2C_FIELD(temp_r10, s16 *, 2) = var_r4_3;
    var_r4_4 = 0xFFFF;
    temp_r0_4 = temp_r9_3 / 16;
    if (temp_r0_4 >= 0xE0) {
        goto block_15;
    }
    var_r4_4 = ((temp_r0_4 << 7) & 0x7000) | 0xFFF;
block_15:
    M2C_FIELD(temp_r10_2, s16 *, 2) = var_r4_4;
    var_r9 = temp_r9_3 + 0xFF;
    var_r10 = temp_r10_2 + 2 + 2;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_7;
    }
    fn_8012F134((u32) ((u8 *)&lbl_802D1660 + 0x320), 0x20U, (u32) temp_r5);
    temp_r6 = (u8 *)&lbl_802D1660 + 0x260;
    M2C_FIELD(&lbl_802D1660, f32 *, 0x260) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r6, f32 *, 4) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r6, f32 *, 8) = (f32) lbl_80388E44;
    M2C_FIELD(temp_r6, f32 *, 0x10) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r6, f32 *, 0x14) = (f32) lbl_80388E20;
    M2C_FIELD(temp_r6, f32 *, 0x18) = (f32) lbl_80388E48;
    M2C_FIELD(temp_r6, f32 *, 0x1C) = (f32) lbl_80388E48;
    M2C_FIELD(temp_r6, s32 *, 0x40) = 0x01000004;
    M2C_FIELD(temp_r6, f32 *, 0x20) = (f32) lbl_80388E3C;
    M2C_FIELD(temp_r6, f32 *, 0x24) = (f32) lbl_80388E3C;
    M2C_FIELD(temp_r6, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r6, f32 *, 0x30) = (f32) lbl_80388E3C;
    M2C_FIELD(temp_r6, f32 *, 0x34) = (f32) lbl_80388E3C;
    M2C_FIELD(temp_r6, f32 *, 0x38) = (f32) lbl_80388E3C;
    M2C_FIELD(temp_r6, f32 *, 0x3C) = (f32) lbl_80388E3C;
    M2C_FIELD(temp_r6, s32 *, 0x44) = 0x7FFFFFF0;
    M2C_FIELD(temp_r6, s32 *, 0x28) = 0;
    return 0;
}