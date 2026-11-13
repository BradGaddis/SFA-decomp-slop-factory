#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" const f32 lbl_80385B00;
extern "C" const f32 lbl_80388448;
extern "C" f32 lbl_8038844C;
extern "C" const f32 lbl_80388450;
extern "C" f64 lbl_80388458;

extern "C" u32 fn_80089A30(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 phi_f5;
    f32 phi_f8;
    f32 phi_f2;
    f32 phi_f1;

    temp_f0 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x194);
    if (temp_f0 > lbl_80388448) {
        if ((temp_f0 > lbl_80385B00) != 0) {
            temp_f9 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x190);
            temp_f10 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x48);
            temp_f4 = lbl_80385B00 * __fres(temp_f0);
            temp_f8 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x3C) * temp_f10;
            temp_f5 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x38) * temp_f10;
            temp_f2 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x40) * temp_f10;
            temp_f8_2 = (((M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x188) * temp_f9) - temp_f8) * temp_f4) + temp_f8;
            temp_f5_2 = (((M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x184) * temp_f9) - temp_f5) * temp_f4) + temp_f5;
            temp_f2_2 = (((M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x18C) * temp_f9) - temp_f2) * temp_f4) + temp_f2;
            temp_f1 = (temp_f2_2 * temp_f2_2) + ((temp_f5_2 * temp_f5_2) + (temp_f8_2 * temp_f8_2));
            phi_f1 = temp_f1;
            if (temp_f1 > lbl_80388448) {
                temp_f0_2 = (f32) __frsqrte(temp_f1);
                phi_f5 = temp_f5_2 * temp_f0_2;
                phi_f8 = temp_f8_2 * temp_f0_2;
                phi_f2 = temp_f2_2 * temp_f0_2;
                phi_f1 = temp_f1 * temp_f0_2;
            } else {
                phi_f5 = lbl_80388448;
                phi_f8 = lbl_80388448;
                phi_f2 = lbl_8038844C;
            }
            M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x38) = phi_f5;
            M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x3C) = phi_f8;
            M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x40) = phi_f2;
            M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x48) = phi_f1;
            M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x194) = (f32) (M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x194) - lbl_80385B00);
        } else {
            M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x38) = (f32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x184);
            M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x3C) = (f32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x188);
            M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x40) = (f32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x18C);
            M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x48) = (f32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x190);
            M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x194) = (f32) lbl_80388448;
        }
    }
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), s16 *, 0x5C) = (s16) ((lbl_80388450 * lbl_80385B00) + (f32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), s16 *, 0x5C));
    return (*( u32 *)(void *)&(lbl_80388458));
}
