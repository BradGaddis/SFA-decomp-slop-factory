#include "types.h"

extern M2C_UNK fn_8008D454();                         /* extern */
extern void *lbl_80385190;
extern u32 lbl_80385DCC;
extern s32 *lbl_80385DD0;
extern s32 lbl_80385DE4;
extern s16 lbl_80385E2C;
extern extern u32();
extern s16 lbl_80385E6C;
extern s16 lbl_80385E6E;
extern f32 lbl_80385E70;
extern f32 lbl_80385E74;
extern f32 lbl_80385E78;
extern const f32 lbl_80387DE8;
extern f32 lbl_80387DEC;
extern const f32 lbl_80387E08;
extern f32 lbl_80387E58;
extern const f32 lbl_80387E84;
extern f32 lbl_80387E88;
extern const f32 lbl_80387E8C;
extern const f32 lbl_80387E90;
extern const f32 lbl_80387E94;
extern f32 lbl_80387E98;
extern f32 lbl_80387E9C;
extern const f32 lbl_80387EA0;
extern const f32 lbl_80387EA4;
extern f32 lbl_80387EA8;
extern const f32 lbl_80387EAC;
extern const f32 lbl_80387EB0;
extern const f32 lbl_80387EB4;
extern f32 lbl_80387EB8;
extern f32 lbl_80387EBC;
extern f32 lbl_80387EC0;
extern const f32 lbl_80387EC4;
extern const f32 lbl_80387EC8;
extern const f32 lbl_80387ECC;
extern const f32 lbl_80387ED0;

void fn_80069E38(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    M2C_UNK sp10;
    s16 sp8;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r5;

    switch ((s32) arg0) {                           /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        switch ((s32) arg1) {                       /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            if ((s32 *) lbl_80385DD0 != NULL) {
                temp_r30 = *lbl_80385DD0;
                temp_r31 = arg1 * 8;
                fn_8008D454(&sp8);
                sp8 += 0x8000;
                fn_800139B8((s32) &sp10, (s32) &sp8, 0, 0);
                sp34 = -((lbl_80387E58 * sp28) - M2C_FIELD(lbl_80385190, f32 *, 0));
                sp38 = -((lbl_80387E58 * sp2C) - M2C_FIELD(lbl_80385190, f32 *, 4));
                sp3C = -((lbl_80387E58 * sp30) - M2C_FIELD(lbl_80385190, f32 *, 8));
                fn_8016106C((s32) *(temp_r30 + temp_r31), 3);
                fn_80016E6C((s32) *(temp_r30 + temp_r31), (s32) &sp10);
                return;
            }
        default:                                    /* switch 3 */
            return;
        case 5:                                     /* switch 2 */
            if ((s32 *) lbl_80385DD0 != NULL) {
                if (!(*(*lbl_80385DD0 + ((arg1 * 8) + 6)) & lbl_80385E2C)) {
                    fn_80073D24(lbl_80385DCC, 0U, farg0, farg1, farg2, farg3, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                    return;
                }
            }
            break;
        case 6:                                     /* switch 2 */
            if ((s32 *) lbl_80385DD0 != NULL) {
                if (!(*(*lbl_80385DD0 + ((arg1 * 8) + 6)) & lbl_80385E2C)) {
                    fn_80073D24(lbl_80385DCC, 1U, farg0, farg1, farg2, farg3, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                    return;
                }
            }
            break;
        }
        break;
    case 2:                                         /* switch 1 */
        if ((s32) arg1 < 0x22) {
            if ((s32) arg1 < 0x1E) {
                return;
            }
            temp_r5 = ((u32) lbl_80385DE4 >> 0xBU) & 7;
            fn_80160D18(1, temp_r5 ^ 0x80000000, temp_r5);
            fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
            return;
        }
        break;
    case 3:                                         /* switch 1 */
        switch (arg1) {                             /* switch 3 */
        case 0xF:                                   /* switch 3 */
            fn_8006E2A8(arg1, 0xAU, 3U, farg0, farg1, farg2);
            return;
        case 0x10:                                  /* switch 3 */
            fn_8006E2A8(arg1, 0xEU, 1U, farg0, farg1, farg2);
            return;
        case 0x11:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1599U, 0x1594U, 0x1595U, lbl_80387E84, lbl_80387E88, lbl_80387E8C, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x12:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0U, 0x155FU, 0x1560U, lbl_80387E90, lbl_80387DEC, lbl_80387DEC, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x13:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1563U, 0x1561U, 0x1562U, lbl_80387E94, lbl_80387E98, lbl_80387E8C, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x14:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1566U, 0x1564U, 0x1565U, lbl_80387E9C, lbl_80387EA0, lbl_80387E8C, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x15:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1569U, 0x1567U, 0x1568U, lbl_80387E08, lbl_80387EA4, lbl_80387E8C, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x16:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0U, 0x14F7U, 0x14F8U, lbl_80387E84, lbl_80387DEC, lbl_80387DEC, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x17:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x14C7U, 0x14C5U, 0x14C6U, lbl_80387EA8, lbl_80387EAC, lbl_80387E8C, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x18:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x14CAU, 0x14C8U, 0x14C9U, lbl_80387EB0, lbl_80387EB4, lbl_80387E8C, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x19:                                  /* switch 3 */
            temp_f2 = __fres(lbl_80387E9C);
            lbl_80385E74 = lbl_80387EB8;
            lbl_80385E78 = lbl_80387EB8;
            temp_f2_2 = (f32) lbl_80385DE4 * temp_f2;
            lbl_80385E70 = lbl_80387DEC;
            lbl_80385E6E = 0;
            lbl_80385E40 = fn_8006DFFC;
            lbl_80385E6C = (s16) temp_f2_2;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, temp_f2_2);
            return;
        case 0x1A:                                  /* switch 3 */
            temp_f2_3 = __fres(lbl_80387EBC);
            lbl_80385E74 = lbl_80387EC0;
            lbl_80385E78 = lbl_80387EC0;
            temp_f2_4 = (f32) lbl_80385DE4 * temp_f2_3;
            lbl_80385E70 = lbl_80387DEC;
            lbl_80385E6E = 0;
            lbl_80385E40 = fn_8006DFFC;
            lbl_80385E6C = (s16) temp_f2_4;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, temp_f2_4);
            return;
        case 0x1B:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1570U, 0x156DU, 0x156EU, lbl_80387E08, lbl_80387EC4, lbl_80387EC8, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x1C:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1574U, 0x1571U, 0x1572U, lbl_80387E9C, lbl_80387E98, lbl_80387EC8, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x1D:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1578U, 0x1575U, 0x1576U, lbl_80387E9C, lbl_80387EB4, lbl_80387EC8, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x1E:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x157CU, 0x1579U, 0x157AU, lbl_80387E84, lbl_80387E88, lbl_80387EC8, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x1F:                                  /* switch 3 */
        case 0x20:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1581U, 0x157DU, 0x157EU, lbl_80387E9C, lbl_80387DEC, lbl_80387DEC, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x22:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0U, 0x1523U, 0x1524U, lbl_80387E9C, lbl_80387ECC, lbl_80387E8C, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x21:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0U, 0x150CU, 0x150FU, lbl_80387E9C, lbl_80387ECC, lbl_80387E8C, farg3, M2C_ERROR(/* Read from unset register $f5 */));
            return;
        case 0x33:                                  /* switch 3 */
        case 0x34:                                  /* switch 3 */
        case 0x35:                                  /* switch 3 */
        case 0x36:                                  /* switch 3 */
            temp_f2_5 = __fres(lbl_80387EBC);
            lbl_80385E74 = lbl_80387EB8;
            lbl_80385E78 = lbl_80387EB8;
            temp_f2_6 = (f32) lbl_80385DE4 * temp_f2_5;
            lbl_80385E70 = lbl_80387ED0;
            lbl_80385E6E = 0;
            lbl_80385E40 = fn_8006DFFC;
            lbl_80385E6C = (s16) temp_f2_6;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, temp_f2_6);
            return;
        case 0x26:                                  /* switch 3 */
        case 0x27:                                  /* switch 3 */
            lbl_80385E40 = (u32 (*)(u32, u32, u32, f32, f32)) fn_8006DAF8;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, farg1);
            break;
        }
        break;
    }
}