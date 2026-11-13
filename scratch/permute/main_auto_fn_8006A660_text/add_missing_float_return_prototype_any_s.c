#include "types.h"
extern u32 sp28;
extern u32 sp34;
extern u32 sp30;

M2C_UNK fn_8001475C(M2C_UNK *, M2C_UNK *, s32);     /* extern */
__declspec(section ".data") extern s16 lbl_802BD0D8;
extern u8 *lbl_80385190;
extern s32 *lbl_80385DD0;
extern s16 lbl_80385E2C;
extern const f32 lbl_80387DEC;

void fn_8006A660(u32 arg0, u32 arg1) {
    f32 temp_f4;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    M2C_UNK sp38;
    f32 sp2C;
    M2C_UNK sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f3;
    M2C_UNK sp68;
    f64 temp_f1;
    s16 var_r30;
    s32 temp_r5;
    s32 var_r0;
    u32 temp_ret;
    void *temp_r31;
    void *temp_r5_2;
    u32 b0;

    if ((s32) arg0 != 1) {
        if ((s32) arg0 >= 1) {

        }
    } else {
        sp8 = -0x4000;
        spA = 0;
        spC = lbl_802BD0D8;
        fn_800139B8((s32) &sp68, (s32) &sp8, 0, 0);
        if ((s32 *) lbl_80385DD0 != NULL) {
            temp_r5 = *lbl_80385DD0;
            temp_r31 = (void *)(temp_r5 + (arg1 * 8));
            fn_8001475C(&sp38, &sp68, temp_r5);
            if (!(M2C_FIELD(temp_r31, s16 *, 6) & lbl_80385E2C)) {
                if ((s16) M2C_FIELD(temp_r31, s16 *, 4) != 1) {
                    sp5C = M2C_FIELD(lbl_80385190, f32 *, 0);
                    sp60 = lbl_80387DEC;
                    sp64 = M2C_FIELD(lbl_80385190, f32 *, 8);
                } else {
                    sp5C = M2C_FIELD(lbl_80385190, f32 *, 0);
                    sp60 = M2C_FIELD(lbl_80385190, f32 *, 4);
                    sp64 = M2C_FIELD(lbl_80385190, f32 *, 8);
                }
                var_r30 = M2C_FIELD(temp_r31, s16 *, 0);
loop_21:
                if (var_r30 <= (s16) M2C_FIELD(temp_r31, s16 *, 2)) {
                    /* add `extern f32 fn_80160E14(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret = fn_80160E14((u32) var_r30, -1U, (u32) &sp1C);
                    if (temp_ret != 0) {
                        fn_80013454(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                        temp_r5_2 = lbl_80385190 + 0x2C;
                        sp10 = sp2C - M2C_FIELD(temp_r5_2, f32 *, 0x24);
                        sp14 = sp30 - M2C_FIELD(temp_r5_2, f32 *, 0x28);
                        sp18 = sp34 - M2C_FIELD(temp_r5_2, f32 *, 0x2C);
                        fn_80013160(&sp10, &sp10, temp_r5_2);
                        if (sp18 > sp28) {
                            var_r0 = 0;
                        } else {
                            temp_f1 = fabs(sp18);
                            temp_f4 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
                            temp_f3 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                            if (((f32) ((f64) temp_f3 * fabs(sp10)) > (f32) (((f64) temp_f4 * temp_f1) + (f64) sp28)) || ((f32) ((f64) temp_f3 * fabs(sp14)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f4 * temp_f1)) + (f64) sp28))) {
                                var_r0 = 0;
                            } else {
                                var_r0 = 1;
                            }
                        }
                        if (var_r0 != 0) {
                            fn_8016106C((s32) var_r30, 3);
                            fn_80016D70((s32) var_r30, (s32) &sp38, M2C_ERROR(/* Read from unset register $r5 */));
                        }
                    }
                    if (!(M2C_FIELD(temp_r31, s16 *, 6) & 0x10)) {
                        fn_80177604();
                        fn_801775E4();
                    }
                    var_r30 += 1;
                    goto loop_21;
                }
            }
        }
    }
}
