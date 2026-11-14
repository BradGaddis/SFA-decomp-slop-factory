#include "types.h"

M2C_UNK fn_80015A30(M2C_UNK *, s32);                /* extern */
M2C_UNK fn_8015D214(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022A498;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern void *lbl_80385190;
extern volatile u32 lbl_80385DCC;
extern s32 *lbl_80385DD0;
extern u32 lbl_80385DE4;
extern u32 (*lbl_80385E40)(u32, u32, u32, f32, f32);
extern s16 lbl_80385E6C;
extern s16 lbl_80385E6E;
extern f32 lbl_80385E70;
extern f32 lbl_80385E74;
extern f32 lbl_80385E78;
extern volatile f32 lbl_80387DE8;
extern f32 lbl_80387DEC;
extern f32 lbl_80387E0C;
extern volatile f32 lbl_80387E80;
extern volatile f32 lbl_80387EE4;

extern M2C_UNK fn_8006DFFC;
void fn_8006CC60(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_UNK spE0;
    M2C_UNK spA0;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    M2C_UNK sp60;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    M2C_UNK sp20;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 temp_r0;
    s16 temp_r0_2;
    s32 temp_r4;
    s32 temp_r4_2;
    void *temp_r31_2;
    void *temp_r31;

    u32 saved_reg_lr;
    u32 saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    if (M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4)) M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -4) = (s32) saved_reg_r31;
    switch ((s32) arg0) {                           /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        if ((s32) arg1 != 7) {
            if ((s32) arg1 < 7) {
                if ((s32) arg1 < 5) {
                    return;
                }
                if ((s32 *) lbl_80385DD0 != NULL) {
                    temp_r4 = *lbl_80385DD0;
                    temp_r31 = (void *) (temp_r4 + (arg1 * 8));
                    fn_80015A30(&sp20, temp_r4);
                    sp50 = M2C_FIELD(&lbl_8022A498, f32 *, 0xC);
                    sp54 = M2C_FIELD(&lbl_8022A498, f32 *, 0x10);
                    sp58 = M2C_FIELD(&lbl_8022A498, f32 *, 0x14);
                    temp_r0 = M2C_FIELD(temp_r31, s16 *, 4);
                    switch (temp_r0) {              /* switch 3; irregular */
                    case 0:                         /* switch 3 */
                        sp50 = (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A498, f32 *, 0xC);
                        sp58 = (M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A498, f32 *, 0x14);
                        break;
                    case 1:                         /* switch 3 */
                        sp50 = (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A498, f32 *, 0xC);
                        sp54 = (M2C_FIELD(lbl_80385190, f32 *, 4) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A498, f32 *, 0x10);
                        sp58 = (M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A498, f32 *, 0x14);
                        break;
                    }
                    fn_8015D214(&sp20);
                    fn_801621B0((s32) M2C_FIELD(temp_r31, s16 *, 0), (s32) (u32) (u64) fn_8016106C((u32) M2C_FIELD(temp_r31, s16 *, 0), 3U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)));
                    if (!(M2C_FIELD(temp_r31, s16 *, 6) & 0x10)) {
                        fn_80177604();
                        fn_801775E4();
                        return;
                    }
                }
            }
        } else {
            fn_80160D18(1U, (f32) (((u32) (void *) lbl_80385DE4 >> 0xDU) & 3) * lbl_80387E80, (f32) ((s32) (((u32) lbl_80385DE4 >> 0xDU) & 0xF) >> 2) * lbl_80387E80);
            if ((s32 *) lbl_80385DD0 != NULL) {
                temp_r4_2 = *lbl_80385DD0;
                temp_r31_2 = (void *) (temp_r4_2 + (arg1 * 8));
                fn_80015A30(&sp60, temp_r4_2);
                sp90 = M2C_FIELD(&lbl_8022A498, f32 *, 0);
                sp94 = M2C_FIELD(&lbl_8022A498, f32 *, 4);
                sp98 = M2C_FIELD(&lbl_8022A498, f32 *, 8);
                temp_r0_2 = M2C_FIELD(temp_r31_2, s16 *, 4);
                switch (temp_r0_2) {                /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    sp90 = (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A498, f32 *, 0);
                    sp98 = (M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A498, f32 *, 8);
                    break;
                case 1:                             /* switch 2 */
                    sp90 = (M2C_FIELD(lbl_80385190, f32 *, 0) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A498, f32 *, 0);
                    sp94 = (M2C_FIELD(lbl_80385190, f32 *, 4) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A498, f32 *, 4);
                    sp98 = (M2C_FIELD(lbl_80385190, f32 *, 8) * lbl_80387DE8) + M2C_FIELD(&lbl_8022A498, f32 *, 8);
                    break;
                }
                fn_8015D214(&sp60);
                fn_801621B0((s32) M2C_FIELD(temp_r31_2, s16 *, 0), (s32) (u32) (u64) fn_8016106C((u32) M2C_FIELD(temp_r31_2, s16 *, 0), 3U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)));
                if (!(M2C_FIELD(temp_r31_2, s16 *, 6) & 0x10)) {
                    fn_80177604();
                    fn_801775E4();
                    return;
                }
            } else {
            case 13:                                /* switch 4 */
            case 11:                                /* switch 5 */
            case 8:                                 /* switch 5 */
                return;
            }
        }
        break;
    case 2:                                         /* switch 1 */
        switch ((s32) arg1) {                       /* switch 4; irregular */
        case 7:                                     /* switch 4 */
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= 3U) {
                fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
                return;
            }
            break;
        default:                                    /* switch 4 */
            fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
            sp10 = 0;
            sp12 = -0x8000;
            sp14 = 0;
            fn_80014E84((u32) &spA0, (u32) &sp10, 0U, 0U);
            fn_8007017C(lbl_80385DCC, arg1, (u32) &spA0, lbl_80387DE8);
            return;
        }
        break;
    case 3:                                         /* switch 1 */
        switch ((s32) arg1) {                       /* switch 5; irregular */
        case 12:                                    /* switch 5 */
            fn_8006E888(arg1, 0x415U, 0x416U, 1U);
            return;
        case 7:                                     /* switch 5 */
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, farg1);
            sp10 = 0;
            sp12 = -0x8000;
            sp14 = 0;
            fn_800139B8((u32) &spE0, (u32) &sp10, 0U, 0U);
            fn_8006F414(lbl_80385DCC, arg1, (u32) &spE0, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
            return;
        default:                                    /* switch 5 */
            temp_f2 = __fres(lbl_80387E0C);
            *((s32 *) &lbl_80385E74) = lbl_80387DEC;
            lbl_80385E78 = lbl_80387DEC;
            temp_f2_2 = (f32) lbl_80385DE4 * temp_f2;
            lbl_80385E70 = lbl_80387EE4;
            lbl_80385E6E = 0;
            lbl_80385E40 = (unsigned int (*)(unsigned int, unsigned int, unsigned int, float, float)) (fn_8006DFFC);
            lbl_80385E6C = (s16) temp_f2_2;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, temp_f2_2);
            break;
        }
        break;
    }
}
