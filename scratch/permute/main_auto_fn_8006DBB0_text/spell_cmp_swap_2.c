#include "types.h"

extern u32 lbl_80385DCC;
extern void *lbl_80385DD0;
extern u32 lbl_80385DE4;
extern u32 (*lbl_80385E40)(u32, u32, u32, f32, f32);
extern s16 lbl_80385E6C;
extern s16 lbl_80385E6E;
extern f32 lbl_80385E70;
extern f32 lbl_80385E74;
extern f32 lbl_80385E78;
extern M2C_UNK lbl_80385E7C;
extern s16 lbl_80385E80;
extern f32 lbl_80385E84;
extern f32 lbl_80385E88;
extern f32 lbl_80385E8C;
extern f32 lbl_80385E90;
extern f32 lbl_80385E94;
extern const f32 lbl_80387DE8;
extern f32 lbl_80387DEC;
extern const f64 lbl_80387E20;
extern f32 lbl_80387F50;

    extern M2C_UNK fn_8006DD2C;
u32 fn_8006DBB0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f5;
    f32 var_f2;
    f32 var_f5;
    f32 var_f7;
    s32 temp_r0;
    u32 temp_r8;
    u32 var_r3;

    var_r3 = arg0;
    var_f2 = farg1;
    temp_r8 = var_r3;
    if ((void *) lbl_80385DD0 != NULL) {
        var_f7 = lbl_80387DEC;
        temp_r0 = temp_r8 * 0x30;
        var_r3 = M2C_FIELD(lbl_80385DD0, u32 *, 8);
        ((s32)0);
        if (farg0 != var_f7) {
            temp_f0 = __fres(farg0);
            M2C_FIELD(&lbl_80385E7C, s16 *, 0) = (s16) arg2;
            M2C_FIELD(&lbl_80385E7C, s16 *, 2) = (s16) arg3;
            lbl_80385E80 = (s16) arg1;
            lbl_80385E8C = farg0;
            lbl_80385E88 = temp_f0;
            temp_f0_2 = M2C_FIELD((var_r3 + temp_r0), f32 *, 0x28);
            lbl_80385E90 = temp_f0_2;
            if (temp_f0_2 > var_f7) {
                var_f7 = __fres(temp_f0_2);
            }
            lbl_80385E94 = var_f7;
            temp_f5 = lbl_80387F50 * (f32) lbl_80385DE4 * lbl_80385E88;
            var_f5 = temp_f5 - (f32) (s32) temp_f5;
            if (var_f5 < lbl_80387DEC) {
                var_f5 += lbl_80387DE8;
            }
            lbl_80385E84 = var_f5;
            if (lbl_80387DEC < var_f2) {
                temp_f0_3 = __fres(var_f2);
                var_f2 = (f32) lbl_80387E20;
                lbl_80385E74 = farg2;
                lbl_80385E78 = farg2;
                lbl_80385E6E = 0;
                lbl_80385E6C = (s16) ((f32) lbl_80385DE4 * temp_f0_3);
            } else {
                lbl_80385E74 = lbl_80387DEC;
                lbl_80385E6C = 0;
                lbl_80385E78 = lbl_80387DEC;
                lbl_80385E6E = 0;
            }
            lbl_80385E70 = lbl_80387DEC;
            lbl_80385E40 = (unsigned int (*)(unsigned int, unsigned int, unsigned int, float, float)) (fn_8006DD2C);
            var_r3 = fn_8006F414(lbl_80385DCC, temp_r8, 0U, lbl_80387DE8, var_f2);
        }
    }
    return var_r3;
}
