#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213D60;
extern f32 lbl_80385B08;
extern const f32 lbl_803895A8;
extern const f32 lbl_803895E8;
extern f32 lbl_803895EC;
extern f32 lbl_803895F0;
extern const f32 lbl_803895F4;

void fn_800E3DEC(u32 arg0) {
    s32 sp3C;
    s32 sp38;
    s32 sp30;
    s32 sp34;
    M2C_UNK sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f2;
    f32 temp_f2_2;

    sp8 = 0;
    spC = -1;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x3C);
    if (temp_f2 < lbl_803895A8) {
        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (temp_f2 + lbl_803895E8);
        fn_800D335C((u32) &sp10, (u32) &sp8, 0U, 0x177U, 0U, 0U, 0U, 1U, lbl_803895EC);
        *((s32 *) &sp18) = sp8;
        *((s32 *) &sp1C) = spC;
        fn_800D1780((u32) &sp18, 0xDCU, 0xEFU, 0xD4U, 0x55U, -1U);
        *((s32 *) &sp20) = sp8;
        sp24 = spC;
        fn_800D1B50(&sp20, 3, (s32) ((u8 *)&lbl_80213D60 + 0xFFC), (s32) ((u8 *)&lbl_80213D60 + 0x1020), 0);
    }
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) - lbl_80385B08);
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x40);
    if (temp_f2_2 < lbl_803895A8) {
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (temp_f2_2 + lbl_803895F0);
        fn_800D335C((u32) &sp28, (u32) &sp8, 0U, 0x177U, 0U, 0U, 0U, 1U, lbl_803895F4);
        sp30 = sp8;
        *((s32 *) &sp34) = spC;
        fn_800D1780((u32) &sp30, 0xDCU, 0xEFU, 0xD4U, 0x55U, -1U);
        *((s32 *) &sp38) = sp8;
        sp3C = spC;
        fn_800D1B50(&sp38, 4, (s32) ((u8 *)&lbl_80213D60 + 0x1034), (s32) ((u8 *)&lbl_80213D60 + 0x1064), 0);
    }
}
