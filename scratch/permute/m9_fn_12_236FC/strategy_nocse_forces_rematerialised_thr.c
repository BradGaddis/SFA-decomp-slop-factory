#include "types.h"

extern M2C_UNK fn_80011CCC();                /* extern */
extern void *lbl_12_bss_2D0;
__declspec(section ".data") extern M2C_UNK lbl_12_bss_2D4;
__declspec(section ".data") extern const f32 lbl_12_rodata_D58;
__declspec(section ".data") extern f32 lbl_12_rodata_D7C;
__declspec(section ".data") extern const f32 lbl_12_rodata_D80;
__declspec(section ".data") extern const f32 lbl_12_rodata_DAC;
__declspec(section ".data") extern const f32 lbl_12_rodata_DB4;
__declspec(section ".data") extern f32 lbl_12_rodata_E4C;
__declspec(section ".data") extern f32 lbl_12_rodata_E8C;
__declspec(section ".data") extern f32 lbl_12_rodata_E98;
__declspec(section ".data") extern f32 lbl_12_rodata_E9C;
__declspec(section ".data") extern f32 lbl_12_rodata_EA0;
__declspec(section ".data") extern f32 lbl_12_rodata_EA4;
__declspec(section ".data") extern f32 lbl_12_rodata_EA8;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern M2C_UNK lbl_80386170;

void fn_12_236FC(u8 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp20;
    f32 temp_f1;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    M2C_UNK sp18;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    s32 temp_r4;
    f32 phi_f3;
    f32 phi_f5;
    f32 phi_f2;

    u8 *sp28;
    u8 *sp24;
    fn_80089D18((u32) &sp20, arg0 + 0x100, farg0, farg1, farg2, farg3);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x100);
    temp_f31 = lbl_80385B00 * lbl_80385B00;
    phi_f3 = lbl_12_rodata_D58;
    if (temp_f1 > lbl_12_rodata_E98) {
        phi_f3 = lbl_12_rodata_E9C * (lbl_12_rodata_E98 - temp_f1) * lbl_80385B00;
    } else if (temp_f1 < lbl_12_rodata_EA0) {
        phi_f3 = lbl_12_rodata_E9C * (lbl_12_rodata_EA0 - temp_f1) * lbl_80385B00;
    }
    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) (M2C_FIELD(arg0, f32 *, 0x10C) + phi_f3);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x104);
    phi_f2 = lbl_12_rodata_D58;
    if (temp_f1_2 > lbl_12_rodata_E98) {
        phi_f2 = lbl_12_rodata_E9C * (lbl_12_rodata_E98 - temp_f1_2) * lbl_80385B00;
    } else if (temp_f1_2 < lbl_12_rodata_EA0) {
        phi_f2 = lbl_12_rodata_E9C * (lbl_12_rodata_EA0 - temp_f1_2) * lbl_80385B00;
    }
    temp_f7 = lbl_12_rodata_DB4 * temp_f31;
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) + phi_f2);
    temp_f6 = M2C_FIELD(arg0, f32 *, 0x10C);
    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((-((sp20 * lbl_12_rodata_EA4) - temp_f6) * temp_f7) + temp_f6);
    M2C_FIELD((u32) arg0, f32 *, 0x110) = (f32) ((-(((u32) sp24 * lbl_12_rodata_EA4) - M2C_FIELD(arg0, f32 *, 0x110)) * temp_f7) + M2C_FIELD(arg0, f32 *, 0x110));
    M2C_FIELD((u32) arg0, f32 *, 0x114) = (f32) ((-(((u32) sp28 * lbl_12_rodata_EA4) - M2C_FIELD(arg0, f32 *, 0x114)) * temp_f7) + M2C_FIELD(arg0, f32 *, 0x114));
    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f31 * (lbl_12_rodata_D7C * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x158) >> 1))) + M2C_FIELD(arg0, f32 *, 0x10C));
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f31 * (lbl_12_rodata_DAC * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x158) >> 2))) + M2C_FIELD(arg0, f32 *, 0x110));
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) + M2C_FIELD(arg0, f32 *, 0x10C));
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) + M2C_FIELD(arg0, f32 *, 0x110));
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) (M2C_FIELD(arg0, f32 *, 0x108) + M2C_FIELD(arg0, f32 *, 0x114));
    M2C_FIELD(arg0, s16 *, 0x118) = (s16) (M2C_FIELD(arg0, s16 *, 0x118) + M2C_FIELD(arg0, s16 *, 0x11E));
    M2C_FIELD(arg0, s16 *, 0x11A) = (s16) (M2C_FIELD(arg0, s16 *, 0x11A) + M2C_FIELD(arg0, s16 *, 0x120));
    M2C_FIELD(arg0, s16 *, 0x11C) = (s16) (M2C_FIELD(arg0, s16 *, 0x11C) + M2C_FIELD(arg0, s16 *, 0x122));
    fn_800139B8((s32) (arg0 + 0x124), (s32) (arg0 + 0x118), 0, (s32) (arg0 + 0x100));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x100);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x108);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s16 *, 0x118);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s16 *, 0x11A);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s16 *, 0x11C);
    fn_80011CCC(arg0 + 0x40, arg0 + 0x124);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x104);
    temp_f4 = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 4) - temp_f3;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x100);
    temp_f5 = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 0) - temp_f2;
    temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x108);
    temp_f1_3 = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 8) - temp_f4_2;
    temp_f5_2 = (temp_f1_3 * temp_f1_3) + ((temp_f5 * temp_f5) + (temp_f4 * temp_f4));
    phi_f5 = temp_f5_2;
    if ((void *) lbl_12_bss_2D0 != NULL) {
        temp_f3_2 = M2C_FIELD(lbl_12_bss_2D0, f32 *, 0x54) - temp_f3;
        temp_f1_4 = M2C_FIELD(lbl_12_bss_2D0, f32 *, 0x50) - temp_f2;
        temp_f2_2 = M2C_FIELD(lbl_12_bss_2D0, f32 *, 0x58) - temp_f4_2;
        temp_f0 = (temp_f2_2 * temp_f2_2) + ((temp_f1_4 * temp_f1_4) + (temp_f3_2 * temp_f3_2));
        if (temp_f5_2 > temp_f0) {
            phi_f5 = temp_f0;
        }
    }
    if (phi_f5 < lbl_12_rodata_E8C) {
        M2C_FIELD(arg0, s32 *, 0x154) = 1;
    } else if ((phi_f5 < lbl_12_rodata_EA8) && (M2C_FIELD(arg0, s16 *, 0x15E) == 0)) {
        M2C_FIELD(arg0, s32 *, 0x154) = 0xB400;
    }
    fn_8001FDE0(arg0);
    if (M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        fn_800D335C((u32) &sp18, 0U, 0U, 0x22FU, (u32) (arg0 + 0x100), 0U, 0U, 1U, lbl_12_rodata_E4C);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x158) = (s32) (M2C_FIELD(arg0, s32 *, 0x158) + lbl_80385AFC);
    M2C_FIELD(arg0, s32 *, 0x154) = (s32) (M2C_FIELD(arg0, s32 *, 0x154) - lbl_80385AFC);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x154);
    keep the source, add -opt nocse so temp_r4 is reloaded per chain {
        M2C_FIELD(arg0, s32 *, 0x154) = 0;
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x108) == M2C_FIELD(&lbl_12_bss_2D4, f32 *, 8)) {
            fn_80027C58(0U, (u32) (arg0 + 0x80), 0x93U, 0U, 5U);
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    if ((M2C_FIELD(arg0, s16 *, 0x15E) == 0) && (temp_r4 <= 0xB400)) {
        M2C_FIELD(arg0, s16 *, 0x15E) = 1;
        fn_800D335C((u32) &sp10, (u32) &lbl_80386170, (u32) arg0, 0x273U, 0U, 0U, 0U, 1U, lbl_12_rodata_D80);
        sp8 = M2C_FIELD(&lbl_80386170, s32 *, 0);
        spC = M2C_FIELD(&lbl_80386170, s32 *, 4);
        fn_800D2EF8(&sp8, (s32) (arg0 + 0x40));
    }
}
