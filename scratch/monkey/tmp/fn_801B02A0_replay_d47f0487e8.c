#include "types.h"

__declspec(section ".data") extern f32 lbl_8021A020;
__declspec(section ".data") extern f64 lbl_8021A028;

u32 fn_801B02A0(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 *var_r6;
    f32 temp_f7;
    s16 var_r0;
    s32 temp_r0;
    s32 temp_r8;
    s32 var_ctr;
    s32 var_r0_2;
    s32 var_r0_3;
    u32 var_r3;
    u32 var_r4;
    void **var_r7;
    void *temp_r9;

    var_r3 = arg0;
    var_r4 = arg1;
    temp_r8 = M2C_FIELD(var_r3, s32 *, 0x48);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    var_r6 = M2C_FIELD(var_r3, f32 **, 0x2C);
    var_r7 = M2C_FIELD(var_r3, void ***, 0x30);
    var_ctr = 6;
loop_1:
    if ((s32) var_r4 >= 0) {
        goto block_12;
    }
    if ((s8) M2C_FIELD(var_r3, M2C_UNK *, 0) != 0) {
        goto block_7;
    }
    temp_f7 = *var_r6;
    temp_r9 = *var_r7;
    if (!(temp_f7 < (f32) lbl_8021A028)) {
        goto block_5;
    }
    var_r0 = (s16) (temp_f7 - lbl_8021A020);
    goto block_6;
block_5:
    var_r0 = (s16) (lbl_8021A020 + temp_f7);
block_6:
    temp_r0 = (var_r0 & ~0xFFFF0000) | (var_r0 << 0x10);
    M2C_FIELD(temp_r9, s32 *, 0x7C) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x78) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x74) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x70) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x6C) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x68) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x64) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x60) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x5C) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x58) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x54) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x50) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x4C) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x48) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x44) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x40) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x3C) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x38) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x34) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x30) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x2C) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x28) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x24) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x20) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x1C) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x18) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x14) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0x10) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0xC) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 8) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 4) = temp_r0;
    M2C_FIELD(temp_r9, s32 *, 0) = temp_r0;
    goto block_12;
block_7:
    var_r0_2 = 4;
loop_8:
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    var_r0_2 -= 1;
    ((s32)0);
    if (var_r0_2 > 0) {
        goto loop_8;
    }
    var_r0_3 = 4;
loop_10:
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    var_r0_3 -= 1;
    ((s32)0);
    if (var_r0_3 <= 0) {
        goto block_12;
    }
    goto loop_10;
block_12:
    var_r4 *= 2;
    var_r6 += 0x100;
    var_r7 += 4;
    var_r3 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
    return ((s32)0);
}
