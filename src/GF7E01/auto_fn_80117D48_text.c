#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 saved_reg_f14;

M2C_UNK fn_800D1834(s32 *, s32 *, M2C_UNK, s32);    /* extern */
M2C_UNK fn_800E871C(s32 *, s32, s32);               /* extern */
M2C_UNK fn_8015D214(s32, f32, f32);                 /* extern */
M2C_UNK fn_8015EAE8(s32, s32);                      /* extern */
__declspec(section ".data") extern s32 lbl_80215AD8;
__declspec(section ".data") extern M2C_UNK lbl_80215AF4;
__declspec(section ".data") extern M2C_UNK lbl_80223470;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A5D4;
extern f32 lbl_8038A5D8;
extern const f32 lbl_8038A5E8;
extern const f32 lbl_8038A608;
extern const f32 lbl_8038A628;
extern const f32 lbl_8038A62C;
extern const f32 lbl_8038A630;
extern const f32 lbl_8038A634;
extern const f32 lbl_8038A638;
extern f32 lbl_8038A63C;
extern const f32 lbl_8038A640;
extern const f32 lbl_8038A644;
extern const f32 lbl_8038A648;
extern const f32 lbl_8038A650;

void fn_80117D48(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 __attribute__((aligned(16))) sp98;
    u32 var_r28;
    f32 sp90;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    M2C_UNK sp64;
    f32 sp94;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    M2C_UNK sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    f32 temp_f7;
    s32 sp10;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    M2C_UNK sp14;
    f32 var_f1;
    u32 b0;
    s32 *var_r27;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r6;
    s32 var_r28_2;
    s32 var_r29;
    u32 var_r27_2;
    M2C_UNK sp5C;
    u8 temp_r0;
    u8 temp_r0_2;

    u32 saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    spA0 = lbl_8038A5D8;
    spA8 = lbl_8038A5D8;
    temp_f3 = lbl_8038A5D8 * lbl_80385B08;
    temp_f0 = -(lbl_8038A62C * lbl_80385B08);
    spA4 = temp_f0;
    temp_f2 = (f32) temp_f0 * lbl_80385B08;
    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) (M2C_FIELD(arg0, f32 *, 0x1B0) + temp_f3);
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) (M2C_FIELD(arg0, f32 *, 0x1B4) + temp_f2);
    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1B8) + temp_f3);
    fn_800312A0(arg0 + 0x1E0, arg0 + 0x1B0, (u32) &spA0, arg0, lbl_8038A628, temp_f2);
    if ((u8) M2C_FIELD(arg0, u8 *, 0xE0) != 3) {
        sp6C = M2C_FIELD(&lbl_80223470, f32 *, 0);
        temp_f7 = lbl_8038A630 * lbl_80385B08;
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) * (M2C_FIELD(arg0, f32 *, 0xF0) * lbl_80385B08));
        temp_f6 = sp6C * temp_f7;
        sp70 = M2C_FIELD(&lbl_80223470, f32 *, 4);
        sp74 = M2C_FIELD(&lbl_80223470, f32 *, 8);
        temp_f5 = sp70 * temp_f7;
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) * (M2C_FIELD(arg0, f32 *, 0xF0) * lbl_80385B08));
        temp_f4 = sp74 * temp_f7;
        sp6C = temp_f6;
        sp70 = temp_f5;
        sp74 = temp_f4;
        M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x108) * (M2C_FIELD(arg0, f32 *, 0xF0) * lbl_80385B08));
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - temp_f6);
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) - temp_f5);
        M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) - temp_f4);
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (M2C_FIELD(arg0, f32 *, 0xF0) - temp_f7);
        if (M2C_FIELD(arg0, f32 *, 0xF0) < lbl_8038A5D8) {
            M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A5D8;
        }
        temp_f2_2 = lbl_8038A5E8 * temp_f7;
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) -((temp_f2_2 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x114));
        fn_8015D214(arg0 + 0x40, lbl_80385B08, temp_f2_2);
        temp_r3 = arg0 + 0x110;
        fn_8015EAE8(temp_r3, temp_r3);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x110));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x114));
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0x118));
        temp_f1 = lbl_8038A628 + M2C_FIELD(arg0, f32 *, 0x164);
        if (M2C_FIELD(arg0, f32 *, 0x84) < temp_f1) {
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (lbl_8038A608 + temp_f1);
        }
        if (((u8) M2C_FIELD(arg0, u8 *, 0xE1) == 0) && ((u8) M2C_FIELD(arg0, u8 *, 0xE0) != 2)) {
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
        }
    }
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x1C4);
    if (temp_f3_2 < lbl_8038A634) {
        M2C_FIELD(arg0, f32 *, 0x1C4) = (f32) ((lbl_8038A638 * (lbl_8038A634 * lbl_80385B08)) + temp_f3_2);
    } else if (M2C_FIELD(arg0, f32 *, 0x1C8) < lbl_8038A63C) {
        M2C_FIELD(arg0, f32 *, 0x1C4) = (f32) lbl_8038A634;
        M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) ((lbl_8038A5E8 * (lbl_8038A63C * lbl_80385B08)) + M2C_FIELD(arg0, f32 *, 0x1C8));
    } else {
        M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) lbl_8038A63C;
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 0xE0);
    switch ((s32) temp_r0) {                        /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        temp_r0_2 = M2C_FIELD(arg0, u8 *, 0xE1);
        switch ((s32) temp_r0_2) {                  /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (M2C_FIELD(arg0, f32 *, 0xE8) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0xE8) == lbl_8038A5D8) {
                M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_8038A5D8;
                M2C_FIELD(arg0, u8 *, 0xE1) = 1U;
                M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A640;
                fn_800D335C((u32) &sp64, 0U, 0U, 0x50U, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A5D4);
                var_r27 = &lbl_80215AD8;
                var_r28 = arg0;
                M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) lbl_8038A644;
                var_r29 = 0;
                do {
                    fn_800D335C((u32) &sp14, var_r28 + 0x23C, arg0, 0x16BU, 0U, 0U, 0U, 1U, lbl_8038A5D4);
                    sp1C = M2C_FIELD(var_r28, s32 *, 0x23C);
                    sp20 = M2C_FIELD(var_r28, s32 *, 0x240);
                    fn_800D2EF8(&sp1C, arg0 + 0x40);
                    sp10 = *var_r27;
                    temp_r6 = M2C_FIELD(var_r28, s32 *, 0x23C);
                    sp24 = temp_r6;
                    sp28 = M2C_FIELD(var_r28, s32 *, 0x240);
                    fn_800D1834(&sp24, &sp10, -1, temp_r6);
                    sp2C = M2C_FIELD(var_r28, s32 *, 0x23C);
                    sp30 = M2C_FIELD(var_r28, s32 *, 0x240);
                    fn_800D255C(lbl_8038A5D8, lbl_8038A648, lbl_8038A5D8, M2C_ERROR(/* Read from unset register $f4 */));
                    var_r29 += 1;
                    var_r27 += 4;
                    var_r28 += 8;
                } while (var_r29 < 7);
                fn_8009145C(0x8DU, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A5D4, lbl_8038A5D8);
                sp90 = M2C_FIELD(&lbl_80215AF4, f32 *, 0);
                sp94 = M2C_FIELD(&lbl_80215AF4, f32 *, 4);
                sp98 = M2C_FIELD(&lbl_80215AF4, f32 *, 8);
                sp90 = M2C_FIELD(arg0, f32 *, 0x80);
                sp94 = lbl_8038A5E8 + M2C_FIELD(arg0, f32 *, 0x84);
                sp98 = M2C_FIELD(arg0, f32 *, 0x88);
                fn_800D335C((u32) &sp5C, arg0 + 0x234, arg0, 0x16CU, (u32) &sp90, 0U, 0U, 1U, lbl_8038A5D4);
                sp54 = M2C_FIELD(arg0, s32 *, 0x234);
                sp58 = M2C_FIELD(arg0, s32 *, 0x238);
                fn_800D214C(&sp54, 0);
                temp_r5 = M2C_FIELD(arg0, s32 *, 0x234);
                sp4C = temp_r5;
                sp50 = M2C_FIELD(arg0, s32 *, 0x238);
                fn_800E871C(&sp4C, arg0 + 0x84, temp_r5);
                M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) lbl_8038A608;
                M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
                return;
            }
        case 2:                                     /* switch 2 */
            return;
        case 1:                                     /* switch 2 */
            if (temp_r0_2 == 1) {
                var_f1 = M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E904(&sp80, arg0 + 0x110)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                if (var_f1 < lbl_8038A608) {
                    var_f1 = lbl_8038A608;
                }
                temp_f1_2 = M2C_BITWISE(f32, fn_80063274(arg0 + 0x80, (u32) &sp80, arg0 + 0x200, arg0, 0xFU, lbl_8038A5D4, var_f1));
                if (temp_f1_2 > lbl_8038A5D8) {
                    temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x208) * temp_f1_2;
                    sp80 = temp_f3_3;
                    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x20C) * temp_f1_2;
                    sp84 = temp_f0_2;
                    temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x210) * temp_f1_2;
                    sp88 = temp_f0_3;
                    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f3_3);
                    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + temp_f0_2);
                    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + temp_f0_3);
                    M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
                    M2C_FIELD(arg0, u8 *, 0xE1) = 0U;
                    fn_8009145C(0x7EU, arg0 + 0x80, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A5D4, lbl_8038A5D8);
                }
            }
            if (((M2C_FIELD(arg0, f32 *, 0x118) * M2C_FIELD(arg0, f32 *, 0x108)) + ((M2C_FIELD(arg0, f32 *, 0x110) * M2C_FIELD(arg0, f32 *, 0x100)) + (M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x104)))) < lbl_8038A5D8) {
                M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
                fn_8009145C(0x7EU, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A5D4, lbl_8038A5D8);
                return;
            }
            break;
        }
        break;
    case 1:                                         /* switch 1 */
        if (M2C_FIELD(arg0, s16 *, 0xE2) < 0) {
            M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
            M2C_FIELD(arg0, s16 *, 0xE2) = 0;
            M2C_FIELD(arg0, u8 *, 0xEE) = (u8) M2C_FIELD(arg0, u8 *, 0x161);
            fn_8009145C(0x7EU, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A5D4, lbl_8038A5D8);
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
            return;
        }
        M2C_FIELD(arg0, u8 *, 0xE0) = 0U;
        return;
    case 2:                                         /* switch 1 */
        temp_f1_3 = M2C_BITWISE(f32, fn_800D335C((u32) &sp44, 0U, 0U, 0x17U, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A5D4));
        if ((u8) M2C_FIELD(arg0, u8 *, 0xE1) == 0) {
            fn_801186A8(arg0, arg0 + 0x80, 8U, -1U, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */));
        } else {
            fn_801186A8(arg0, arg0 + 0x80, 0x40U, M2C_FIELD(arg0, u32 *, 0x34), temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */));
        }
        M2C_FIELD(arg0, u8 *, 0xE0) = 3U;
        M2C_FIELD(arg0, u8 *, 0xE1) = 3U;
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_8038A5D8;
        temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x234);
        sp3C = temp_r5_2;
        sp40 = M2C_FIELD(arg0, s32 *, 0x238);
        fn_800D32DC(&sp3C, 0, temp_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
        var_r28_2 = 0;
        var_r27_2 = arg0;
        do {
            temp_r5_3 = M2C_FIELD(var_r27_2, s32 *, 0x23C);
            sp34 = temp_r5_3;
            sp38 = M2C_FIELD(var_r27_2, s32 *, 0x240);
            fn_800D32DC(&sp34, 0, temp_r5_3, M2C_ERROR(/* Read from unset register $r6 */));
            var_r28_2 += 1;
            var_r27_2 += 8;
        } while (var_r28_2 < 7);
        return;
    case 3:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (M2C_FIELD(arg0, f32 *, 0xE8) + lbl_80385B08);
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x1D0);
        if (temp_f1_4 > lbl_8038A5D8) {
            M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) (temp_f1_4 - lbl_80385B08);
            return;
        }
        temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x1CC);
        if (temp_f2_3 > lbl_8038A5D8) {
            M2C_FIELD(arg0, f32 *, 0x1CC) = (f32) -((lbl_8038A650 * lbl_80385B08) - temp_f2_3);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xEC) = 0;
        if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        break;
    }
}
