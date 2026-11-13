#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_1570;
__declspec(section ".data") extern f32 lbl_11_rodata_1590;

void fn_11_3A398(void *arg0, void *arg1, f32 farg0, f32 farg1) {
    M2C_UNK sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    s32 temp_r0;
    s32 temp_ret;
    s32 temp_r3;

    u8 *sp18;
    u8 *sp14;
    sp24 = farg0 * ((f32) ((fn_80015AB8(0) % 100) + 1) / lbl_11_rodata_1590);
    temp_ret = fn_80015AB8(0);
    *((s32 *) &temp_r3) = temp_ret;
    temp_r0 = (temp_ret / 100) * 0x64;
    *((s32 *) &sp1C) = lbl_11_rodata_1570;
    sp20 = farg1 * ((f32) ((temp_r3 - temp_r0) + 1) / lbl_11_rodata_1590);
    spA = fn_80015AB8(0);
    sp8 = 0;
    spC = 0;
    fn_8001295C((s32) &sp28, (s32) &sp8, 4);
    fn_800131C4(&sp10, &sp1C, &sp28);
    M2C_FIELD(arg1, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + sp10);
    M2C_FIELD((u32) arg1, f32 *, 4) = (f32) (M2C_FIELD((u32) arg0, f32 *, 4) + (u32) sp14);
    M2C_FIELD((u32) arg1, f32 *, 8) = (f32) (M2C_FIELD((u32) arg0, f32 *, 8) + (u32) sp18);
    return;
}
