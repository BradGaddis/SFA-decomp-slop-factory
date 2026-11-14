#include "types.h"

typedef struct S_auto_fn_800E3DEC_text_0 {
    u8 pad_000[0x3C];
    f32 f_03C;
    f32 f_040;
} S_auto_fn_800E3DEC_text_0;
extern void fn_800D1780();
extern void fn_800D1B50();
extern void fn_800D335C();
extern const f32 lbl_803895A8;
extern const f32 lbl_803895E8;
extern const f32 lbl_803895EC;
extern const f32 lbl_803895F0;
extern const f32 lbl_803895F4;
extern f32 lbl_80385B08;
extern u8 lbl_80213D60[];

void fn_800E3DEC(S_auto_fn_800E3DEC_text_0 *arg0, f32 farg0, f32 farg1) {
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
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
    arg0->f_03C -= lbl_80385B08;
    temp_f2 = arg0->f_03C;
    if (temp_f2 < lbl_803895A8) {
        arg0->f_03C = temp_f2 + lbl_803895E8;
        fn_800D335C((s32) &sp10, (s32) &sp8, 0, 0x177, 0, 0, 0, 1, lbl_803895EC);
        sp18 = sp8;
        sp1C = spC;
        fn_800D1780(&sp18, 0xDCU, 0xEFU, 0xD4U, 0x55U, -1U);
        sp20 = sp8;
        sp24 = spC;
        fn_800D1B50(&sp20, 3U, (u32) (lbl_80213D60 + 0xFFC), (u32) (lbl_80213D60 + 0x1020), 0U);
    }
    arg0->f_040 -= lbl_80385B08;
    temp_f2_2 = arg0->f_040;
    if (temp_f2_2 < lbl_803895A8) {
        arg0->f_040 = temp_f2_2 + lbl_803895F0;
        fn_800D335C((s32) &sp28, (s32) &sp8, 0, 0x177, 0, 0, 0, 1, lbl_803895F4);
        sp30 = sp8;
        sp34 = spC;
        fn_800D1780(&sp30, 0xDCU, 0xEFU, 0xD4U, 0x55U, -1U);
        sp38 = sp8;
        sp3C = spC;
        fn_800D1B50(&sp38, 4U, (u32) (lbl_80213D60 + 0x1034), (u32) (lbl_80213D60 + 0x1064), 0U);
    }
}