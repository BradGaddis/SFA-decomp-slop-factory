#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 jumptable_8022A810;
extern u32 sp20;
extern u32 sp2C;
extern u32 sp28;

M2C_UNK fn_80014854(M2C_UNK *, s32);                /* extern */
extern u8 *lbl_80385190;
extern u32 lbl_80385DCC;
extern s32 *lbl_80385DD0;
extern volatile f32 lbl_80385DF4;
extern M2C_UNK lbl_80385DFC;
extern const f32 lbl_80385E04;
extern M2C_UNK lbl_80385E0C;
extern s16 lbl_80385E2C;
extern f32 lbl_80387DE8;
extern f32 lbl_80387DEC;
extern volatile f32 lbl_80387EE4;
extern volatile f32 lbl_80387F10;

void fn_8006C8C4(u32 arg0, u32 arg1) {
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    M2C_UNK sp30;
    f32 sp24;
    M2C_UNK sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f64 temp_f1;
    s16 var_r30;
    s32 temp_r4;
    s32 var_r0;
    u32 temp_ret;
    void *temp_r31;
    void *temp_r5;
    u32 b0;

    switch ((s32) arg0) {                           /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        if ((s32) arg1 < 4) {
            if ((s32) arg1 < 0) {
                return;
            }
            if (lbl_80385DF4 < lbl_80387F10) {
                temp_f31 = lbl_80387DE8 - lbl_80385DF4;
                if ((s32 *) lbl_80385DD0 != NULL) {
                    temp_r4 = *lbl_80385DD0;
                    temp_r31 = (void *)(temp_r4 + (arg1 * 8));
                    fn_80014854(&sp30, temp_r4);
                    if (!(M2C_FIELD(temp_r31, s16 *, 6) & lbl_80385E2C)) {
                        if ((s16) M2C_FIELD(temp_r31, s16 *, 4) != 1) {
                            sp54 = M2C_FIELD(lbl_80385190, f32 *, 0);
                            sp58 = lbl_80387DEC;
                            sp5C = M2C_FIELD(lbl_80385190, f32 *, 8);
                        } else {
                            sp54 = M2C_FIELD(lbl_80385190, f32 *, 0);
                            sp58 = M2C_FIELD(lbl_80385190, f32 *, 4);
                            sp5C = M2C_FIELD(lbl_80385190, f32 *, 8);
                        }
                        var_r30 = M2C_FIELD(temp_r31, s16 *, 0);
loop_27:
                        if (var_r30 <= (s16) M2C_FIELD(temp_r31, s16 *, 2)) {
                            /* add `extern f32 fn_80160E14(s32);` at file scope if retail shows a bare `bl` with no conversion */
                            temp_ret = fn_80160E14((u32) var_r30, -1U, (u32) &sp14);
                            if (temp_ret) {
                                fn_80013454(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                                temp_r5 = lbl_80385190 + 0x2C;
                                sp8 = sp24 - M2C_FIELD(temp_r5, f32 *, 0x24);
                                spC = sp28 - M2C_FIELD(temp_r5, f32 *, 0x28);
                                sp10 = sp2C - M2C_FIELD(temp_r5, f32 *, 0x2C);
                                fn_80013160(&sp8, &sp8, temp_r5);
                                if (sp10 > sp20) {
                                    var_r0 = 0;
                                } else {
                                    temp_f1 = fabs(sp10);
                                    temp_f4 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
                                    temp_f3 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                                    if (((f32) ((f64) temp_f3 * fabs(sp8)) > (f32) (((f64) temp_f4 * temp_f1) + (f64) sp20)) || ((f32) ((f64) temp_f3 * fabs(spC)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f4 * temp_f1)) + (f64) sp20))) {
                                        var_r0 = 0;
                                    } else {
                                        var_r0 = 1;
                                    }
                                }
                                if (var_r0 != 0) {
                                    fn_8016106C((s32) var_r30, 3);
                                    fn_80016D70((s32) var_r30, (s32) &sp30, M2C_ERROR(/* Read from unset register $r5 */));
                                }
                            }
                            if (!(M2C_FIELD(temp_r31, s16 *, 6) & 0x10)) {
                                fn_80177604();
                                fn_801775E4();
                            }
                            var_r30 += 1;
                            goto loop_27;
                        }
                        return;
                    }
                }
            }
        } else {
        default:                                    /* switch 2 */
            return;
        }
        break;
    case 2:                                         /* switch 1 */
        switch (arg1) {                             /* switch 2 */
        case 5:                                     /* switch 2 */
        case 6:                                     /* switch 2 */
        case 7:                                     /* switch 2 */
            if ((s8) M2C_FIELD(&lbl_80385E0C, u8 *, 0) == 0) {
                fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
                return;
            }
            break;
        case 19:                                    /* switch 2 */
        case 20:                                    /* switch 2 */
            if ((s8) M2C_FIELD(&lbl_80385E0C, u8 *, 1) == 0) {
                fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
                return;
            }
            break;
        case 9:                                     /* switch 2 */
        case 17:                                    /* switch 2 */
            if ((s8) M2C_FIELD(&lbl_80385E0C, u8 *, 2) == 0) {
                fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
                return;
            }
            break;
        case 10:                                    /* switch 2 */
            if ((s8) M2C_FIELD(&lbl_80385E0C, u8 *, 0) != 0) {
                fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
                return;
            }
            break;
        case 11:                                    /* switch 2 */
            if (((s8) M2C_FIELD(&lbl_80385E0C, u8 *, 0) != 0) && ((s8) M2C_FIELD(&lbl_80385E0C, u8 *, 3) == 0)) {
                fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
                return;
            }
            break;
        case 8:                                     /* switch 2 */
            fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80385E04);
            return;
        case 0:                                     /* switch 2 */
            if (lbl_80385DF4 > lbl_80387EE4) {
                fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80385DF4);
                return;
            }
            break;
        case 21:                                    /* switch 2 */
            fn_8008AD38((s32) &jumptable_8022A810);
            fn_8007017C(lbl_80385DCC, arg1, 0U, M2C_FIELD(&lbl_80385DFC, f32 *, 0));
            fn_8008ABB4();
            return;
        case 22:                                    /* switch 2 */
            fn_8008AD38((s32) &jumptable_8022A810);
            fn_8007017C(lbl_80385DCC, arg1, 0U, M2C_FIELD(&lbl_80385DFC, f32 *, 4));
            fn_8008ABB4();
            break;
        }
        break;
    }
}
