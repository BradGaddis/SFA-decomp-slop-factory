#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" const f64 lbl_803892E8;
extern "C" f32 lbl_803892F0;
extern "C" const f32 lbl_803892F4;
extern "C" const f32 lbl_803892F8;
extern "C" f32 lbl_803892FC;

extern "C" u32 fn_800C93A0(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 phi_f3;
    f32 phi_f4;
    f32 phi_f5;
    f32 phi_f4_2;
    f32 phi_f4_3;
    f32 phi_f5_2;
    u32 phi_f1;
    f64 phi_f0;
    f64 phi_f0_2;
    f64 phi_f0_3;

    temp_f1 = *((u8 *)0);
    temp_f0 = M2C_FIELD(((u8 *)0), f32 *, 4);
    temp_f3 = M2C_FIELD(((u8 *)0), f32 *, 8);
    if (((temp_f3 * temp_f3) + ((temp_f1 * temp_f1) + (temp_f0 * temp_f0))) < lbl_803892F0) {
        *((u8 *)0) = lbl_803892F4;
        M2C_FIELD(((u8 *)0), f32 *, 4) = (f32) lbl_803892F4;
        M2C_FIELD(((u8 *)0), f32 *, 8) = (f32) lbl_803892F8;
    }
    temp_f1_2 = *((u8 *)0);
    temp_f0_2 = M2C_FIELD(((u8 *)0), f32 *, 4);
    temp_f2 = M2C_FIELD(((u8 *)0), f32 *, 8);
    temp_f0_3 = (temp_f2 * temp_f2) + ((temp_f1_2 * temp_f1_2) + (temp_f0_2 * temp_f0_2));
    phi_f3 = lbl_803892F4;
    if (temp_f0_3 != lbl_803892F4) {
        phi_f3 = (f32) __frsqrte(temp_f0_3);
    }
    temp_f6 = M2C_FIELD(((u8 *)0), f32 *, 4) * phi_f3;
    temp_f5 = *((u8 *)0) * phi_f3;
    temp_f7 = M2C_FIELD(((u8 *)0), f32 *, 8) * phi_f3;
    temp_f8 = (f32) temp_f5;
    temp_f9 = (f32) temp_f7;
    *((u8 *)0) = temp_f5;
    M2C_FIELD(((u8 *)0), f32 *, 4) = temp_f6;
    M2C_FIELD(((u8 *)0), f32 *, 8) = temp_f7;
    temp_f2_2 = (M2C_FIELD(((u8 *)0), f32 *, 8) * temp_f9) + ((*((u8 *)0) * temp_f8) + (M2C_FIELD(((u8 *)0), f32 *, 4) * (f32) temp_f6));
    phi_f4 = temp_f2_2;
    if ((temp_f2_2 * temp_f2_2) > lbl_803892FC) {
        if ((lbl_803892F4 != temp_f8) || (lbl_803892F4 != temp_f9)) {
            *((u8 *)0) = lbl_803892F4;
            M2C_FIELD(((u8 *)0), f32 *, 4) = (f32) lbl_803892F8;
            M2C_FIELD(((u8 *)0), f32 *, 8) = (f32) lbl_803892F4;
        } else {
            *((u8 *)0) = lbl_803892F4;
            M2C_FIELD(((u8 *)0), f32 *, 4) = (f32) lbl_803892F4;
            M2C_FIELD(((u8 *)0), f32 *, 8) = (f32) lbl_803892F8;
        }
        phi_f4 = (M2C_FIELD(((u8 *)0), f32 *, 8) * M2C_FIELD(((u8 *)0), f32 *, 8)) + ((*((u8 *)0) * *((u8 *)0)) + (M2C_FIELD(((u8 *)0), f32 *, 4) * M2C_FIELD(((u8 *)0), f32 *, 4)));
    }
    temp_f3_2 = -((phi_f4 * M2C_FIELD(((u8 *)0), f32 *, 4)) - M2C_FIELD(((u8 *)0), f32 *, 4));
    temp_f1_3 = -((phi_f4 * *((u8 *)0)) - *((u8 *)0));
    temp_f6_2 = (f32) temp_f3_2;
    temp_f4 = -((phi_f4 * M2C_FIELD(((u8 *)0), f32 *, 8)) - M2C_FIELD(((u8 *)0), f32 *, 8));
    temp_f2_3 = (f32) temp_f1_3;
    *((u8 *)0) = temp_f1_3;
    temp_f6_3 = (f32) temp_f4;
    M2C_FIELD(((u8 *)0), f32 *, 4) = temp_f3_2;
    M2C_FIELD(((u8 *)0), f32 *, 8) = temp_f4;
    temp_f1_4 = (temp_f6_3 * temp_f6_3) + ((temp_f2_3 * temp_f2_3) + (temp_f6_2 * temp_f6_2));
    phi_f5 = lbl_803892F4;
    phi_f5_2 = lbl_803892F4;
    if (temp_f1_4 != lbl_803892F4) {
        if (lbl_803892F4 == temp_f1_4) {
            phi_f0 = lbl_803892E8;
        } else {
            phi_f0 = (f64) temp_f1_4 * __frsqrte(temp_f1_4);
        }
        temp_f5_2 = (f32) phi_f0;
        phi_f5 = temp_f5_2;
        phi_f5_2 = temp_f5_2;
    }
    if (lbl_803892F0 > phi_f5) {
        temp_f3_3 = M2C_FIELD(((u8 *)0), f32 *, 4);
        temp_f0_4 = -((temp_f3_3 * temp_f3_3) - lbl_803892F8);
        temp_f5_3 = (f32) temp_f0_4;
        M2C_FIELD(((u8 *)0), f32 *, 4) = temp_f0_4;
        temp_f2_4 = (f32) -(temp_f3_3 * *((u8 *)0));
        temp_f3_4 = (f32) -(temp_f3_3 * M2C_FIELD(((u8 *)0), f32 *, 8));
        *((u8 *)0) = temp_f2_4;
        M2C_FIELD(((u8 *)0), f32 *, 8) = temp_f3_4;
        temp_f1_5 = (temp_f3_4 * temp_f3_4) + ((temp_f2_4 * temp_f2_4) + (temp_f5_3 * temp_f5_3));
        phi_f4_2 = lbl_803892F4;
        if (temp_f1_5 != lbl_803892F4) {
            if (lbl_803892F4 == temp_f1_5) {
                phi_f0_2 = lbl_803892E8;
            } else {
                phi_f0_2 = (f64) temp_f1_5 * __frsqrte(temp_f1_5);
            }
            phi_f4_2 = (f32) phi_f0_2;
        }
        phi_f5_2 = phi_f4_2;
        if (lbl_803892F0 > phi_f4_2) {
            temp_f4_2 = M2C_FIELD(((u8 *)0), f32 *, 8);
            temp_f2_5 = lbl_803892F8 - (temp_f4_2 * temp_f4_2);
            temp_f5_4 = (f32) temp_f2_5;
            M2C_FIELD(((u8 *)0), f32 *, 8) = temp_f2_5;
            temp_f1_6 = (f32) -(temp_f4_2 * M2C_FIELD(((u8 *)0), f32 *, 4));
            temp_f3_5 = (f32) -(temp_f4_2 * *((u8 *)0));
            M2C_FIELD(((u8 *)0), f32 *, 4) = temp_f1_6;
            *((u8 *)0) = temp_f3_5;
            temp_f1_7 = (temp_f5_4 * temp_f5_4) + ((temp_f3_5 * temp_f3_5) + (temp_f1_6 * temp_f1_6));
            phi_f4_3 = lbl_803892F4;
            phi_f1 = (*( u32 *)(void *)&(temp_f1_7));
            if (temp_f1_7 != lbl_803892F4) {
                if (lbl_803892F4 == temp_f1_7) {
                    phi_f0_3 = lbl_803892E8;
                } else {
                    phi_f0_3 = (f64) temp_f1_7 * __frsqrte(temp_f1_7);
                }
                phi_f4_3 = (f32) phi_f0_3;
            }
            phi_f5_2 = phi_f4_3;
            if (!(lbl_803892F0 > phi_f4_3)) {
                goto block_28;
            }
        } else {
            goto block_28;
        }
    } else {
block_28:
        temp_f7_2 = M2C_FIELD(((u8 *)0), f32 *, 8) / phi_f5_2;
        temp_f12 = M2C_FIELD(((u8 *)0), f32 *, 4);
        temp_f10 = M2C_FIELD(((u8 *)0), f32 *, 8);
        temp_f11 = *((u8 *)0);
        temp_f9_2 = *((u8 *)0) / phi_f5_2;
        temp_f1_8 = M2C_FIELD(((u8 *)0), f32 *, 8);
        M2C_FIELD(((u8 *)0), f32 *, 8) = temp_f7_2;
        temp_f8_2 = M2C_FIELD(((u8 *)0), f32 *, 4) / phi_f5_2;
        *((u8 *)0) = temp_f9_2;
        M2C_FIELD(((u8 *)0), f32 *, 4) = temp_f8_2;
        sp8 = (temp_f8_2 * temp_f10) - (temp_f7_2 * temp_f12);
        spC = (temp_f7_2 * temp_f11) - (temp_f9_2 * temp_f10);
        sp10 = (temp_f9_2 * temp_f12) - (temp_f8_2 * temp_f11);
        sp14 = sp8;
        sp18 = spC;
        sp1C = sp10;
        *((u8 *)0) = sp14;
        M2C_FIELD(((u8 *)0), f32 *, 4) = sp18;
        M2C_FIELD(((u8 *)0), f32 *, 8) = sp1C;
        M2C_FIELD(((u8 *)0), f32 *, 0xC) = temp_f9_2;
        M2C_FIELD(((u8 *)0), f32 *, 0x10) = temp_f8_2;
        M2C_FIELD(((u8 *)0), f32 *, 0x14) = temp_f7_2;
        M2C_FIELD(((u8 *)0), f32 *, 0x18) = (f32) *((u8 *)0);
        M2C_FIELD(((u8 *)0), f32 *, 0x1C) = (f32) M2C_FIELD(((u8 *)0), f32 *, 4);
        M2C_FIELD(((u8 *)0), f32 *, 0x20) = temp_f1_8;
        M2C_FIELD(((u8 *)0), f32 *, 0x2C) = (f32) lbl_803892F4;
        M2C_FIELD(((u8 *)0), f32 *, 0x28) = (f32) lbl_803892F4;
        M2C_FIELD(((u8 *)0), f32 *, 0x24) = (f32) lbl_803892F4;
        phi_f1 = (*( u32 *)(void *)&(temp_f1_8));
    }
    return phi_f1;
}
