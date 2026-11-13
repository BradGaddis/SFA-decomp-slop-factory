#include "types.h"
extern u32 fn_8006E1D0();
extern u32 sp30;
extern u32 sp3C;
extern u32 sp38;

M2C_UNK fn_80014854(M2C_UNK *, s32);                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802BD140;
extern u8 *lbl_80385190;
extern u32 lbl_80385DCC;
extern s32 *lbl_80385DD0;
extern volatile s32 lbl_80385DE4;
extern s16 lbl_80385E2C;
extern u32 (*lbl_80385E40)(u32, u32, u32, u32, f32, f32);
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern f32 lbl_80387EEC;

void fn_8006AF3C(u32 arg0, u32 arg1) {
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    M2C_UNK sp40;
    f32 sp34;
    M2C_UNK sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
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

    switch ((s32) arg0) {                           /* irregular */
    case 1:
        if ((M2C_FIELD(lbl_80385190, f32 *, 8) < lbl_80387EEC) && ((s32 *) lbl_80385DD0 != NULL)) {
            temp_r4 = *lbl_80385DD0;
            temp_r31 = (void *)(temp_r4 + (arg1 * 8));
            fn_80014854(&sp40, temp_r4);
            if (!(M2C_FIELD(temp_r31, s16 *, 6) & lbl_80385E2C)) {
                if ((s16) M2C_FIELD(temp_r31, s16 *, 4) != 1) {
                    sp64 = M2C_FIELD(lbl_80385190, f32 *, 0);
                    sp68 = lbl_80387DEC;
                    sp6C = M2C_FIELD(lbl_80385190, f32 *, 8);
                } else {
                    sp64 = M2C_FIELD(lbl_80385190, f32 *, 0);
                    sp68 = M2C_FIELD(lbl_80385190, f32 *, 4);
                    sp6C = M2C_FIELD(lbl_80385190, f32 *, 8);
                }
                var_r30 = M2C_FIELD(temp_r31, s16 *, 0);
loop_25:
                if (var_r30 <= (s16) M2C_FIELD(temp_r31, s16 *, 2)) {
                    /* add `extern f32 fn_80160E14(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret = fn_80160E14((u32) var_r30, -1U, (u32) &sp24);
                    if (temp_ret != 0) {
                        fn_80013454(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                        temp_r5 = lbl_80385190 + 0x2C;
                        sp18 = sp34 - M2C_FIELD(temp_r5, f32 *, 0x24);
                        sp1C = sp38 - M2C_FIELD(temp_r5, f32 *, 0x28);
                        sp20 = sp3C - M2C_FIELD(temp_r5, f32 *, 0x2C);
                        fn_80013160(&sp18, &sp18, temp_r5);
                        if (sp20 > sp30) {
                            var_r0 = 0;
                        } else {
                            temp_f1 = fabs(sp20);
                            temp_f4 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
                            temp_f3 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                            if (((f32) ((f64) temp_f3 * fabs(sp18)) > (f32) (((f64) temp_f4 * temp_f1) + (f64) sp30)) || ((f32) ((f64) temp_f3 * fabs(sp1C)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f4 * temp_f1)) + (f64) sp30))) {
                                var_r0 = 0;
                            } else {
                                var_r0 = 1;
                            }
                        }
                        if (var_r0 != 0) {
                            fn_8016106C((s32) var_r30, 3);
                            fn_80016D70((s32) var_r30, (s32) &sp40, M2C_ERROR(/* Read from unset register $r5 */));
                        }
                    }
                    if (!(M2C_FIELD(temp_r31, s16 *, 6) & 0x10)) {
                        fn_80177604();
                        fn_801775E4();
                    }
                    var_r30 += 1;
                    goto loop_25;
                }
                return;
            }
        }
    case 2:
        return;
    case 3:
        if ((s32) arg1 < 0x40) {
            if ((s32) arg1 < 0x3D) {
                return;
            }
            sp10 = 0;
            sp14 = (s16) ((s32) lbl_80385DE4 >> 4);
            sp12 = 0;
            sp8 = 0;
            spA = 0;
            spC = (s16) ((s32) -lbl_80385DE4 >> 4);
            fn_800139B8((s32) &lbl_802BD140, (s32) &sp10, 4, 0);
            fn_800139B8((s32) ((u8 *)&lbl_802BD140 + 0x30), (s32) &sp8, 4, 0);
            lbl_80385E40 = (unsigned int (*)(unsigned int, unsigned int, unsigned int, unsigned int, float, float))(fn_8006E1D0);
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
        }
        break;
    }
}
