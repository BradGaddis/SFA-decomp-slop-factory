#include "types.h"
extern f64 lbl_8021D1B0[6];
extern f64 lbl_8022A4B0[2];
extern u32 lbl_8022A4C0[43];
extern f64 lbl_802BD140[12];
extern u8 *lbl_80385190;
extern u32 lbl_80385194;
extern u32 lbl_80385AE8;
extern u32 lbl_80385DCC;
extern u8 *lbl_80385DD0;
extern u32 lbl_80385DE4;
extern u16 lbl_80385E2C;
extern u32 lbl_80385E40;
extern u32 lbl_80387DE8;
extern u32 lbl_80387DEC;
extern u32 lbl_80387DFC;
extern u32 lbl_80387E44;
extern u32 lbl_80387E58;
extern u32 lbl_80387EE4;
extern u32 lbl_80387EF0;
extern u32 lbl_80387EF4;
extern u32 lbl_80387EF8;
extern u32 lbl_80387EFC;
extern u32 lbl_80387F00;
extern u32 lbl_80387F04;

extern M2C_UNK fn_8008D454();                         /* extern */

void fn_8006C058(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u32 __attribute__((aligned(16))) sp44;
extern u32 fn_8006E1D0();
    u32 sp3C;
    u32 sp40;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    M2C_UNK sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f25;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r6;
    s32 var_r30;
    s32 var_r31;
    u32 temp_r0;

    switch ((s32) arg0) {                           /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        switch ((s32) arg1) {                       /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            if ((u32) lbl_80385DD0 != 0) {
                temp_r30 = *lbl_80385DD0;
                temp_r31 = arg1 * 8;
                fn_8008D454(&sp8);
                sp8 += 0x8000;
                fn_800139B8((s32) &sp24, (s32) &sp8, 0, 0);
                temp_f3 = (*( f32 *)(u8 *)&(lbl_80387E58));
                sp48 = -((temp_f3 * sp3C) - M2C_FIELD(lbl_80385190, f32 *, 0));
                sp4C = -((temp_f3 * sp40) - M2C_FIELD(lbl_80385190, f32 *, 4));
                sp50 = -((temp_f3 * sp44) - M2C_FIELD(lbl_80385190, f32 *, 8));
                fn_8016106C((s32) *(u32 *)(temp_r30 + temp_r31), 3);
                fn_80016E6C((s32) *(u32 *)(temp_r30 + temp_r31), (s32) &sp24);
                return;
            }
        case 2:                                     /* switch 2 */
        default:                                    /* switch 4 */
            return;
        case 3:                                     /* switch 2 */
            if (((u32) lbl_80385DD0 != 0) && !(*(*(u8 **)lbl_80385DD0 + ((arg1 * 8) + 6)) & (s16) lbl_80385E2C)) {
                fn_80073D24(lbl_80385DCC, 0U, farg0, farg1, farg2, farg3);
                return;
            }
            break;
        }
        break;
    case 2:                                         /* switch 1 */
        switch ((s32) arg1) {                       /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            temp_r5 = ((u32) lbl_80385DE4 >> 0xBU) & 7;
            fn_80160D18(1, temp_r5 ^ 0x80000000, temp_r5);
            fn_8007017C(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
            fn_8006EB8C((u32) lbl_8022A4C0, *(lbl_8022A4C0 + (((lbl_80385194 - 1) * 4) & 0xC)));
            return;
        default:                                    /* switch 3 */
            fn_8007017C(lbl_80385DCC, arg1, 0U, -(((*( f32 *)(u8 *)&(lbl_80387EE4)) * (f32) (lbl_80385AE8 & 1)) - (*( f32 *)(u8 *)&(lbl_80387EF0))));
            return;
        case 23:                                    /* switch 3 */
            temp_f27 = (*( f32 *)(u8 *)&(lbl_80387EE4));
            temp_f26 = fn_80070A88((u8 *)0x31E, (s32) lbl_8021D1B0) * -((temp_f27 * (f32) (lbl_80385AE8 & 1)) - (*( f32 *)(u8 *)&(lbl_80387EF0)));
            if (temp_f26 > temp_f27) {
                var_r31 = 0;
                temp_f28 = (*( f32 *)(u8 *)&(lbl_80387EF4));
                temp_f29 = (*( f32 *)(u8 *)&(lbl_80387E44));
                var_r30 = 0;
                temp_f30 = (*( f32 *)(u8 *)&(lbl_80387DE8));
                temp_f31 = (*( f32 *)(u8 *)&(lbl_80387DEC));
                do {
                    var_f25 = temp_f29 * (fn_8015F068(((s32) lbl_80385DE4 >> 4) + var_r30) - temp_f28);
                    if (var_f25 > temp_f30) {
                        var_f25 = temp_f30;
                    }
                    if (var_f25 < temp_f31) {
                        var_f25 = temp_f31;
                    }
                    if ((var_f25 * temp_f26) > temp_f27) {
                        fn_8016106C(var_r31 + 0x31E, 3);
                        fn_80016D70(var_r31 + 0x31E, (s32) lbl_8021D1B0);
                    }
                    var_r31 += 1;
                    var_r30 += 0x5555;
                } while (var_r31 < 3);
                if ((temp_f26 * (f32) fn_80015AFC(2) * (*( f32 *)(u8 *)&(lbl_80387EF8))) > (*( f32 *)(u8 *)&(lbl_80387EE4))) {
                    fn_8016106C(0x321, 3);
                    fn_80016D70(0x321, (s32) lbl_8021D1B0);
                    return;
                }
            }
            break;
        }
        break;
    case 3:                                         /* switch 1 */
        switch (arg1) {                             /* switch 4 */
        case 13:                                    /* switch 4 */
            fn_8006E2A8(arg1, 0U, 3U, farg0, farg1, farg2);
            return;
        case 14:                                    /* switch 4 */
            fn_8006E2A8(arg1, 3U, 3U, farg0, farg1, farg2);
            return;
        case 15:                                    /* switch 4 */
            fn_8006E2A8(arg1, 6U, 1U, farg0, farg1, farg2);
            return;
        case 6:                                     /* switch 4 */
        case 7:                                     /* switch 4 */
        case 8:                                     /* switch 4 */
        case 9:                                     /* switch 4 */
            fn_8006E57C(arg1, 0U, -1U, -1U, 1U, 0U, (*( f32 *)(u8 *)&(lbl_80387DFC)));
            return;
        case 46:                                    /* switch 4 */
        case 47:                                    /* switch 4 */
        case 48:                                    /* switch 4 */
        case 49:                                    /* switch 4 */
            temp_r0 = arg1 - 0x2E;
            temp_r6 = (temp_r0 * 4) & 0xC;
            fn_8006E57C(arg1, (temp_r0 >> 1U) & 1, (u32) *(lbl_8022A4B0 + temp_r6), (u32) M2C_FIELD((lbl_8022A4B0 + temp_r6), s16 *, 2), 0U, 1U, (*( f32 *)(u8 *)&(lbl_80387DFC)));
            return;
        case 16:                                    /* switch 4 */
            sp10 = 0;
            sp14 = 0;
            sp12 = (s16) ((s32) -(s32) lbl_80385DE4 >> 2);
            fn_800139B8((s32) lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) &lbl_802BD140[6], (s32) &sp10, 4, 0);
            lbl_80385E40 = (u32) fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
            return;
        case 17:                                    /* switch 4 */
            sp10 = 0;
            sp14 = 0;
            sp12 = (s16) lbl_80385DE4;
            fn_800139B8((s32) lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) &lbl_802BD140[6], (s32) &sp10, 4, 0);
            lbl_80385E40 = (u32) fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
            return;
        case 18:                                    /* switch 4 */
            sp10 = 0;
            sp14 = 0;
            sp12 = (s16) ((s32) -(s32) lbl_80385DE4 >> 2);
            fn_800139B8((s32) lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) &lbl_802BD140[6], (s32) &sp10, 4, 0);
            lbl_80385E40 = (u32) fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
            return;
        case 19:                                    /* switch 4 */
            sp10 = 0;
            sp14 = 0;
            sp12 = (s16) ((s32) lbl_80385DE4 >> 3);
            fn_800139B8((s32) lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) &lbl_802BD140[6], (s32) &sp10, 4, 0);
            lbl_80385E40 = (u32) fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
            return;
        case 20:                                    /* switch 4 */
            sp10 = 0;
            temp_r3 = (s32) lbl_80385DE4 >> 3;
            sp12 = (s16) temp_r3;
            sp14 = (s16) ((*( f32 *)(u8 *)&(lbl_80387EFC)) * fn_8015F068(temp_r3));
            fn_800139B8((s32) lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) &lbl_802BD140[6], (s32) &sp10, 4, 0);
            lbl_80385E40 = (u32) fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
            return;
        case 21:                                    /* switch 4 */
            sp10 = 0;
            sp12 = (s16) ((s32) lbl_80385DE4 >> 2);
            sp14 = 0;
            sp18 = (*( f32 *)(u8 *)&(lbl_80387DEC));
            temp_f1 = (*( f32 *)(u8 *)&(lbl_80387F00)) * fn_8015F068((s32) lbl_80385DE4 >> 3);
            sp20 = (*( f32 *)(u8 *)&(lbl_80387DEC));
            sp1C = temp_f1;
            fn_800139B8((s32) lbl_802BD140, (s32) &sp10, 4, (s32) &sp18);
            fn_800139B8((s32) &lbl_802BD140[6], (s32) &sp10, 4, (s32) &sp18);
            lbl_80385E40 = (u32) fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
            return;
        case 22:                                    /* switch 4 */
            temp_f0 = (*( f32 *)(u8 *)&(lbl_80387F04)) * fn_8015F068((s32) lbl_80385DE4 >> 7);
            sp12 = 0x4000;
            sp14 = (s16) ((s32) lbl_80385DE4 >> 4);
            sp10 = (s16) temp_f0;
            fn_800139B8((s32) lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) &lbl_802BD140[6], (s32) &sp10, 4, 0);
            lbl_80385E40 = (u32) fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
            return;
        case 23:                                    /* switch 4 */
        case 24:                                    /* switch 4 */
            sp10 = 0;
            sp14 = 0;
            sp12 = -(s16) lbl_80385DE4;
            fn_800139B8((s32) lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) &lbl_802BD140[6], (s32) &sp10, 4, 0);
            lbl_80385E40 = (u32) fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
            break;
        }
        break;
    }
}
