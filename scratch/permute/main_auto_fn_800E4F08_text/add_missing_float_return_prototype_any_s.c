#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213D60;
__declspec(section ".data") extern M2C_UNK lbl_8025AE50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D2964;
__declspec(section ".data") extern M2C_UNK lbl_802D29D0;
extern f32 lbl_80385520;
extern f32 lbl_80385524;
extern f32 lbl_80385528;
extern u32 lbl_80385AEC;
extern f32 lbl_80385B08;
extern s32 lbl_8038620C;
extern u8 lbl_80386210;
extern const f32 lbl_803895A8;
extern const f32 lbl_803895B4;
extern const f32 lbl_803895B8;
extern const f32 lbl_803895C4;
extern const f32 lbl_803895F4;
extern const f32 lbl_80389610;
extern const f32 lbl_80389628;
extern const f32 lbl_80389630;
extern const f32 lbl_8038963C;
extern f32 lbl_80389650;
extern f32 lbl_80389654;
extern f32 lbl_8038965C;
extern const f32 lbl_80389660;
extern const f32 lbl_80389664;

void fn_800E4F08(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 spB8;
    s32 spB4;
    f32 spB0;
    f32 spAC;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    s32 sp88;
    M2C_UNK sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    M2C_UNK sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    M2C_UNK sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    M2C_UNK sp38;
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
    u32 b0;
    M2C_UNK *var_r28;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 var_f7;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r11;
    s32 temp_r11_2;
    s32 temp_r28;
    s32 temp_r29_2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 var_r12;
    s32 var_r12_2;
    s32 var_r29;
    s32 var_r30;
    s32 var_r31;
    s32 var_r8;
    s32 var_r8_2;
    u32 *var_r5;
    u32 temp_r29;
    u32 temp_r3;
    u32 var_r28_2;
    u8 var_r4;
    u8 var_r4_2;
    void *temp_r10;
    void *temp_r10_2;
    void *temp_r7;
    void *temp_r7_2;

    var_r5 = M2C_FIELD(arg0, u32 **, 0x3C);
    temp_r29 = (u32) lbl_80385AEC >> 8U;
    var_r4 = 0;
    if ((var_r5 != NULL) && ((u32) *var_r5 == (u32) M2C_FIELD(arg0, u32 *, 0x40))) {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        var_r4_2 = 0;
        if ((var_r5 != NULL) && ((u32) *var_r5 == (u32) M2C_FIELD(arg0, u32 *, 0x40))) {
            var_r4_2 = 1;
        }
        if (var_r4_2 != 0) {

        } else {
            var_r5 = NULL;
        }
        M2C_FIELD(M2C_FIELD(var_r5, void **, 0x1D8), f32 *, 0x34) = (f32) ((lbl_803895B8 * (f32) temp_r29) / lbl_803895C4);
    }
    *((s32 *) &temp_f31) = lbl_80389650;
    var_r31 = 0;
    var_r28 = &lbl_8025AE50;
    do {
        var_r31 += 1;
        M2C_FIELD(var_r28, f32 *, 4) = (f32) (temp_f31 + M2C_BITWISE(f32, fn_80076554(0U, M2C_FIELD(var_r28, f32 *, 0), M2C_FIELD(var_r28, f32 *, 8))));
        var_r28 += 0xC;
    } while (var_r31 < 0xA);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) < 4U) {
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) (M2C_FIELD(arg0, f32 *, 0x44) + lbl_80385B08);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x44);
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (temp_f1 == lbl_803895F4) {
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) (temp_f1 - lbl_803895F4);
            sp90 = 0;
            sp94 = -1;
            fn_800D335C((u32) &sp80, (u32) &sp90, 0U, 0x176U, 0U, 0U, 0U, 1U, lbl_80389650);
            sp78 = sp90;
            sp7C = sp94;
            fn_800D1B50(&sp78, 2, (s32) ((u8 *)&lbl_80213D60 + 0x71C), (s32) ((u8 *)&lbl_80213D60 + 0x734), 0);
            sp70 = sp90;
            sp74 = sp94;
            fn_800D1680(&sp70, -1, sp90);
            fn_800D335C((u32) &sp68, (u32) &sp90, 0U, 0x176U, 0U, 0U, 0U, 1U, lbl_80389630);
            sp60 = sp90;
            sp64 = sp94;
            fn_800D1B50(&sp60, 4, (s32) ((u8 *)&lbl_80213D60 + 0x740), (s32) ((u8 *)&lbl_80213D60 + 0x770), 0);
            sp58 = sp90;
            sp5C = sp94;
            fn_800D1680(&sp58, -1, sp90);
            fn_800D335C((u32) &sp50, (u32) &sp90, 0U, 0x176U, 0U, 0U, 0U, 1U, lbl_80389628);
            sp48 = sp90;
            sp4C = sp94;
            fn_800D1B50(&sp48, 4, (s32) ((u8 *)&lbl_80213D60 + 0x788), (s32) ((u8 *)&lbl_80213D60 + 0x7B8), 0);
            sp40 = sp90;
            sp44 = sp94;
            fn_800D1680(&sp40, -1, sp90);
        }
    }
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (M2C_FIELD(arg0, f32 *, 0x48) + lbl_80385B08);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x48);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1_2 == lbl_8038965C) {
        M2C_FIELD(arg0, f32 *, 0x48) = (f32) (temp_f1_2 - lbl_8038965C);
        if ((s8) lbl_80386210 == 0) {
            lbl_8038620C = 0;
            lbl_80386210 = 1;
        }
        lbl_8038620C = (lbl_8038620C + 1) % 3;
        temp_r28 = (s32) (fn_801F9500() * 0xB) / 32768;
        temp_r11 = ((s32) (fn_801F9500() * 2) / 32768) + 1;
        var_r12 = 0;
        var_r8 = 0;
        temp_r9 = temp_r11 * 0xC;
loop_24:
        if (var_r12 < 3) {
            temp_r5 = temp_r28 + var_r12;
            temp_r7 = (u8 *)&lbl_802D2964 + (lbl_8038620C * 0x24) + var_r8;
            temp_r0 = MULT_HI(0x2E8BA2E9, temp_r5);
            var_r8 += temp_r9;
            var_r12 += temp_r11;
            temp_r0_2 = temp_r0 >> 1;
            temp_r10 = (u8 *)&lbl_80213D60 + 0x7D0 + ((temp_r5 - ((temp_r0_2 + ((u32) temp_r0_2 >> 0x1FU)) * 0xB)) * 0xC);
            M2C_FIELD(temp_r7, f32 *, 0) = (f32) M2C_FIELD(temp_r10, f32 *, 0);
            M2C_FIELD(temp_r7, f32 *, 4) = (f32) M2C_FIELD(temp_r10, f32 *, 4);
            M2C_FIELD(temp_r7, f32 *, 8) = (f32) M2C_FIELD(temp_r10, f32 *, 8);
            goto loop_24;
        }
        sp88 = 0;
        sp8C = -1;
        fn_800D335C((u32) &sp38, (u32) &sp88, 0U, 0x171U, 0U, 0U, 0U, 1U, lbl_80389610);
        sp30 = sp88;
        sp34 = sp8C;
        fn_800D1B50(&sp30, 3, (s32) ((u8 *)&lbl_802D2964 + (lbl_8038620C * 0x24)), 0, 0);
        fn_800D335C((u32) &sp28, (u32) &sp88, 0U, 0x173U, 0U, 0U, 0U, 1U, lbl_80389610);
        sp20 = sp88;
        sp24 = sp8C;
        fn_800D1B50(&sp20, 3, (s32) ((u8 *)&lbl_802D2964 + (lbl_8038620C * 0x24)), 0, 0);
        spB0 = M2C_FIELD(&lbl_80213D60, f32 *, 0x854);
        spB4 = M2C_FIELD(&lbl_80213D60, s32 *, 0x858);
        spB8 = M2C_FIELD(&lbl_80213D60, f32 *, 0x85C);
        spB0 = lbl_80389660 * fn_8015F068((s32) temp_r29);
        temp_f0 = lbl_80389660 * fn_8015EFD0((s32) temp_r29);
        sp18 = sp88;
        spB8 = temp_f0;
        sp1C = sp8C;
        fn_800D2618(&sp18, (s32) &spB0, 1, 0, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
        temp_r29_2 = (s32) (fn_801F9500() * 0x1A) / 32768;
        temp_r11_2 = ((s32) (fn_801F9500() * 3) / 32768) + 3;
        var_r12_2 = 0;
        var_r8_2 = 0;
        temp_r9_2 = temp_r11_2 * 0xC;
loop_30:
        if (var_r12_2 < 6) {
            temp_r5_2 = temp_r29_2 + var_r12_2;
            temp_r7_2 = (u8 *)&lbl_802D29D0 + (lbl_8038620C * 0x48) + var_r8_2;
            temp_r0_3 = MULT_HI(0x4EC4EC4F, temp_r5_2);
            var_r8_2 += temp_r9_2;
            var_r12_2 += temp_r11_2;
            temp_r0_4 = temp_r0_3 >> 3;
            temp_r10_2 = (u8 *)&lbl_80213D60 + 0x860 + ((temp_r5_2 - ((temp_r0_4 + ((u32) temp_r0_4 >> 0x1FU)) * 0x1A)) * 0xC);
            M2C_FIELD(temp_r7_2, f32 *, 0) = (f32) M2C_FIELD(temp_r10_2, f32 *, 0);
            M2C_FIELD(temp_r7_2, f32 *, 4) = (f32) M2C_FIELD(temp_r10_2, f32 *, 4);
            M2C_FIELD(temp_r7_2, f32 *, 8) = (f32) M2C_FIELD(temp_r10_2, f32 *, 8);
            goto loop_30;
        }
        fn_800D335C((u32) &sp10, (u32) &sp88, 0U, 0x172U, 0U, 0U, 0U, 1U, lbl_80389610);
        sp8 = sp88;
        spC = sp8C;
        fn_800D1B50(&sp8, 6, (s32) ((u8 *)&lbl_802D29D0 + (lbl_8038620C * 0x48)), 0, 0);
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) < 4U) {
        M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (M2C_FIELD(arg0, f32 *, 0x4C) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x4C) < lbl_803895A8) {
            temp_f31_2 = lbl_80385520;
            var_r28_2 = 0;
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (temp_f31_2 + (((lbl_80385524 - temp_f31_2) * (f32) fn_801F9500()) / lbl_803895B4));
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (M2C_FIELD(arg0, f32 *, 0x4C) / (((f32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) * lbl_80389664) + lbl_80389650));
            var_r30 = 0;
            var_r29 = fn_801F9500() % M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
loop_38:
            if ((var_r30 < 4) && (var_r29 >= 0)) {
                /* add `extern f32 fn_8001DB04(s32);` at file scope if retail shows a bare `bl` with no conversion */
                var_r28_2 = fn_8001DB04((u32) var_r30);
                if (var_r28_2 != 0) {
                    var_r29 -= 1;
                }
                var_r30 += 1;
                goto loop_38;
            }
            if (var_r28_2 != 0) {
                temp_f1_3 = fn_8015F068((s32) ((fn_801F9500() << 0xE) / 32767));
                temp_f3 = (lbl_8038963C * M2C_FIELD(var_r28_2, f32 *, 0x60)) + M2C_FIELD(var_r28_2, f32 *, 0x70);
                var_f7 = lbl_803895A8;
                temp_f6 = (lbl_8038963C * M2C_FIELD(var_r28_2, f32 *, 0x68)) + M2C_FIELD(var_r28_2, f32 *, 0x78);
                temp_f2 = (f32) temp_f3;
                temp_f8 = (f32) temp_f6;
                spA4 = temp_f3;
                spA8 = var_f7;
                temp_f8_2 = (temp_f1_3 * (lbl_80385528 - lbl_80389654)) + lbl_80389654;
                spAC = temp_f6;
                temp_f0_2 = (temp_f8 * temp_f8) + ((temp_f2 * temp_f2) + (var_f7 * var_f7));
                if (temp_f0_2 != var_f7) {
                    var_f7 = (f32) __frsqrte(temp_f0_2);
                }
                temp_f5 = spA4 * var_f7;
                temp_f4 = spA8 * var_f7;
                temp_f3_2 = spAC * var_f7;
                sp98 = temp_f5;
                sp9C = temp_f4;
                spA0 = temp_f3_2;
                spA4 = (f32) temp_f5 * temp_f8_2;
                spA8 = (f32) temp_f4 * temp_f8_2;
                spAC = (f32) temp_f3_2 * temp_f8_2;
                temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x50);
                if (temp_r3 != 0) {
                    fn_800E985C((void *) temp_r3, &spA4, fn_801F9500() & 1);
                }
            }
        }
    }
}
