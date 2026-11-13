#include "types.h"

extern M2C_UNK fn_80197CE8();                              /* extern */
extern M2C_UNK fn_801A894C();                              /* extern */
extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021B678;
__declspec(section ".data") extern M2C_UNK lbl_8037F0B0;
__declspec(section ".data") extern s32 lbl_8038083C;

    extern M2C_UNK fn_801E5720;
    extern M2C_UNK fn_801E5780;
    extern M2C_UNK fn_801E585C;
    extern M2C_UNK fn_801E41E4;
    extern M2C_UNK fn_801E3C5C;
void fn_801E3EF8(u32 arg0) {
    u16 s0;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    f32 sp10;
    s32 spC;
    s32 sp8;
    f32 *temp_r28;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_ret;
    s32 var_r0;
    u32 temp_ret_2;

    if (arg0 != 0) {
        goto block_2;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B678 + 0x2A8), (s32) &lbl_8021B678);
    return;
block_2:
    memset(&sp10, 0, 0x20);
    sp10 = M2C_FIELD(arg0, f32 *, 0);
    sp14 = M2C_FIELD(arg0, s32 *, 4);
    temp_r3 = M2C_FIELD(arg0, s32 *, 8);
    *((s32 *) &sp18) = temp_r3;
    sp1C = M2C_FIELD(arg0, s32 *, 0xC);
    sp20 = M2C_FIELD(arg0, s32 *, 0x10);
    sp24 = M2C_FIELD(arg0, s32 *, 0x14);
    sp28 = M2C_FIELD(arg0, s32 *, 0x18);
    sp2C = M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(&lbl_8037F0B0, M2C_UNK **, 0x1780) = &lbl_8021B678;
    fn_801E0774();
    temp_r0 = temp_r3 - 2;
    *((s32 *) &sp18) = temp_r0;
    if ((temp_r0 >= 0) != 0) {
        goto block_4;
    }
    sp18 = 0;
block_4:
    if ((s32) M2C_FIELD(&lbl_8037F0B0, s32 *, 0) != 0) {
        goto block_20;
    }
    fn_80197CE8();
    fn_801AA4F8();
    fn_801A96C0();
    fn_801AA5CC();
    temp_ret = fn_801E092C();
    if (temp_ret == 0) {
        goto block_7;
    }
    M2C_FIELD(((u8 *)&lbl_8037F0B0 + 0x154), s32 *, 0x68) = -0x65;
    fn_801E0538((s32) ((u8 *)&lbl_8021B678 + 0x2D0), (s32) (u32) (u64) temp_ret);
block_7:
    temp_r28 = (float *) ((u8 *)&lbl_8037F0B0 + 0x154);
    memset(temp_r28, 0, 0x162C);
    fn_801E53EC(0);
    M2C_FIELD(temp_r28, s32 *, 0x5C) = 0;
    if (&sp10 == NULL) {
        goto block_9;
    }
    M2C_FIELD(temp_r28, f32 *, 4) = sp10;
    M2C_FIELD(temp_r28, s32 *, 8) = sp14;
    M2C_FIELD(temp_r28, s32 *, 0xC) = sp18;
    M2C_FIELD(temp_r28, s32 *, 0x10) = sp1C;
    goto block_10;
block_9:
    M2C_FIELD(temp_r28, s32 *, 8) = 1;
    M2C_FIELD(temp_r28, f32 *, 4) = (f32) M2C_FIELD(&lbl_8021B678, f32 *, 0x2A4);
    M2C_FIELD(temp_r28, s32 *, 0xC) = 1;
    M2C_FIELD(temp_r28, s32 *, 0x10) = 0;
block_10:
    spC = M2C_FIELD(&lbl_8021B678, s32 *, 0x94);
    M2C_FIELD(temp_r28, s32 *, 0x38) = 1;
    M2C_FIELD(temp_r28, s32 *, 0x3C) = 1;
    lbl_8038083C = 0;
    sp8 = M2C_FIELD(&lbl_8021B678, s32 *, 0x90);
    spC = (s32) ((M2C_FIELD(&lbl_8021B678, f32 *, 0x2FC) * sp10) + M2C_FIELD(&lbl_8021B678, f32 *, 0x2F8));
    /* add `extern f32 fn_801CEE1C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_801CEE1C((s32) ((u8 *)&lbl_8021B678 + 0x268), 0x3598);
    if (temp_ret_2 == 1) {
        goto block_12;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B678 + 0x270), (s32) (u32) (u64) temp_ret_2);
    var_r0 = -1;
    goto block_17;
block_12:
    if (fn_801CECFC((u32) &sp8) == 0) {
        goto block_14;
    }
    var_r0 = -0x12D;
    M2C_FIELD(((u8 *)&lbl_8037F0B0 + 0x154), s32 *, 0x68) = -0x12D;
    goto block_17;
block_14:
    if (fn_801CEA70(NULL, (s32) fn_801E3C5C, 0) == 0) {
        goto block_16;
    }
    var_r0 = -0x12F;
    M2C_FIELD(((u8 *)&lbl_8037F0B0 + 0x154), s32 *, 0x68) = -0x12F;
    goto block_17;
block_16:
    var_r0 = 0;
block_17:
    if (!var_r0) {
        goto block_19;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B678 + 0x300), ((s32)0));
block_19:
    M2C_FIELD(&lbl_8037F0B0, s32 *, 4) = 1;
    fn_801E52B0(0);
    fn_801E52B0(0);
    fn_801A894C();
    fn_801A8144((s32) fn_801E41E4, 0);
    fn_801E1208();
    fn_801E070C(2, (s32) fn_801E585C, 0);
    fn_801E0644((s32) fn_801E5780, 0);
    fn_801E06A8((s32) fn_801E5720, 0);
block_20:
    M2C_FIELD(&lbl_8037F0B0, s32 *, 0) = (s32) (M2C_FIELD(&lbl_8037F0B0, s32 *, 0) + 1);
    return;
}
