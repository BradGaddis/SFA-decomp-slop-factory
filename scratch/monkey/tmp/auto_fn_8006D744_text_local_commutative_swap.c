#include "types.h"

extern volatile f32 lbl_80385B00;
extern u8 lbl_80385E14;
extern u8 lbl_80385E15;
extern u8 lbl_80385E16;
extern f32 lbl_80385E18;
extern f32 lbl_80385E1C;
extern M2C_UNK lbl_80385E20;
extern f32 lbl_80385E28;
extern const f32 lbl_80387DEC;
extern f32 lbl_80387DF0;
extern const f32 lbl_80387E64;
extern f32 lbl_80387EE4;
extern const f32 lbl_80387F40;
extern f32 lbl_80387F44;
extern const f32 lbl_80387F48;

u32 fn_8006D744(f32 farg0, f32 farg1, f32 farg2) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    s32 temp_r3;
    s32 var_r4;
    s32 var_r5;
    u32 temp_r4;

    temp_f3 = (lbl_80385B00 * (lbl_80387F40 * ((f32) (s8) lbl_80385E14 - lbl_80385E18))) + lbl_80385E18;
    temp_f2 = (lbl_80385B00 * (lbl_80387F40 * ((f32) (s8) lbl_80385E15 - lbl_80385E1C))) + lbl_80385E1C;
    lbl_80385E18 = temp_f3;
    lbl_80385E1C = temp_f2;
    temp_f31 = (f32) fabs(temp_f2 * temp_f3);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f2 == lbl_80387DEC) {
        var_r5 = 1;
    } else if (temp_f2 < lbl_80387DEC) {
        var_r5 = -1;
    } else {
        var_r5 = 0;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (lbl_80385E18 == lbl_80387DEC) {
        var_r4 = 1;
    } else if (lbl_80385E18 < lbl_80387DEC) {
        var_r4 = -1;
    } else {
        var_r4 = 0;
    }
    temp_r4 = (u32) (u64) fn_80076748(0, var_r4, var_r5, 0, M2C_ERROR(/* Read from unset register $r7 */));
    if ((s8) lbl_80385E16 != 0) {
        if (M2C_FIELD(&lbl_80385E20, f32 *, 0) > lbl_80387F44) {
            M2C_FIELD(&lbl_80385E20, f32 *, 0) = (f32) -((lbl_80385B00 * lbl_80387EE4) - M2C_FIELD(&lbl_80385E20, f32 *, 0));
        }
        if (M2C_FIELD(&lbl_80385E20, f32 *, 4) > lbl_80387F44) {
            M2C_FIELD(&lbl_80385E20, f32 *, 4) = (f32) -((lbl_80387DF0 * lbl_80385B00) - M2C_FIELD(&lbl_80385E20, f32 *, 4));
        }
        if (lbl_80385E28 < lbl_80387F48) {
            lbl_80385E28 += lbl_80387EE4 * lbl_80385B00;
        }
    } else {
        M2C_FIELD(&lbl_80385E20, f32 *, 0) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_80385E20, f32 *, 4) = (f32) lbl_80387DEC;
        lbl_80385E28 = lbl_80387DEC;
    }
    fn_8007672C((s32) &lbl_80385E20, (s32) temp_r4, M2C_ERROR(/* Read from unset register $r5 */));
    temp_r3 = fn_8015F1BC(lbl_80385E18, lbl_80387DEC, M2C_ERROR(/* Read from unset register $f3 */));
    sp8 = fn_8015F068(temp_r3);
    spC = lbl_80387DEC;
    sp10 = fn_8015EFD0(temp_r3);
    return fn_80076794(M2C_BITWISE(f32, fn_80089B70((u32) &sp8, lbl_80387E64 * temp_f31, lbl_80387DEC, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
}
