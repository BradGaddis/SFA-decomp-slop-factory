#include "types.h"

extern M2C_UNK fn_8008D454();                         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021D1B0;
__declspec(section ".data") extern M2C_UNK lbl_8022A4B0;
__declspec(section ".data") extern M2C_UNK lbl_8022A4C0;
__declspec(section ".data") extern M2C_UNK lbl_802BD140;
extern void *lbl_80385190;
extern s32 lbl_80385194;
extern s32 lbl_80385AE8;
extern u32 lbl_80385DCC;
extern s32 *lbl_80385DD0;
extern s32 lbl_80385DE4;
extern s16 lbl_80385E2C;
extern extern u32();
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387DFC;
extern const f32 lbl_80387E44;
extern const f32 lbl_80387E58;
extern f32 lbl_80387EE4;
extern const f32 lbl_80387EF0;
extern const f32 lbl_80387EF4;
extern f32 lbl_80387EF8;
extern f32 lbl_80387EFC;
extern f32 lbl_80387F00;
extern const f32 lbl_80387F04;

void fn_8006C058(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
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
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r31_2;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r6;
    u32 temp_r0;
    s32 phi_r30;
    f32 phi_f25;
    f32 phi_f25_2;
    s32 phi_r31;

    switch ((s32) arg0) {                           /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        switch ((s32) arg1) {                       /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            if ((s32 *) lbl_80385DD0 != NULL) {
                temp_r30 = *lbl_80385DD0;
                temp_r31 = arg1 * 8;
                fn_8008D454(&sp8);
                sp8 += 0x8000;
                fn_800139B8((s32) &sp24, (s32) &sp8, 0, 0);
                sp48 = -((lbl_80387E58 * sp3C) - M2C_FIELD(lbl_80385190, f32 *, 0));
                sp4C = -((lbl_80387E58 * sp40) - M2C_FIELD(lbl_80385190, f32 *, 4));
                sp50 = -((lbl_80387E58 * sp44) - M2C_FIELD(lbl_80385190, f32 *, 8));
                fn_8016106C((s32) *(temp_r30 + temp_r31), 3);
                fn_80016E6C((s32) *(temp_r30 + temp_r31), (s32) &sp24);
                return;
            }
        case 2:                                     /* switch 2 */
        default:                                    /* switch 4 */
            return;
        case 3:                                     /* switch 2 */
            if (((s32 *) lbl_80385DD0 != NULL) && !(*(*lbl_80385DD0 + ((arg1 * 8) + 6)) & lbl_80385E2C)) {
                fn_80073D24(lbl_80385DCC, 0U, farg0, farg1, farg2, farg3, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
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
            fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
            fn_8006EB8C((u32) &lbl_8022A4C0, *((u8 *)&lbl_8022A4C0 + (((lbl_80385194 - 1) * 4) & 0xC)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            return;
        default:                                    /* switch 3 */
            fn_8007017C(lbl_80385DCC, arg1, 0U, -((lbl_80387EE4 * (f32) (lbl_80385AE8 & 1)) - lbl_80387EF0));
            return;
        case 23:                                    /* switch 3 */
            temp_f27 = lbl_80387EE4;
            temp_f26 = fn_80070A88((void *)0x31E, (s32) &lbl_8021D1B0, M2C_ERROR(/* Read from unset register $r5 */)) * -((temp_f27 * (f32) (lbl_80385AE8 & 1)) - lbl_80387EF0);
            if (temp_f26 > temp_f27) {
                temp_f28 = lbl_80387EF4;
                temp_f29 = lbl_80387E44;
                temp_f30 = lbl_80387DE8;
                temp_f31 = lbl_80387DEC;
                phi_r30 = 0;
                phi_r31 = 0;
                do {
                    temp_f25 = temp_f29 * (fn_8015F068(((s32) lbl_80385DE4 >> 4) + phi_r30) - temp_f28);
                    phi_f25 = temp_f25;
                    phi_f25_2 = temp_f25;
                    if (temp_f25 > temp_f30) {
                        phi_f25 = temp_f30;
                        phi_f25_2 = temp_f30;
                    }
                    if (phi_f25 < temp_f31) {
                        phi_f25_2 = temp_f31;
                    }
                    if ((phi_f25_2 * temp_f26) > temp_f27) {
                        fn_8016106C(phi_r31 + 0x31E, 3);
                        fn_80016D70(phi_r31 + 0x31E, (s32) &lbl_8021D1B0, M2C_ERROR(/* Read from unset register $r5 */));
                    }
                    temp_r31_2 = phi_r31 + 1;
                    phi_r30 += 0x5555;
                    phi_r31 = temp_r31_2;
                } while (temp_r31_2 < 3);
                if ((temp_f26 * (f32) fn_80015AFC(2) * lbl_80387EF8) > lbl_80387EE4) {
                    fn_8016106C(0x321, 3);
                    fn_80016D70(0x321, (s32) &lbl_8021D1B0, M2C_ERROR(/* Read from unset register $r5 */));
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
            fn_8006E57C(arg1, 0U, -1U, -1U, 1U, 0U, lbl_80387DFC);
            return;
        case 46:                                    /* switch 4 */
        case 47:                                    /* switch 4 */
        case 48:                                    /* switch 4 */
        case 49:                                    /* switch 4 */
            temp_r0 = arg1 - 0x2E;
            temp_r6 = (temp_r0 * 4) & 0xC;
            fn_8006E57C(arg1, (temp_r0 >> 1U) & 1, (u32) *((u8 *)&lbl_8022A4B0 + temp_r6), (u32) M2C_FIELD(((u8 *)&lbl_8022A4B0 + temp_r6), s16 *, 2), 0U, 1U, lbl_80387DFC);
            return;
        case 16:                                    /* switch 4 */
            sp10 = 0;
            sp14 = 0;
            sp12 = (s16) ((s32) -lbl_80385DE4 >> 2);
            fn_800139B8((s32) &lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) ((u8 *)&lbl_802BD140 + 0x30), (s32) &sp10, 4, 0);
            lbl_80385E40 = fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
            return;
        case 17:                                    /* switch 4 */
            sp10 = 0;
            sp14 = 0;
            sp12 = (s16) lbl_80385DE4;
            fn_800139B8((s32) &lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) ((u8 *)&lbl_802BD140 + 0x30), (s32) &sp10, 4, 0);
            lbl_80385E40 = fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
            return;
        case 18:                                    /* switch 4 */
            sp10 = 0;
            sp14 = 0;
            sp12 = (s16) ((s32) -lbl_80385DE4 >> 2);
            fn_800139B8((s32) &lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) ((u8 *)&lbl_802BD140 + 0x30), (s32) &sp10, 4, 0);
            lbl_80385E40 = fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
            return;
        case 19:                                    /* switch 4 */
            sp10 = 0;
            sp14 = 0;
            sp12 = (s16) ((s32) lbl_80385DE4 >> 3);
            fn_800139B8((s32) &lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) ((u8 *)&lbl_802BD140 + 0x30), (s32) &sp10, 4, 0);
            lbl_80385E40 = fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
            return;
        case 20:                                    /* switch 4 */
            sp10 = 0;
            temp_r3 = (s32) lbl_80385DE4 >> 3;
            sp12 = (s16) temp_r3;
            sp14 = (s16) (lbl_80387EFC * fn_8015F068(temp_r3));
            fn_800139B8((s32) &lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) ((u8 *)&lbl_802BD140 + 0x30), (s32) &sp10, 4, 0);
            lbl_80385E40 = fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
            return;
        case 21:                                    /* switch 4 */
            sp10 = 0;
            sp12 = (s16) ((s32) lbl_80385DE4 >> 2);
            sp14 = 0;
            sp18 = lbl_80387DEC;
            temp_f1 = lbl_80387F00 * fn_8015F068((s32) lbl_80385DE4 >> 3);
            sp20 = lbl_80387DEC;
            sp1C = temp_f1;
            fn_800139B8((s32) &lbl_802BD140, (s32) &sp10, 4, (s32) &sp18);
            fn_800139B8((s32) ((u8 *)&lbl_802BD140 + 0x30), (s32) &sp10, 4, (s32) &sp18);
            lbl_80385E40 = fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
            return;
        case 22:                                    /* switch 4 */
            temp_f0 = lbl_80387F04 * fn_8015F068((s32) lbl_80385DE4 >> 7);
            sp12 = 0x4000;
            sp14 = (s16) ((s32) lbl_80385DE4 >> 4);
            sp10 = (s16) temp_f0;
            fn_800139B8((s32) &lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) ((u8 *)&lbl_802BD140 + 0x30), (s32) &sp10, 4, 0);
            lbl_80385E40 = fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
            return;
        case 23:                                    /* switch 4 */
        case 24:                                    /* switch 4 */
            sp10 = 0;
            sp14 = 0;
            sp12 = (s16) -lbl_80385DE4;
            fn_800139B8((s32) &lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) ((u8 *)&lbl_802BD140 + 0x30), (s32) &sp10, 4, 0);
            lbl_80385E40 = fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
            break;
        }
        break;
    }
}