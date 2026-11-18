#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern s32 lbl_80386378;
extern const f32 lbl_8038A418;
extern const f32 lbl_8038A41C;
extern const f32 lbl_8038A434;
extern const f32 lbl_8038A438;
extern const f32 lbl_8038A43C;
extern const f32 lbl_8038A440;
extern const f32 lbl_8038A444;
extern f32 lbl_8038A448;
extern const f32 lbl_8038A44C;
extern const f32 lbl_8038A450;
extern f32 lbl_8038A454;
extern const f32 lbl_8038A45C;

extern f32 fn_8015F068();
void fn_80112690(u32 arg0) {
    M2C_UNK sp20;
    s32 sp10;
    s32 sp18;
    s32 __attribute__((aligned(16))) sp14;
    s32 sp1C;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f4;
    s32 temp_r0;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r5;
    s32 var_r0;

    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_41;
    }
    if ((M2C_FIELD & 0xFF)(&lbl_802A2B60, u8 *, 0x168) == 0) {
        goto block_6;
    }
    if ((u8) M2C_FIELD(((u8 *)&lbl_802A2E54 + M2C_FIELD(arg0, u32 *, 0x19C)), u8 *, 0x10) != 0) {
        goto block_5;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 0) {
        goto block_6;
    }
    M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) lbl_8038A434;
    M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) lbl_8038A438;
    goto block_6;
block_5:
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
    return;
block_6:
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) M2C_FIELD(arg0, f32 *, 0xE0);
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(arg0, f32 *, 0xE4);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(arg0, f32 *, 0xE8);
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(arg0, f32 *, 0xEC);
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0xF0);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0xF4);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0xF8);
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) M2C_FIELD(arg0, f32 *, 0xFC);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(arg0, f32 *, 0x100);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
    M2C_FIELD(arg0, s32 *, 0x158) = (s32) M2C_FIELD(arg0, s32 *, 0x108);
    M2C_FIELD(arg0, s32 *, 0x15C) = (s32) M2C_FIELD(arg0, s32 *, 0x10C);
    M2C_FIELD(arg0, s32 *, 0x160) = (s32) M2C_FIELD(arg0, s32 *, 0x110);
    M2C_FIELD(arg0, s32 *, 0x164) = (s32) M2C_FIELD(arg0, s32 *, 0x114);
    M2C_FIELD(arg0, s32 *, 0x168) = (s32) M2C_FIELD(arg0, s32 *, 0x118);
    M2C_FIELD(arg0, f32 *, 0x16C) = (f32) M2C_FIELD(arg0, f32 *, 0x11C);
    M2C_FIELD(arg0, s32 *, 0x170) = (s32) M2C_FIELD(arg0, s32 *, 0x120);
    M2C_FIELD(arg0, s32 *, 0x174) = (s32) M2C_FIELD(arg0, s32 *, 0x124);
    M2C_FIELD(arg0, s32 *, 0x178) = (s32) M2C_FIELD(arg0, s32 *, 0x128);
    M2C_FIELD(arg0, s32 *, 0x17C) = (s32) M2C_FIELD(arg0, s32 *, 0x12C);
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) M2C_FIELD(arg0, f32 *, 0x190);
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(arg0, f32 *, 0x194);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(arg0, f32 *, 0x198);
    M2C_FIELD(arg0, f32 *, 0x190) = (f32) M2C_FIELD(arg0, f32 *, 0xE0);
    M2C_FIELD(arg0, f32 *, 0x194) = (f32) M2C_FIELD(arg0, f32 *, 0xE4);
    M2C_FIELD(arg0, f32 *, 0x198) = (f32) M2C_FIELD(arg0, f32 *, 0xE8);
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(arg0, f32 *, 0x90);
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(arg0, f32 *, 0x94);
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0x98);
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(arg0, f32 *, 0x9C);
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) M2C_FIELD(arg0, f32 *, 0xA0);
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) M2C_FIELD(arg0, f32 *, 0xA4);
    M2C_FIELD(arg0, f32 *, 0xF8) = (f32) M2C_FIELD(arg0, f32 *, 0xA8);
    M2C_FIELD(arg0, f32 *, 0xFC) = (f32) M2C_FIELD(arg0, f32 *, 0xAC);
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(arg0, f32 *, 0xB0);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(arg0, f32 *, 0xB4);
    M2C_FIELD(arg0, s32 *, 0x108) = (s32) M2C_FIELD(arg0, s32 *, 0xB8);
    M2C_FIELD(arg0, s32 *, 0x10C) = (s32) M2C_FIELD(arg0, s32 *, 0xBC);
    M2C_FIELD(arg0, s32 *, 0x110) = (s32) M2C_FIELD(arg0, s32 *, 0xC0);
    M2C_FIELD(arg0, s32 *, 0x114) = (s32) M2C_FIELD(arg0, s32 *, 0xC4);
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) M2C_FIELD(arg0, s32 *, 0xC8);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) M2C_FIELD(arg0, f32 *, 0xCC);
    M2C_FIELD(arg0, s32 *, 0x120) = (s32) M2C_FIELD(arg0, s32 *, 0xD0);
    M2C_FIELD(arg0, s32 *, 0x124) = (s32) M2C_FIELD(arg0, s32 *, 0xD4);
    M2C_FIELD(arg0, s32 *, 0x128) = (s32) M2C_FIELD(arg0, s32 *, 0xD8);
    M2C_FIELD(arg0, s32 *, 0x12C) = (s32) M2C_FIELD(arg0, s32 *, 0xDC);
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(arg0, f32 *, 0x180);
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(arg0, f32 *, 0x184);
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0x188);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(arg0, f32 *, 0x90);
    M2C_FIELD(arg0, f32 *, 0x184) = (f32) M2C_FIELD(arg0, f32 *, 0x94);
    M2C_FIELD(arg0, f32 *, 0x188) = (f32) M2C_FIELD(arg0, f32 *, 0x98);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) (M2C_FIELD(arg0, f32 *, 0x150) * lbl_8038A43C);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) (M2C_FIELD(arg0, f32 *, 0x154) * lbl_8038A43C);
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) * lbl_8038A43C);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) * lbl_8038A43C);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_8038A440;
    M2C_FIELD(arg0, f32 *, 0x16C) = (f32) lbl_8038A444;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 2) {
        goto block_19;
    }
    if (2 <= temp_r0) {
        goto block_11;
    }
    if (temp_r0 == NULL) {
        goto block_41;
    }
    if (temp_r0 >= 0) {
        goto block_14;
    }
    return;
block_11:
    if (temp_r0 == 4) {
        goto block_32;
    }
    if (temp_r0 >= 4) {
        goto block_41;
    }
    goto block_31;
block_14:
    fn_801048C0(0xFF);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x1E8);
    if (temp_r3 == -1) {
        goto block_16;
    }
    fn_80091020((u32) temp_r3, lbl_8038A418);
block_16:
    M2C_FIELD(arg0, s32 *, 0x1E8) = fn_80091A44(M2C_FIELD(arg0, u32 *, 0x19C), 0xA0U, 0U, 0U, 0U, lbl_8038A41C, lbl_8038A418, ((s32)0), ((s32)0));
    if ((u8) M2C_FIELD(arg0, u8 *, 0x80) != 0) {
        goto block_18;
    }
    temp_r30 = fn_800D35C0(lbl_80386378);
    fn_800D335C((u32) &sp20, arg0 + 0x78, arg0, 0x1C1U, 0U, 0U, 0U, 1U, lbl_8038A448);
    sp18 = M2C_FIELD(arg0, s32 *, 0x78);
    sp1C = M2C_FIELD(arg0, s32 *, 0x7C);
    fn_800D1DB8(&sp18, 1);
    sp10 = M2C_FIELD(arg0, s32 *, 0x78);
    sp14 = M2C_FIELD(arg0, s32 *, 0x7C);
    fn_800D2D78(&sp10, arg0 + 0x90);
    fn_800D35C0(temp_r30);
    M2C_FIELD(arg0, u8 *, 0x80) = 1U;
block_18:
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_19:
    M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1DC) + lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x1DC) != lbl_8038A44C) {
        goto block_21;
    }
    M2C_FIELD(arg0, s32 *, 0x1E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_21:
    var_f2 = lbl_8038A41C;
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) (M2C_FIELD(arg0, f32 *, 0x1DC) * lbl_8038A450);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x1A0);
    if (!(temp_f0 > var_f2)) {
        goto block_23;
    }
    goto block_24;
block_23:
    var_f2 = temp_f0;
block_24:
    M2C_FIELD(arg0, f32 *, 0x1A0) = var_f2;
    fn_800FAC34(arg0 + 0x90, arg0 + 0x1B0, arg0 + 0x1C0, arg0 + 0x1D0, ((s32)0));
    /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1 = fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x1E4));
    var_f4 = lbl_8038A454;
    M2C_FIELD(arg0, s32 *, 0x1E4) = (s32) (M2C_FIELD(arg0, s32 *, 0x1E4) + (lbl_80385AFC * 0xA));
    temp_f0_2 = (lbl_8038A41C / M2C_FIELD(arg0, f32 *, 0x1A0)) * lbl_8038A450;
    if (!(temp_f0_2 > var_f4)) {
        goto block_26;
    }
    goto block_27;
block_26:
    var_f4 = temp_f0_2;
block_27:
    var_f2_2 = lbl_8038A444;
    if (!(var_f4 < var_f2_2)) {
        goto block_29;
    }
    goto block_30;
block_29:
    var_f2_2 = var_f4;
block_30:
    M2C_FIELD(arg0, f32 *, 0xB0) = (f32) (var_f2_2 * temp_f1);
    M2C_FIELD(arg0, f32 *, 0xB4) = var_f2_2;
    return;
block_31:
    fn_801047D4((s32) M2C_FIELD(arg0, u32 *, 0x19C));
    fn_80091A44(M2C_FIELD(arg0, u32 *, 0x19C), 0x9CU, 0U, 0U, 0U, lbl_8038A41C, lbl_8038A418, ((s32)0), ((s32)0));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_32:
    M2C_FIELD(arg0, s32 *, 0x1E4) = (s32) (M2C_FIELD(arg0, s32 *, 0x1E4) + (lbl_80385AFC * 5));
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x1E4);
    if (temp_r3_2 <= 0x8000) {
        goto block_37;
    }
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x78);
    sp8 = temp_r5;
    spC = M2C_FIELD(arg0, s32 *, 0x7C);
    fn_800D32DC(&sp8, 0, temp_r5, ((s32)0));
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x78);
    if ((u32) temp_r3_3 == 0U) {
        goto block_35;
    }
    var_r0 = M2C_FIELD(temp_r3_3, M2C_UNK *, 0);
    goto block_36;
block_35:
    var_r0 = -1;
block_36:
    M2C_FIELD(arg0, s32 *, 0x7C) = var_r0;
    fn_801048C0((s32) (u8) M2C_FIELD(arg0, u32 *, 0x19C));
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, u8 *, 0x80) = 0U;
    return;
block_37:
  temp_f0_3 = lbl_8038A45C * fn_8015F068(temp_r3_2);
     var_f2_3 = lbl_8038A450;
    if (!(temp_f0_3 < var_f2_3)) {
        goto block_39;
    }
    goto block_40;
block_39:
    var_f2_3 = temp_f0_3;
block_40:
    M2C_FIELD(arg0, f32 *, 0xB0) = var_f2_3;
    M2C_FIELD(arg0, f32 *, 0xB4) = var_f2_3;
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) M2C_FIELD(arg0, f32 *, 0xE0);
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(arg0, f32 *, 0xE4);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(arg0, f32 *, 0xE8);
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(arg0, f32 *, 0xEC);
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0xF0);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0xF4);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0xF8);
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) M2C_FIELD(arg0, f32 *, 0xFC);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(arg0, f32 *, 0x100);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
    M2C_FIELD(arg0, s32 *, 0x158) = (s32) M2C_FIELD(arg0, s32 *, 0x108);
    M2C_FIELD(arg0, s32 *, 0x15C) = (s32) M2C_FIELD(arg0, s32 *, 0x10C);
    M2C_FIELD(arg0, s32 *, 0x160) = (s32) M2C_FIELD(arg0, s32 *, 0x110);
    M2C_FIELD(arg0, s32 *, 0x164) = (s32) M2C_FIELD(arg0, s32 *, 0x114);
    M2C_FIELD(arg0, s32 *, 0x168) = (s32) M2C_FIELD(arg0, s32 *, 0x118);
    M2C_FIELD(arg0, f32 *, 0x16C) = (f32) M2C_FIELD(arg0, f32 *, 0x11C);
    M2C_FIELD(arg0, s32 *, 0x170) = (s32) M2C_FIELD(arg0, s32 *, 0x120);
    M2C_FIELD(arg0, s32 *, 0x174) = (s32) M2C_FIELD(arg0, s32 *, 0x124);
    M2C_FIELD(arg0, s32 *, 0x178) = (s32) M2C_FIELD(arg0, s32 *, 0x128);
    M2C_FIELD(arg0, s32 *, 0x17C) = (s32) M2C_FIELD(arg0, s32 *, 0x12C);
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(arg0, f32 *, 0x90);
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(arg0, f32 *, 0x94);
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0x98);
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(arg0, f32 *, 0x9C);
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) M2C_FIELD(arg0, f32 *, 0xA0);
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) M2C_FIELD(arg0, f32 *, 0xA4);
    M2C_FIELD(arg0, f32 *, 0xF8) = (f32) M2C_FIELD(arg0, f32 *, 0xA8);
    M2C_FIELD(arg0, f32 *, 0xFC) = (f32) M2C_FIELD(arg0, f32 *, 0xAC);
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(arg0, f32 *, 0xB0);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(arg0, f32 *, 0xB4);
    M2C_FIELD(arg0, s32 *, 0x108) = (s32) M2C_FIELD(arg0, s32 *, 0xB8);
    M2C_FIELD(arg0, s32 *, 0x10C) = (s32) M2C_FIELD(arg0, s32 *, 0xBC);
    M2C_FIELD(arg0, s32 *, 0x110) = (s32) M2C_FIELD(arg0, s32 *, 0xC0);
    M2C_FIELD(arg0, s32 *, 0x114) = (s32) M2C_FIELD(arg0, s32 *, 0xC4);
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) M2C_FIELD(arg0, s32 *, 0xC8);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) M2C_FIELD(arg0, f32 *, 0xCC);
    M2C_FIELD(arg0, s32 *, 0x120) = (s32) M2C_FIELD(arg0, s32 *, 0xD0);
    M2C_FIELD(arg0, s32 *, 0x124) = (s32) M2C_FIELD(arg0, s32 *, 0xD4);
    M2C_FIELD(arg0, s32 *, 0x128) = (s32) M2C_FIELD(arg0, s32 *, 0xD8);
    M2C_FIELD(arg0, s32 *, 0x12C) = (s32) M2C_FIELD(arg0, s32 *, 0xDC);
block_41:
    return;
}
