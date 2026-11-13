#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_11_rodata_15B0;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_15BC;
__declspec(section ".data") extern s32 lbl_11_rodata_15C4;
__declspec(section ".data") extern f32 lbl_11_rodata_15C8;
__declspec(section ".data") extern f32 lbl_11_rodata_15CC;
__declspec(section ".data") extern f32 lbl_11_rodata_15D0;
__declspec(section ".data") extern f32 lbl_11_rodata_15D4;
__declspec(section ".data") extern f32 lbl_11_rodata_15D8;
__declspec(section ".data") extern f32 lbl_11_rodata_15DC;
__declspec(section ".data") extern f32 lbl_11_rodata_15E0;
__declspec(section ".data") extern f32 lbl_11_rodata_15E4;
__declspec(section ".data") extern f32 lbl_11_rodata_15E8;

void fn_11_3A658(u8 *arg0) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    u16 sp10;
    s32 spC;
    s32 sp8;
    f32 var_f1;
    s16 temp_r0;
    u32 var_r4;

    u8 *unkspE;
    sp14 = M2C_FIELD(&lbl_11_rodata_15B0, f32 *, 0);
    var_f1 = lbl_11_rodata_15C8;
    sp18 = M2C_FIELD(&lbl_11_rodata_15B0, f32 *, 4);
    sp1C = M2C_FIELD(&lbl_11_rodata_15B0, f32 *, 8);
    spC = M2C_FIELD(&lbl_11_rodata_15BC, s32 *, 0);
    sp10 = M2C_FIELD(&lbl_11_rodata_15BC, u16 *, 4);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0xF4);
    if (temp_r0 == 0x1D) {
        goto block_29;
    }
    if (0x1D <= temp_r0) {
        goto block_15;
    }
    if (temp_r0 >= 0xD) {
        goto block_9;
    }
    if (temp_r0 == 3) {
        goto block_29;
    }
    if (temp_r0 >= 3) {
        goto block_7;
    }
    if (temp_r0 >= 2) {
        goto block_28;
    }
    goto block_31;
block_7:
    if (temp_r0 >= 5) {
        goto block_31;
    }
    goto block_30;
block_9:
    if (temp_r0 == 0x16) {
        goto block_28;
    }
    if (temp_r0 >= 0x16) {
        goto block_13;
    }
    if (temp_r0 >= 0x10) {
        goto block_31;
    }
    goto block_27;
block_13:
    if (temp_r0 >= 0x1C) {
        goto block_28;
    }
    goto block_31;
block_15:
    if (temp_r0 == 0x5C) {
        goto block_26;
    }
    if (temp_r0 >= 0x5C) {
        goto block_23;
    }
    if (temp_r0 >= 0x49) {
        goto block_21;
    }
    if (temp_r0 >= 0x47) {
        goto block_26;
    }
    if (temp_r0 >= 0x1F) {
        goto block_31;
    }
    goto block_30;
block_21:
    if (temp_r0 >= 0x59) {
        goto block_27;
    }
    goto block_31;
block_23:
    if (temp_r0 == 0xE1) {
        goto block_25;
    }
    goto block_31;
block_25:
    var_r4 = 0x27;
    unkspE = 0;
    *((s32 *) &sp1C) = lbl_11_rodata_15CC;
    goto block_32;
block_26:
    var_f1 = lbl_11_rodata_15D4;
    var_r4 = 0x10C;
    sp1C = lbl_11_rodata_15D0;
    goto block_32;
block_27:
    var_r4 = 0;
    goto block_32;
block_28:
    var_r4 = 0xA4;
    sp14 = lbl_11_rodata_15D8;
    sp18 = lbl_11_rodata_15CC;
    sp1C = lbl_11_rodata_15DC;
    goto block_32;
block_29:
    var_r4 = 0xA4;
    sp18 = lbl_11_rodata_15E0;
    sp14 = lbl_11_rodata_15D8;
    sp1C = lbl_11_rodata_15D8;
    goto block_32;
block_30:
    var_r4 = 0xA4;
    sp14 = lbl_11_rodata_15D8;
    sp18 = lbl_11_rodata_15E4;
    sp1C = lbl_11_rodata_15E8;
    goto block_32;
block_31:
    var_r4 = 0xA4;
    sp1C = lbl_11_rodata_15D0;
    sp14 = lbl_11_rodata_15D8;
    sp18 = lbl_11_rodata_15D8;
block_32:
    sp8 = lbl_11_rodata_15C4;
    fn_800C9BF0((u32) arg0, var_r4, (u32) &sp14, (u32) &spC, (u32) (arg0 + 0x40), (u32) &sp8, var_f1);
    return;
}
