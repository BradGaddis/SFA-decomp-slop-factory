#include "types.h"

extern f32 lbl_80385AF8;
extern const f32 lbl_80385B08;
extern const f32 lbl_8038734C;

u32 fn_800315D8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 __attribute__((aligned(16))) temp_f3;
    f32 __attribute__((aligned(16))) temp_f3_2;
    f32 __attribute__((aligned(16))) temp_f3_3;
    f32 __attribute__((aligned(16))) temp_f4;
    f32 __attribute__((aligned(16))) temp_f5;
    f32 __attribute__((aligned(16))) temp_f5_2;
    f32 __attribute__((aligned(16))) temp_f5_3;
    f32 __attribute__((aligned(16))) temp_f6;
    f32 __attribute__((aligned(16))) temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 phi_f3;
    f32 phi_f3_2;
    f32 phi_f3_3;
    f32 phi_f2;
    f32 phi_f2_2;
    f32 phi_f1;

    temp_f3 = M2C_FIELD(arg1, f32 *, 0);
    temp_f6 = M2C_FIELD(arg0, f32 *, 0);
    temp_f5 = temp_f3 - temp_f6;
    temp_f7 = farg0 * lbl_80385B08;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    phi_f3 = temp_f3;
    if ((f32) fabs(temp_f5) == temp_f7) {

    } else {
        temp_f2 = ((temp_f5 * (f32) arg2) / lbl_80385AF8) / lbl_8038734C;
        phi_f2 = temp_f2;
        if ((f32) fabs(temp_f2) < temp_f7) {
            if ((s32) ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1FU) != 0) {
                phi_f2 = -temp_f7;
            } else {
                phi_f2 = temp_f7;
            }
        }
        phi_f3 = temp_f6 + phi_f2;
    }
    M2C_FIELD(arg0, f32 *, 0) = phi_f3;
    temp_f3_2 = M2C_FIELD(arg1, f32 *, 4);
    temp_f6_2 = M2C_FIELD(arg0, f32 *, 4);
    temp_f5_2 = temp_f3_2 - temp_f6_2;
    temp_f7_2 = farg0 * lbl_80385B08;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    phi_f3_2 = temp_f3_2;
    if ((f32) fabs(temp_f5_2) == temp_f7_2) {

    } else {
        temp_f2_2 = ((temp_f5_2 * (f32) arg2) / lbl_80385AF8) / lbl_8038734C;
        phi_f2_2 = temp_f2_2;
        if ((f32) fabs(temp_f2_2) < temp_f7_2) {
            if ((s32) ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1FU) != 0) {
                phi_f2_2 = -temp_f7_2;
            } else {
                phi_f2_2 = temp_f7_2;
            }
        }
        phi_f3_2 = temp_f6_2 + phi_f2_2;
    }
    M2C_FIELD(arg0, f32 *, 4) = phi_f3_2;
    temp_f3_3 = M2C_FIELD(arg1, f32 *, 8);
    temp_f5_3 = M2C_FIELD(arg0, f32 *, 8);
    temp_f4 = temp_f3_3 - temp_f5_3;
    temp_f6_3 = farg0 * lbl_80385B08;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    phi_f3_3 = temp_f3_3;
    if ((f32) fabs(temp_f4) == temp_f6_3) {

    } else {
        temp_f1 = ((temp_f4 * (f32) arg2) / lbl_80385AF8) / lbl_8038734C;
        phi_f1 = temp_f1;
        if ((f32) fabs(temp_f1) < temp_f6_3) {
            if ((s32) ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1FU) != 0) {
                phi_f1 = -temp_f6_3;
            } else {
                phi_f1 = temp_f6_3;
            }
        }
        phi_f3_3 = temp_f5_3 + phi_f1;
    }
    M2C_FIELD(arg0, f32 *, 8) = phi_f3_3;
    return arg0;
}
