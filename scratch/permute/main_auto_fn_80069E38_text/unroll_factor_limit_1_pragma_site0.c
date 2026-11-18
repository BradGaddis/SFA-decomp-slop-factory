#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u8 *lbl_80385190;
extern u32 lbl_80385DCC;
extern u8 lbl_80385DD0[];
extern u32 lbl_80385DE4;
extern u16 lbl_80385E2C;
extern u32 lbl_80385E40;
extern u16 lbl_80385E6C;
extern u16 lbl_80385E6E;
extern u32 lbl_80385E70;
extern u32 lbl_80385E74;
extern u32 lbl_80385E78;
extern u32 lbl_80387DE8;
extern u32 lbl_80387DEC;
extern u32 lbl_80387E08;
extern u32 lbl_80387E58;
extern u32 lbl_80387E84;
extern u32 lbl_80387E88;
extern u32 lbl_80387E8C;
extern u32 lbl_80387E90;
extern u32 lbl_80387E94;
extern u32 lbl_80387E98;
extern u32 lbl_80387E9C;
extern u32 lbl_80387EA0;
extern u32 lbl_80387EA4;
extern u32 lbl_80387EA8;
extern u32 lbl_80387EAC;
extern u32 lbl_80387EB0;
extern u32 lbl_80387EB4;
extern u32 lbl_80387EB8;
extern u32 lbl_80387EBC;
extern u32 lbl_80387EC0;
extern u32 lbl_80387EC4;
extern u32 lbl_80387EC8;
extern u32 lbl_80387ECC;
extern u32 lbl_80387ED0;

extern M2C_UNK fn_8008D454();                         /* extern */

void fn_80069E38(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u32 sp30;
extern u32 fn_8006DAF8();
extern u32 fn_8006DFFC();
    u32 sp28;
    u32 sp2C;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    M2C_UNK sp10;
    s16 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f3;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r5;

    switch ((s32) arg0) {                           /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        switch ((s32) arg1) {                       /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            if ((u32) lbl_80385DD0 != 0) {
                temp_r30 = *lbl_80385DD0;
                temp_r31 = arg1 * 8;
                fn_8008D454(&sp8);
                sp8 += 0x8000;
                fn_800139B8((s32) &sp10, (s32) &sp8, 0, 0);
                temp_f3 = (*( f32 *)(u8 *)&(lbl_80387E58));
                sp34 = -((temp_f3 * sp28) - M2C_FIELD(lbl_80385190, f32 *, 0));
                sp38 = -((temp_f3 * sp2C) - M2C_FIELD(lbl_80385190, f32 *, 4));
                sp3C = -((temp_f3 * sp30) - M2C_FIELD(lbl_80385190, f32 *, 8));
                fn_8016106C((s32) *(u32 *)(temp_r30 + temp_r31), 3);
                fn_80016E6C((s32) *(u32 *)(temp_r30 + temp_r31), (s32) &sp10);
                return;
            }
        default:                                    /* switch 3 */
            return;
        case 5:                                     /* switch 2 */
            if (((u32) lbl_80385DD0 != 0) && !(*(*(u8 **)lbl_80385DD0 + ((arg1 * 8) + 6)) & (s16) lbl_80385E2C)) {
                fn_80073D24(lbl_80385DCC, 0U, farg0, farg1, farg2, farg3);
                return;
            }
            break;
        case 6:                                     /* switch 2 */
            if (((u32) lbl_80385DD0 != 0) && !(*(*(u8 **)lbl_80385DD0 + ((arg1 * 8) + 6)) & (s16) lbl_80385E2C)) {
                fn_80073D24(lbl_80385DCC, 1U, farg0, farg1, farg2, farg3);
                return;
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
            fn_8007017C(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)));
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
            fn_8006DBB0(arg1, 0x1599U, 0x1594U, 0x1595U, (*( f32 *)(u8 *)&(lbl_80387E84)), (*( f32 *)(u8 *)&(lbl_80387E88)), (*( f32 *)(u8 *)&(lbl_80387E8C)), farg3);
            return;
        case 0x12:                                  /* switch 3 */
            temp_f2 = (*( f32 *)(u8 *)&(lbl_80387DEC));
            fn_8006DBB0(arg1, 0U, 0x155FU, 0x1560U, (*( f32 *)(u8 *)&(lbl_80387E90)), temp_f2, temp_f2, farg3);
            return;
        case 0x13:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1563U, 0x1561U, 0x1562U, (*( f32 *)(u8 *)&(lbl_80387E94)), (*( f32 *)(u8 *)&(lbl_80387E98)), (*( f32 *)(u8 *)&(lbl_80387E8C)), farg3);
            return;
        case 0x14:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1566U, 0x1564U, 0x1565U, (*( f32 *)(u8 *)&(lbl_80387E9C)), (*( f32 *)(u8 *)&(lbl_80387EA0)), (*( f32 *)(u8 *)&(lbl_80387E8C)), farg3);
            return;
        case 0x15:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1569U, 0x1567U, 0x1568U, (*( f32 *)(u8 *)&(lbl_80387E08)), (*( f32 *)(u8 *)&(lbl_80387EA4)), (*( f32 *)(u8 *)&(lbl_80387E8C)), farg3);
            return;
        case 0x16:                                  /* switch 3 */
            temp_f2_2 = (*( f32 *)(u8 *)&(lbl_80387DEC));
            fn_8006DBB0(arg1, 0U, 0x14F7U, 0x14F8U, (*( f32 *)(u8 *)&(lbl_80387E84)), temp_f2_2, temp_f2_2, farg3);
            return;
        case 0x17:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x14C7U, 0x14C5U, 0x14C6U, (*( f32 *)(u8 *)&(lbl_80387EA8)), (*( f32 *)(u8 *)&(lbl_80387EAC)), (*( f32 *)(u8 *)&(lbl_80387E8C)), farg3);
            return;
        case 0x18:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x14CAU, 0x14C8U, 0x14C9U, (*( f32 *)(u8 *)&(lbl_80387EB0)), (*( f32 *)(u8 *)&(lbl_80387EB4)), (*( f32 *)(u8 *)&(lbl_80387E8C)), farg3);
            return;
        case 0x19:                                  /* switch 3 */
            temp_f1 = (*( f32 *)(u8 *)&(lbl_80387EB8));
            temp_f2_3 = __fres((*( f32 *)(u8 *)&(lbl_80387E9C)));
            *((s32 *) &lbl_80385E74) = temp_f1;
            lbl_80385E78 = temp_f1;
            temp_f2_4 = (f32) lbl_80385DE4 * temp_f2_3;
            lbl_80385E70 = (*( f32 *)(u8 *)&(lbl_80387DEC));
            lbl_80385E6E = 0;
            lbl_80385E40 = (u32) fn_8006DFFC;
            lbl_80385E6C = (u16) (s32) temp_f2_4;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)), temp_f2_4);
            return;
        case 0x1A:                                  /* switch 3 */
            temp_f1_2 = (*( f32 *)(u8 *)&(lbl_80387EC0));
            temp_f2_5 = __fres((*( f32 *)(u8 *)&(lbl_80387EBC)));
            *((s32 *) &lbl_80385E74) = temp_f1_2;
            lbl_80385E78 = temp_f1_2;
            temp_f2_6 = (f32) lbl_80385DE4 * temp_f2_5;
            lbl_80385E70 = (*( f32 *)(u8 *)&(lbl_80387DEC));
            lbl_80385E6E = 0;
            lbl_80385E40 = (u32) fn_8006DFFC;
            lbl_80385E6C = (u16) (s32) temp_f2_6;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)), temp_f2_6);
            return;
        case 0x1B:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1570U, 0x156DU, 0x156EU, (*( f32 *)(u8 *)&(lbl_80387E08)), (*( f32 *)(u8 *)&(lbl_80387EC4)), (*( f32 *)(u8 *)&(lbl_80387EC8)), farg3);
            return;
        case 0x1C:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1574U, 0x1571U, 0x1572U, (*( f32 *)(u8 *)&(lbl_80387E9C)), (*( f32 *)(u8 *)&(lbl_80387E98)), (*( f32 *)(u8 *)&(lbl_80387EC8)), farg3);
            return;
        case 0x1D:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x1578U, 0x1575U, 0x1576U, (*( f32 *)(u8 *)&(lbl_80387E9C)), (*( f32 *)(u8 *)&(lbl_80387EB4)), (*( f32 *)(u8 *)&(lbl_80387EC8)), farg3);
            return;
        case 0x1E:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0x157CU, 0x1579U, 0x157AU, (*( f32 *)(u8 *)&(lbl_80387E84)), (*( f32 *)(u8 *)&(lbl_80387E88)), (*( f32 *)(u8 *)&(lbl_80387EC8)), farg3);
            return;
        case 0x1F:                                  /* switch 3 */
        case 0x20:                                  /* switch 3 */
            temp_f2_7 = (*( f32 *)(u8 *)&(lbl_80387DEC));
            fn_8006DBB0(arg1, 0x1581U, 0x157DU, 0x157EU, (*( f32 *)(u8 *)&(lbl_80387E9C)), temp_f2_7, temp_f2_7, farg3);
            return;
        case 0x22:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0U, 0x1523U, 0x1524U, (*( f32 *)(u8 *)&(lbl_80387E9C)), (*( f32 *)(u8 *)&(lbl_80387ECC)), (*( f32 *)(u8 *)&(lbl_80387E8C)), farg3);
            return;
        case 0x21:                                  /* switch 3 */
            fn_8006DBB0(arg1, 0U, 0x150CU, 0x150FU, (*( f32 *)(u8 *)&(lbl_80387E9C)), (*( f32 *)(u8 *)&(lbl_80387ECC)), (*( f32 *)(u8 *)&(lbl_80387E8C)), farg3);
            return;
        case 0x33:                                  /* switch 3 */
        case 0x34:                                  /* switch 3 */
        case 0x35:                                  /* switch 3 */
        case 0x36:                                  /* switch 3 */
            temp_f1_3 = (*( f32 *)(u8 *)&(lbl_80387EB8));
            temp_f2_8 = __fres((*( f32 *)(u8 *)&(lbl_80387EBC)));
            lbl_80385E74 = temp_f1_3;
            lbl_80385E78 = temp_f1_3;
            temp_f2_9 = (f32) lbl_80385DE4 * temp_f2_8;
            lbl_80385E70 = (*( f32 *)(u8 *)&(lbl_80387ED0));
            lbl_80385E6E = 0;
            lbl_80385E40 = (u32) fn_8006DFFC;
            lbl_80385E6C = (u16) (s32) temp_f2_9;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)), temp_f2_9);
            return;
        case 0x26:                                  /* switch 3 */
        case 0x27:                                  /* switch 3 */
            lbl_80385E40 = (u32) fn_8006DAF8;
            fn_8006F414(lbl_80385DCC, arg1, 0U, (*( f32 *)(u8 *)&(lbl_80387DE8)), farg1);
            break;
        }
        break;
    }
}
