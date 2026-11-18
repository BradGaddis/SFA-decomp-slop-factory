#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_8004A6AC(u32);                           /* extern */
M2C_UNK fn_800C25B8(u32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80227B68;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_803879E4;
extern const f32 lbl_803879E8;
extern const f32 lbl_803879F0;
extern const f32 lbl_80387A0C;
extern const f32 lbl_80387A1C;
extern const f32 lbl_80387A20;
extern const f32 lbl_80387A24;
extern f32 lbl_80387A28;
extern f32 lbl_80387A2C;

u32 fn_800562F0(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_UNK sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    s32 sp44;
    s32 sp40;
    f32 sp34;
    f32 sp30;
    s32 sp2C;
    s32 sp28;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f1;
    f32 var_f3;
    s32 var_r28;
    s16 var_r3;
    s32 temp_r0;
    s16 temp_r0_2;
    u32 temp_ret;
    u32 temp_r4;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 *temp_r27;
    u8 *temp_r29;
    u8 *var_r27;

    u8 *sp24;
    u8 *sp20;
    u8 *sp3C;
    u8 *sp38;
    var_r28 = 1;
    temp_r29 = M2C_FIELD(arg0, void **, 0x338);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2AC) == 0) {
        temp_ret = fn_800F9FC0(M2C_FIELD(temp_r29, u32 *, 0x6C), temp_r29 + 0x74, temp_r29 + 0x78, 2U, 1U, M2C_FIELD(arg0, f32 *, 0x110) / lbl_803879F0, farg1, farg2, ((s32)0), ((s32)0));
        var_f1 = M2C_BITWISE(f32, temp_ret);
        if (temp_ret != 0) {
            M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
        }
        goto block_5;
    }
    var_f1 = M2C_FIELD(arg0, f32 *, 0x330);
    ((s32)0);
    if (var_f1 == lbl_803879E4) {
        fn_8003CE84((u32) &lbl_802B2900, arg0);
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
block_5:
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2AC);
    switch (temp_r0) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        temp_r4 = M2C_FIELD(temp_r29, u32 *, 0xB8);
        if (temp_r4 != 0U) {
            var_r27 = (unsigned char *) (temp_r4 + (M2C_FIELD(temp_r29, s32 *, 0xB0) * 0x18));
loop_34:
            if ((s32) M2C_FIELD(temp_r29, s32 *, 0xB0) < (s32) M2C_FIELD(temp_r29, s32 *, 0xB4)) {
                if (!(((f32) M2C_FIELD(temp_r29, s32 *, 0x74) + M2C_FIELD(temp_r29, f32 *, 0x78)) < ((f32) M2C_FIELD(var_r27, s16 *, 2) + M2C_FIELD(var_r27, f32 *, 4)))) {
                    temp_r0_2 = M2C_FIELD(var_r27, s16 *, 0);
                    if ((u32) temp_r0_2 <= 0x10U) {
                        switch (temp_r0_2) {        /* switch 2 */
                        case 1:                     /* switch 2 */
                            M2C_FIELD(temp_r29, u8 *, 0xC0) = 1U;
                            M2C_FIELD(temp_r29, f32 *, 0xBC) = (f32) lbl_803879E4;
                            break;
                        case 2:                     /* switch 2 */
                            M2C_FIELD(temp_r29, u8 *, 0xC0) = 0U;
                            break;
                        case 3:                     /* switch 2 */
                            fn_80045AA8(arg0, 1U);
                            break;
                        case 4:                     /* switch 2 */
                            fn_80045AA8(arg0, 0U);
                            break;
                        case 6:                     /* switch 2 */
                            fn_8004600C(arg0, 2U, M2C_FIELD(var_r27, u32 *, 8), (u32) M2C_FIELD(arg0, u8 *, 0xE6), -1U);
                            fn_8004A6AC(arg0);
                            fn_801107AC((s32) M2C_FIELD(arg0, u8 *, 0x2B0), arg0 + 0x268);
                            if (M2C_FIELD(arg0, s16 *, 0x268) <= 0) {
                                fn_8011041C((u32) M2C_FIELD(arg0, u8 *, 0x2B0), arg0, M2C_FIELD(temp_r29, u32 *, 0x6C), ((s32)0));
                            }
                            break;
                        case 7:                     /* switch 2 */
                            fn_800C25B8(M2C_FIELD(var_r27, u32 *, 8));
                            break;
                        case 11:                    /* switch 2 */
                            if (fn_801103B8((void *) arg0, ((s32)0)) == 0) {
                                fn_8011041C((u32) M2C_FIELD(arg0, u8 *, 0x2B0), arg0, M2C_FIELD(temp_r29, u32 *, 0x6C), ((s32)0));
                                fn_800C25B8(M2C_FIELD(var_r27, u32 *, 8));
                                fn_800C25B8(M2C_FIELD(var_r27, u32 *, 0xC));
                                fn_800C25B8(M2C_FIELD(var_r27, u32 *, 0x10));
                                M2C_FIELD(temp_r29, u8 *, 0xC2) = (u8) M2C_FIELD(var_r27, s32 *, 0x14);
                                M2C_FIELD(temp_r29, u8 *, 0xC3) = 0U;
                                M2C_FIELD(arg0, s32 *, 0x2AC) = 1;
                            }
                            break;
                        case 12:                    /* switch 2 */
                            fn_8011041C((u32) M2C_FIELD(arg0, u8 *, 0x2B0), arg0, M2C_FIELD(temp_r29, u32 *, 0x6C), ((s32)0));
                            fn_800C2570();
                            fn_800C2570();
                            fn_800C2570();
                            if (M2C_FIELD(arg0, s16 *, 0x268) <= 0) {
                                M2C_FIELD(temp_r29, u8 *, 0xC2) = (u8) M2C_FIELD(var_r27, s32 *, 0x14);
                                M2C_FIELD(temp_r29, u8 *, 0xC3) = 0U;
                                M2C_FIELD(arg0, s32 *, 0x2AC) = 1;
                            }
                            break;
                        case 13:                    /* switch 2 */
                            M2C_FIELD(temp_r29, u8 *, 0xC1) = 1U;
                            M2C_FIELD(temp_r29, f32 *, 0xE0) = (f32) lbl_803879E4;
                            M2C_FIELD(temp_r29, f32 *, 0xD8) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) / lbl_803879F0);
                            M2C_FIELD(temp_r29, f32 *, 0xDC) = (f32) M2C_FIELD(var_r27, u32 *, 8);
                            M2C_FIELD(temp_r29, f32 *, 0xE4) = (f32) ((f32) M2C_FIELD(var_r27, u32 *, 0xC) / lbl_80387A1C);
                            break;
                        case 14:                    /* switch 2 */
                            M2C_FIELD(temp_r29, u8 *, 0x80) = 1U;
                            break;
                        case 15:                    /* switch 2 */
                            M2C_FIELD(temp_r29, u8 *, 0x80) = 0U;
                            break;
                        case 16:                    /* switch 2 */
                            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1) {
                                fn_80022CFC(arg0 + 0x80, (s32) (u8) (M2C_FIELD(var_r27, u32 *, 8) + 0x11));
                            } else {
                                fn_80121A08(arg0 + 0x80, (s32) (u8) (M2C_FIELD(var_r27, u32 *, 8) + 0x11));
                            }
                            break;
                        }
                    }
                    var_r27 += 0x18;
                    M2C_FIELD(temp_r29, s32 *, 0xB0) = (s32) (M2C_FIELD(temp_r29, s32 *, 0xB0) + 1);
                    goto loop_34;
                }
            }
        }
        if ((u8) M2C_FIELD(temp_r29, u8 *, 0xC1) != 0) {
            temp_f0 = M2C_FIELD(temp_r29, f32 *, 0xE4);
            ((s32)0);
            if (temp_f0 == lbl_80385B08) {
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(temp_r29, f32 *, 0xDC);
                M2C_FIELD(temp_r29, u8 *, 0xC1) = 0U;
            } else {
                M2C_FIELD(temp_r29, f32 *, 0xE0) = (f32) (M2C_FIELD(temp_r29, f32 *, 0xE0) + (lbl_80385B08 / temp_f0));
                if (M2C_FIELD(temp_r29, f32 *, 0xE0) > lbl_803879E8) {
                    M2C_FIELD(temp_r29, f32 *, 0xE0) = (f32) lbl_803879E8;
                }
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) (lbl_803879F0 * fn_8003C180(0, ((s32)0), ((s32)0), ((s32)0)));
                ((s32)0);
                if (M2C_FIELD(temp_r29, f32 *, 0xE0) == lbl_803879E8) {
                    M2C_FIELD(temp_r29, u8 *, 0xC1) = 0U;
                }
                if (M2C_FIELD(temp_r29, f32 *, 0xD8) > M2C_FIELD(temp_r29, f32 *, 0xDC)) {
                    var_r28 = 0;
                } else {
                    var_r28 = 2;
                }
            }
        }
  temp_r27 = (unsigned char *) (M2C_FIELD(temp_r29, s32 *, 0x7C) + (M2C_FIELD(temp_r29, s32 *, 0x74) * 0x44));
         sp4C = M2C_FIELD(temp_r29, f32 *, 0x88);
        sp50 = M2C_FIELD(temp_r29, f32 *, 0x8C);
        sp54 = M2C_FIELD(temp_r29, f32 *, 0x90);
        fn_800FA944(temp_r29 + 0x88, temp_r27, temp_r27 + 0xC, temp_r27 + 0x18, temp_r27 + 0x24, ((s32)0));
        fn_800FA9E0((u32) (temp_r29 + 0xA0), M2C_FIELD(temp_r29, f32 *, 0x78));
        M2C_FIELD(temp_r29, s32 *, 0xA0) = (s32) -M2C_FIELD(temp_r29, s32 *, 0xA0);
        fn_8015E8A8(&sp4C, &sp4C, temp_r29 + 0x88);
        var_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        M2C_FIELD(temp_r29, f32 *, 0xAC) = var_f1;
        break;
    case 1:                                         /* switch 1 */
        temp_r0_3 = M2C_FIELD(temp_r29, u8 *, 0xC3);
        switch ((s32) temp_r0_3) {                  /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            M2C_FIELD(temp_r29, f32 *, 0xC4) = (f32) lbl_803879E4;
            M2C_FIELD(temp_r29, s32 *, 0xC8) = (s32) M2C_FIELD(temp_r29, s32 *, 0xA0);
            M2C_FIELD(temp_r29, s32 *, 0xD0) = (s32) M2C_FIELD(temp_r29, s32 *, 0xA4);
            temp_r0_4 = M2C_FIELD(temp_r29, u8 *, 0xC2);
            switch ((s32) temp_r0_4) {              /* switch 4; irregular */
            default:                                /* switch 4 */
                M2C_FIELD(temp_r29, s32 *, 0xCC) = (s32) M2C_FIELD(temp_r29, s32 *, 0xA0);
                M2C_FIELD(temp_r29, s32 *, 0xD4) = (s32) M2C_FIELD(temp_r29, s32 *, 0xA4);
                break;
            case 0:                                 /* switch 4 */
                M2C_FIELD(temp_r29, s32 *, 0xCC) = (s32) (M2C_FIELD(temp_r29, s32 *, 0xA0) - 0x4000);
                M2C_FIELD(temp_r29, s32 *, 0xD4) = (s32) M2C_FIELD(temp_r29, s32 *, 0xA4);
                break;
            case 2:                                 /* switch 4 */
                M2C_FIELD(temp_r29, s32 *, 0xCC) = (s32) M2C_FIELD(temp_r29, s32 *, 0xA0);
                M2C_FIELD(temp_r29, s32 *, 0xD4) = (s32) (M2C_FIELD(temp_r29, s32 *, 0xA4) - 0x4000);
                break;
            case 3:                                 /* switch 4 */
                M2C_FIELD(temp_r29, s32 *, 0xCC) = (s32) M2C_FIELD(temp_r29, s32 *, 0xA0);
                M2C_FIELD(temp_r29, s32 *, 0xD4) = (s32) (M2C_FIELD(temp_r29, s32 *, 0xA4) + 0x4000);
                break;
            case 4:                                 /* switch 4 */
                M2C_FIELD(temp_r29, s32 *, 0xCC) = (s32) (M2C_FIELD(temp_r29, s32 *, 0xA0) - 0x8000);
                M2C_FIELD(temp_r29, s32 *, 0xD4) = (s32) M2C_FIELD(temp_r29, s32 *, 0xA4);
                break;
            }
            M2C_FIELD(temp_r29, u8 *, 0xC3) = (u8) (M2C_FIELD(temp_r29, u8 *, 0xC3) + 1);
            /* fallthrough */
        case 1:                                     /* switch 3 */
            M2C_FIELD(temp_r29, f32 *, 0xC4) = (f32) (M2C_FIELD(temp_r29, f32 *, 0xC4) + lbl_80385B08);
            if (M2C_FIELD(temp_r29, f32 *, 0xC4) > lbl_803879E8) {
                M2C_FIELD(temp_r29, f32 *, 0xC4) = (f32) lbl_803879E8;
            }
            M2C_FIELD(temp_r29, s32 *, 0xA0) = (s32) fn_8003C180(1, 0x43300000, M2C_FIELD(temp_r29, s32 *, 0xC8) ^ 0x80000000, ((s32)0));
            M2C_FIELD(temp_r29, s32 *, 0xA4) = (s32) fn_8003C180(1, M2C_FIELD(temp_r29, s32 *, 0xD0) ^ 0x80000000, ((s32)0), ((s32)0));
            sp40 = M2C_FIELD(temp_r29, s32 *, 0xA4);
            sp44 = -M2C_FIELD(temp_r29, s32 *, 0xA0);
            sp48 = M2C_FIELD(temp_r29, f32 *, 0xAC);
            fn_8003C754(&sp34, &sp40);
            M2C_FIELD(temp_r29, f32 *, 0x88) = (f32) (M2C_FIELD(temp_r29, f32 *, 0x88) + sp34);
            M2C_FIELD((u32) temp_r29, f32 *, 0x8C) = (f32) (M2C_FIELD((u32) temp_r29, f32 *, 0x8C) + (u32) sp38);
            var_f1 = M2C_FIELD(temp_r29, f32 *, 0x90);
            M2C_FIELD((u32) temp_r29, f32 *, 0x90) = (f32) (var_f1 + (u32) sp3C);
            break;
        }
        break;
    case 2:                                         /* switch 1 */
        sp28 = M2C_FIELD(temp_r29, s32 *, 0xA4);
        sp2C = -M2C_FIELD(temp_r29, s32 *, 0xA0);
        sp30 = M2C_FIELD(temp_r29, f32 *, 0xAC);
        fn_8003C754(&sp1C, &sp28);
        M2C_FIELD(temp_r29, f32 *, 0x88) = (f32) (M2C_FIELD(temp_r29, f32 *, 0x88) + sp1C);
        M2C_FIELD((u32) temp_r29, f32 *, 0x8C) = (f32) (M2C_FIELD((u32) temp_r29, f32 *, 0x8C) + (u32) sp20);
        var_f1 = M2C_FIELD(temp_r29, f32 *, 0x90);
        M2C_FIELD((u32) temp_r29, f32 *, 0x90) = (f32) (var_f1 + (u32) sp24);
        break;
    }
    fn_8004A6E8(arg0, var_r28 - 1, var_f1, ((s32)0));
    fn_800482C4((void *) arg0, (s32) (u8) (var_r28 == 0));
    var_f3 = lbl_80387A24;
    M2C_FIELD(temp_r29, f32 *, 0x84) = (f32) -((lbl_80387A0C * fn_8003C7E8(M2C_FIELD(temp_r29, s32 *, 0xA4))) - M2C_FIELD(temp_r29, f32 *, 0x84));
    temp_f1 = M2C_FIELD(temp_r29, f32 *, 0x84);
    if (var_f3 > temp_f1) {

    } else {
        *((s32 *) &var_f3) = temp_f1;
    }
    var_f0 = lbl_80387A28;
    if (var_f3 > var_f0) {

    } else {
        var_f0 = lbl_80387A24;
        if (var_f0 > temp_f1) {

        } else {
            var_f0 = temp_f1;
        }
    }
    M2C_FIELD(temp_r29, f32 *, 0x84) = var_f0;
    temp_f3 = M2C_FIELD(temp_r29, f32 *, 0x84);
    M2C_FIELD(temp_r29, f32 *, 0x84) = (f32) -((lbl_80387A2C * temp_f3 * lbl_80385B00) - temp_f3);
    M2C_FIELD(temp_r29, s16 *, 0x82) = (s16) M2C_FIELD(temp_r29, s32 *, 0xA4);
    M2C_FIELD(temp_r29, s32 *, 0xA8) = (s32) (lbl_80387A20 * M2C_FIELD(temp_r29, f32 *, 0x84));
    sp10 = M2C_FIELD(temp_r29, f32 *, 0x88);
    sp14 = M2C_FIELD(temp_r29, f32 *, 0x8C);
    sp18 = M2C_FIELD(temp_r29, f32 *, 0x90);
    sp8 = (s16) M2C_FIELD(temp_r29, s32 *, 0x60);
    spA = (s16) M2C_FIELD(temp_r29, s32 *, 0x64);
    spC = (s16) M2C_FIELD(temp_r29, s32 *, 0x68);
    fn_8001295C((s32) &sp58, (s32) &sp8, 2);
    fn_800131C4(&sp10, &sp10, &sp58);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(temp_r29, f32 *, 0x50) + sp10);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(temp_r29, f32 *, 0x54) + sp14);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(temp_r29, f32 *, 0x58) + sp18);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(temp_r29, s32 *, 0x60) + M2C_FIELD(temp_r29, s32 *, 0xA0));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(temp_r29, s32 *, 0x64) + M2C_FIELD(temp_r29, s32 *, 0xA4));
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(temp_r29, s32 *, 0x68) + M2C_FIELD(temp_r29, s32 *, 0xA8));
    if ((u8) M2C_FIELD(temp_r29, u8 *, 0xC0) != 0) {
        M2C_FIELD(temp_r29, f32 *, 0xBC) = (f32) (M2C_FIELD(temp_r29, f32 *, 0xBC) - lbl_80385B08);
        if (M2C_FIELD(temp_r29, f32 *, 0xBC) < lbl_803879E4) {
            M2C_FIELD(temp_r29, f32 *, 0xBC) = M2C_BITWISE(f32, fn_800469A8(arg0));
        }
    }
    /* add `extern f32 fn_800FE83C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_800FE83C(M2C_FIELD(arg0, s32 *, 0x94), (s32) *((u8 *)&lbl_80227B68 + (M2C_FIELD(arg0, u8 *, 0x2B0) * 2)), ((s32)0), ((s32)0), ((s32)0));
    if ((u8) M2C_FIELD(temp_r29, u8 *, 0x80) != 0) {
        var_r3 = (s16) &lbl_802A2B60;
        if ((u8) M2C_FIELD((s16) &lbl_802A2B60, u8 *, 0x13F) != 1) {
            var_r3 = fn_8010AEC8(arg0 + 0x80, (s32) M2C_FIELD(arg0, u8 *, 0x2B1));
        }
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x2B2) != 0) {
        var_r3 = fn_8010B150(arg0 + 0x80, (s32) M2C_FIELD(arg0, u8 *, 0x2B1));
    }
    return (u32) var_r3;
}
