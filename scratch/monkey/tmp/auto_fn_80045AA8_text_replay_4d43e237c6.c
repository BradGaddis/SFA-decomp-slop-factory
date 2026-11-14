#include "types.h"

typedef struct S_auto_fn_80045AA8_text_0 {
    u8 pad_000[0xAC];
    u8 f_0AC;
    u8 pad_0AD[0x39];
    u8 f_0E6;
    u8 pad_0E7[0x26];
    u8 f_10D;
    u8 pad_10E[0x47];
    u8 f_155;
    u8 pad_156[0xA1];
    u8 f_1F7;
    u16 f_1F8;
} S_auto_fn_80045AA8_text_0;
extern void fn_80020DB4();
extern void fn_80091A44();
extern void fn_800D245C();
extern void fn_800D2EF8();
extern void fn_800D32DC();
extern void fn_800D335C();
extern const f32 lbl_803876A8;
extern const f32 lbl_803876AC;
extern const f32 lbl_803876D0;
extern const f32 lbl_803876DC;
extern const f32 lbl_803876E0;
extern f64 lbl_803851E8;
extern u8 lbl_8020A500[];

void fn_80045AA8(S_auto_fn_80045AA8_text_0 *arg0, s32 arg1, f32 farg0, f32 farg1) {
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    M2C_UNK sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    M2C_UNK sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    s32 var_r26;
    s32 var_r30;
    u8 temp_r29;
    u8 temp_r3;
    u8 temp_r5;

    if ((u8) arg0->f_1F7 == 0) {
        sp8 = 0;
        spC = -1;
        sp68 = M2C_FIELD(lbl_8020A500, s32 *, 0);
        sp6C = M2C_FIELD(lbl_8020A500, s32 *, 4);
        sp70 = M2C_FIELD(lbl_8020A500, s32 *, 8);
        sp74 = M2C_FIELD(lbl_8020A500, s32 *, 0xC);
        sp78 = M2C_FIELD(lbl_8020A500, s32 *, 0x10);
        sp7C = M2C_FIELD(lbl_8020A500, s32 *, 0x14);
        temp_r5 = arg0->f_10D;
        if (temp_r5 & 1) {
            arg0->f_10D = temp_r5 | 8;
            temp_r29 = *((u8 *)&lbl_803851E8 + arg0->f_0AC);
            if ((u8) arg0->f_155 == 0) {
                var_r26 = 0x2E;
                var_r30 = 0x2F;
            } else {
                var_r26 = 0x5F;
                var_r30 = 0x60;
            }
            fn_800D335C((s32) &sp10, (s32) &sp8, (s32) arg0, var_r26, (s32) &sp68, 0, (s32) temp_r29, 1, lbl_803876AC);
            sp18 = sp8;
            sp1C = spC;
            fn_800D2EF8((s32) &sp18, (s32) &arg0->pad_000[0x40], sp8);
            sp20 = sp8;
            sp24 = spC;
            fn_800D32DC(&sp20, 0U, lbl_803876DC, lbl_803876E0);
            sp28 = sp8;
            sp2C = spC;
            fn_800D245C((s32) &sp28, sp8);
            fn_800D335C((s32) &sp30, (s32) &sp8, (s32) arg0, var_r26, (s32) &sp74, 0, (s32) temp_r29, 1, lbl_803876AC);
            sp38 = sp8;
            sp3C = spC;
            fn_800D2EF8((s32) &sp38, (s32) &arg0->pad_000[0x40], sp8);
            sp40 = sp8;
            sp44 = spC;
            fn_800D32DC(&sp40, 0U, lbl_803876DC, lbl_803876E0);
            sp48 = sp8;
            sp4C = spC;
            fn_800D245C((s32) &sp48, sp8);
            fn_800D335C((s32) &sp50, (s32) &sp8, (s32) arg0, var_r30, 0, 0, (s32) temp_r29, 1, lbl_803876AC);
            sp58 = sp8;
            sp5C = spC;
            fn_800D2EF8((s32) &sp58, (s32) &arg0->pad_000[0x40], sp8);
            sp60 = sp8;
            sp64 = spC;
            fn_800D32DC(&sp60, 0U, lbl_803876DC, lbl_803876E0);
            temp_r3 = arg0->f_0E6;
            if (temp_r3 < 4U) {
                fn_80091A44((s32) temp_r3, 0x10D, 0, 0, 0, lbl_803876AC, lbl_803876A8);
            }
            fn_80020DB4((s32) &arg0->pad_0E7[0x1D], (s32) arg0, lbl_803876D0);
        }
        if (arg1 > 0) {
            arg0->f_1F8 = 0x7AE;
        } else {
            arg0->f_1F8 = -0x7AEU;
        }
        arg0->f_1F7 = 1;
        fn_80020DB4((s32) &arg0->pad_0E7[0x1D], (s32) arg0, lbl_803876D0);
    }
}