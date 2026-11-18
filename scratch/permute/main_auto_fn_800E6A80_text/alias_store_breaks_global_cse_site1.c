#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213D60;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80385588;
extern s32 lbl_8038558C;
extern f32 lbl_80385B08;
extern const f32 lbl_803895A8;
extern f32 lbl_803895AC;
extern const f32 lbl_803895B4;
extern const f32 lbl_803895D4;
extern f32 lbl_80389600;
extern const f32 lbl_80389610;
extern const f32 lbl_8038962C;
extern const f32 lbl_80389650;
extern const f32 lbl_8038968C;
extern f32 lbl_80389690;
extern f32 lbl_80389694;
extern f32 lbl_803896D4;
extern const f32 lbl_803896D8;
extern const f32 lbl_803896DC;
extern const f32 lbl_803896E0;
extern const f32 lbl_803896E4;

extern void *memcpy(...);
void fn_800E6A80(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    M2C_UNK spF0;
    M2C_UNK spE4;
    s32 spE0;
    s32 __attribute__((aligned(16))) spDC;
    s32 __attribute__((aligned(16))) spD8;
    s32 spD4;
    s32 spD0;
    s32 spCC;
    f32 spC8;
    f32 spC4;
    f32 spC0;
    u32 spBC;
    u32 *spB8;
    M2C_UNK spB0;
    M2C_UNK spA8;
    u32 spA4;
    u32 *spA0;
    u32 sp9C;
    u32 *sp98;
    M2C_UNK sp90;
    u32 sp8C;
    u32 *sp88;
    u32 sp84;
    u32 *sp80;
    M2C_UNK sp78;
    u32 sp74;
    u32 *sp70;
    u32 sp6C;
    u32 *sp68;
    u32 sp64;
    u32 *sp60;
    u32 sp5C;
    u32 *sp58;
    M2C_UNK sp50;
    u32 sp4C;
    u32 *sp48;
    u32 sp44;
    u32 *sp40;
    u32 sp3C;
    u32 *sp38;
    u32 sp34;
    u32 *sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    s32 temp_r27_2;
    s32 temp_r27_3;
    s32 temp_r31;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    u32 temp_r3;
    u32 temp_r4;
    void **temp_r27;
    void *temp_r29;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_4;
    u8 phi_r4;
    u8 phi_r4_2;
    u32 *phi_r5;

    spB8 = NULL;
    spBC = -1U;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x2D) {
        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x3C) < lbl_803895A8) {
            M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) + (lbl_803896D4 + ((lbl_8038968C * (f32) fn_801F9500()) / lbl_803895B4)));
            *((s32 *) &spC0) = lbl_803895A8;
            spC4 = lbl_803896D8;
            spC8 = lbl_803895A8;
            fn_800D335C((u32) &spB0, (u32) &spB8, 0U, 0x2A0U, (u32) &spC0, 0U, 0U, 1U, lbl_80389650);
            phi_r4 = 0U;
            phi_r5 = spB8;
            if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                phi_r4 = 1U;
            }
            if (phi_r4 != 0) {
                phi_r4_2 = 0U;
                if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                    phi_r4_2 = 1U;
                }
                if (phi_r4_2 != 0) {

                } else {
                    phi_r5 = NULL;
                }
                temp_r27 = M2C_FIELD(phi_r5, void ***, 0x1D8);
                spCC = M2C_FIELD(&lbl_80213D60, s32 *, 0x1C4);
                spD0 = M2C_FIELD(&lbl_80213D60, s32 *, 0x1C8);
                spD4 = M2C_FIELD(&lbl_80213D60, s32 *, 0x1CC);
                spD8 = M2C_FIELD(&lbl_80213D60, s32 *, 0x1D0);
                spDC = M2C_FIELD(&lbl_80213D60, s32 *, 0x1D4);
                spE0 = M2C_FIELD(&lbl_80213D60, s32 *, 0x1D8);
                fn_800EFBD0(temp_r27, 3, M2C_FIELD(&lbl_80213D60, s32 *, 0x1D4), M2C_FIELD(&lbl_80213D60, s32 *, 0x1D0));
                fn_800EF1A0((u32) temp_r27, 2U, (u32) &spCC, 5U, 0U, lbl_80389694, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_800EF830((u32) temp_r27, lbl_803895AC, lbl_80389690);
                M2C_FIELD(*temp_r27, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x1C)(temp_r27, 0x80, 0xA0, 0xFF, 0xFF);
            }
        }
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x2D) {
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) - lbl_80385B08);
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x40);
        if ((temp_f2 < lbl_803895A8) != 0) {
            M2C_FIELD(arg0, f32 *, 0x40) = (f32) (temp_f2 + lbl_80389600);
            fn_800D335C((u32) &spA8, (u32) &spB8, 0U, 0x177U, 0U, 0U, 0U, 1U, lbl_803895D4);
            spA0 = spB8;
            spA4 = spBC;
            fn_800D1780((u32) &spA0, 0xFFU, 0xEFU, 0xD4U, 0x5AU, -1U);
            sp98 = spB8;
            sp9C = spBC;
            fn_800D1B50(&sp98, 4, (s32) ((u8 *)&lbl_80213D60 + 0x1DC), (s32) ((u8 *)&lbl_80213D60 + 0x20C), 0);
        }
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x2D) {
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) (M2C_FIELD(arg0, f32 *, 0x44) - lbl_80385B08);
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x44);
        if ((temp_f2_2 < lbl_803895A8) != 0) {
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) (temp_f2_2 + lbl_803896DC);
            fn_800D335C((u32) &sp90, (u32) &spB8, 0U, 0x177U, 0U, 0U, 0U, 1U, lbl_803896E0);
            sp88 = spB8;
            sp8C = spBC;
            fn_800D1780((u32) &sp88, 0xDCU, 0xEFU, 0xD4U, 0x55U, -1U);
            sp80 = spB8;
            sp84 = spBC;
            fn_800D1B50(&sp80, 8, (s32) ((u8 *)&lbl_80213D60 + 0x224), (s32) ((u8 *)&lbl_80213D60 + 0x284), 0);
        }
    }
    M2C_STRUCT_COPY((s32) &spE0 + 4, (s32) ((u8 *)&lbl_80213D60 + 0x2B0) + 4, 0x80);
    M2C_FIELD(arg0, f32 *, 0x50) = (f32) (M2C_FIELD(arg0, f32 *, 0x50) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x50) < lbl_803895A8) {
        M2C_FIELD(arg0, u32 *, 0x4C) = (u32) (M2C_FIELD(arg0, u32 *, 0x4C) + 1);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x4C) >= 8U) {
            temp_r3 = M2C_FIELD(arg0, s32 *, 0x48) + 1;
            temp_r4 = temp_r3 >> 0x1FU;
            M2C_FIELD(arg0, s32 *, 0x48) = (s32) (((temp_r3 & 1) ^ temp_r4) - temp_r4);
            M2C_FIELD(arg0, u32 *, 0x4C) = 0U;
        }
  temp_r27_2 = M2C_FIELD(arg0, s32 *, 0x48) * 2;
         temp_r29 = &spE4 + (M2C_FIELD(arg0, u32 *, 0x4C) * 0x10);
        M2C_FIELD(arg0, f32 *, 0x50) = (f32) (M2C_FIELD(arg0, f32 *, 0x50) + M2C_FIELD(temp_r29, f32 *, 4));
        fn_800D335C((u32) &sp78, (u32) &spB8, 0U, 0x15DU, 0U, 0U, 0U, 1U, lbl_803896E4 * M2C_FIELD(temp_r29, f32 *, 8));
        spC = lbl_80385588;
        sp70 = spB8;
        sp74 = spBC;
        fn_800D1834(&sp70, &spC, -1);
        temp_r31 = temp_r27_2 * 0xC;
        sp68 = spB8;
        temp_r27_3 = temp_r27_2 * 6;
        sp6C = spBC;
        fn_800D1B50(&sp68, 2, (s32) ((u8 *)&lbl_80213D60 + 0x18 + temp_r31), (s32) ((u8 *)&lbl_80213D60 + 0x48 + temp_r27_3), 0);
        sp60 = spB8;
        sp64 = spBC;
        fn_800D32DC(&sp60, 0, (s32) spB8, ((s32)0));
        sp58 = spB8;
        sp5C = spBC;
        fn_800D214C(&sp58, (s32) (u8) (fn_800D37E8() == 0));
        fn_800D335C((u32) &sp50, (u32) &spB8, 0U, 0x15DU, 0U, 0U, 0U, 1U, lbl_80389610 * M2C_FIELD(temp_r29, f32 *, 8));
        sp8 = lbl_8038558C;
        sp48 = spB8;
        sp4C = spBC;
        fn_800D1834(&sp48, &sp8, -1);
        sp40 = spB8;
        sp44 = spBC;
        fn_800D1B50(&sp40, 2, (s32) ((u8 *)&lbl_80213D60 + 0x60 + temp_r31), (s32) ((u8 *)&lbl_80213D60 + 0x90 + temp_r27_3), 0);
        sp38 = spB8;
        sp3C = spBC;
        fn_800D32DC(&sp38, 0, (s32) spB8, ((s32)0));
        sp30 = spB8;
        sp34 = spBC;
        fn_800D214C(&sp30, (s32) (u8) (fn_800D37E8() == 0));
    }
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) ((lbl_80385B08 * *(&spF0 + (M2C_FIELD(arg0, u32 *, 0x4C) * 0x10))) + M2C_FIELD(arg0, f32 *, 0x54));
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x54);
    if (temp_f1 < lbl_8038962C) {
        M2C_FIELD(arg0, f32 *, 0x54) = (f32) lbl_8038962C;
    } else if (temp_f1 > lbl_80389650) {
        M2C_FIELD(arg0, f32 *, 0x54) = (f32) lbl_80389650;
    }
    temp_r5 = (void *) (arg0 + (M2C_FIELD(arg0, s32 *, 0x48) * 8));
    temp_r4_2 = M2C_FIELD(temp_r5, s32 *, 0x58);
    sp28 = temp_r4_2;
    sp2C = M2C_FIELD(temp_r5, s32 *, 0x5C);
    fn_800D22B4(&sp28, temp_r4_2, (s32) temp_r5);
    temp_r5_2 = (void *) (arg0 + (M2C_FIELD(arg0, s32 *, 0x48) * 8));
    temp_r4_3 = M2C_FIELD(temp_r5_2, s32 *, 0x58);
    sp20 = temp_r4_3;
    sp24 = M2C_FIELD(temp_r5_2, s32 *, 0x5C);
    fn_800D22B4(&sp20, temp_r4_3, (s32) temp_r5_2);
    temp_r5_3 = (void *) (arg0 + (M2C_FIELD(arg0, s32 *, 0x48) * 8));
    temp_r4_4 = M2C_FIELD(temp_r5_3, s32 *, 0x68);
    sp18 = temp_r4_4;
    sp1C = M2C_FIELD(temp_r5_3, s32 *, 0x6C);
    fn_800D22B4(&sp18, temp_r4_4, (s32) temp_r5_3);
    temp_r5_4 = (void *) (arg0 + (M2C_FIELD(arg0, s32 *, 0x48) * 8));
    temp_r4_5 = M2C_FIELD(temp_r5_4, s32 *, 0x68);
    sp10 = temp_r4_5;
    sp14 = M2C_FIELD(temp_r5_4, s32 *, 0x6C);
    fn_800D22B4(&sp10, temp_r4_5, (s32) temp_r5_4);
}
