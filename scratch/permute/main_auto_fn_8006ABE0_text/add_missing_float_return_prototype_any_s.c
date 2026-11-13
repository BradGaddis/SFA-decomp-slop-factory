#include "types.h"

M2C_UNK fn_80014854(M2C_UNK *, s32);                /* extern */
extern u8 *lbl_80385190;
extern u32 lbl_80385DCC;
extern s32 *lbl_80385DD0;
extern volatile u32 lbl_80385DE4;
extern s16 lbl_80385E2C;
extern const f32 lbl_80387DE8;
extern f32 lbl_80387DEC;
extern const f32 lbl_80387DF0;
extern f64 lbl_80387E20;
extern const f32 lbl_80387E7C;
extern f32 lbl_80387E80;
extern const f32 lbl_80387EDC;
extern const f32 lbl_80387EE0;
extern const f32 lbl_80387EE4;
extern f32 lbl_80387EE8;

void fn_8006ABE0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK sp30;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    u16 s0;
    f32 sp24;
    M2C_UNK sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    u32 sp2C;
    f32 temp_f1_3;
    f32 temp_f3;
    f32 temp_f4;
    f64 temp_f1_2;
    s16 var_r30;
    s32 temp_r4;
    s32 var_r0;
    u32 temp_ret;
    void *temp_r31;
    void *temp_r5;
    u32 b0;

    u32 sp20;
    f32 temp_f1;
    u32 sp28;
    switch ((s32) arg0) {                           /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        switch ((s32) arg1) {                       /* switch 2; irregular */
        case 2:                                     /* switch 2 */
            if (((s32 *) lbl_80385DD0 != NULL) && !(M2C_FIELD(M2C_FIELD(lbl_80385DD0, M2C_UNK *, 0) + ((arg1 * 8) + 6), M2C_UNK *, 0) & lbl_80385E2C)) {
                fn_80073D24(lbl_80385DCC, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                return;
            }
            return;
        case 5:                                     /* switch 2 */
            temp_f1 = M2C_FIELD(lbl_80385190, f32 *, 8);
            if ((temp_f1 > lbl_80387EDC) && (temp_f1 < lbl_80387EE0) && ((s32 *) lbl_80385DD0 != NULL)) {
                temp_r4 = *lbl_80385DD0;
                temp_r31 = (void *) (temp_r4 + (arg1 * 8));
                fn_80014854(&sp30, temp_r4);
                if (!(M2C_FIELD(temp_r31, s16 *, 6) & lbl_80385E2C)) {
                    if ((s16) M2C_FIELD(temp_r31, s16 *, 4) != 1) {
                        sp54 = M2C_FIELD(lbl_80385190, f32 *, 0);
                        *((s32 *) &sp58) = lbl_80387DEC;
                        sp5C = M2C_FIELD(lbl_80385190, f32 *, 8);
                    } else {
                        sp54 = M2C_FIELD(lbl_80385190, f32 *, 0);
                        sp58 = M2C_FIELD(lbl_80385190, f32 *, 4);
                        sp5C = M2C_FIELD(lbl_80385190, f32 *, 8);
                    }
                    var_r30 = M2C_FIELD(temp_r31, s16 *, 0);
loop_32:
                    if (var_r30 <= (s16) M2C_FIELD(temp_r31, s16 *, 2)) {
                        /* add `extern f32 fn_80160E14(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        temp_ret = fn_80160E14((u32) var_r30, -1U, (u32) &sp14);
                        if (temp_ret != 0) {
                            fn_80013454(M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                            temp_r5 = lbl_80385190 + 0x2C;
                            sp8 = sp24 - M2C_FIELD(temp_r5, f32 *, 0x24);
                            spC = sp28 - M2C_FIELD(temp_r5, f32 *, 0x28);
                            sp10 = sp2C - M2C_FIELD(temp_r5, f32 *, 0x2C);
                            fn_80013160(sp2C, sp28);
                            if (sp10 > sp20) {
                                var_r0 = 0;
                            } else {
                                temp_f1_2 = fabs(sp10);
                                temp_f4 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
                                temp_f3 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                                if (((f32) ((f64) temp_f3 * fabs(sp8)) > (f32) (((f64) temp_f4 * temp_f1_2) + (f64) sp20)) || ((f32) ((f64) temp_f3 * fabs(spC)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f4 * temp_f1_2)) + (f64) sp20))) {
                                    var_r0 = 0;
                                } else {
                                    var_r0 = 1;
                                }
                            }
                            if (var_r0 != 0) {
                                fn_8016106C((u32) var_r30, 3U, ((s32)0), ((s32)0), ((s32)0));
                                fn_80016D70((u32) var_r30, (u32) &sp30, lbl_80387DE8);
                            }
                        }
                        if (!(M2C_FIELD(temp_r31, s16 *, 6) & 0x10)) {
                            fn_80177604();
                            fn_801775E4();
                        }
                        var_r30 += 1;
                        goto loop_32;
                    }
                    return;
                }
            }
            break;
        }
        break;
    case 2:                                         /* switch 1 */
        switch ((s32) arg1) {                       /* switch 3; irregular */
        case 42:                                    /* switch 3 */
        case 1:                                     /* switch 3 */
            fn_80160D18(1U, (f32) (((u32) lbl_80385DE4 >> 0xBU) & 7) * lbl_80387E7C, (f32) ((s32) (((u32) lbl_80385DE4 >> 0xBU) & 0x1F) >> 3) * lbl_80387E80);
            fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
            return;
        case 5:                                     /* switch 3 */
            temp_f1_3 = (lbl_80387EE4 * M2C_BITWISE(f32, fn_8015F068((u32) (s32) (lbl_80387EE8 * (f32) lbl_80385DE4), arg1, (f32) lbl_80387E20))) + lbl_80387DF0;
            fn_80162250(0x18CEU, 0x18CFU, temp_f1_3, lbl_80387DE8 - temp_f1_3);
            break;
        }
        break;
    }
}
