#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015F1BC(f32, f32, f32);

extern "C" const f32 lbl_80386CB8;
extern "C" f64 lbl_80386CC0;
extern "C" const f32 lbl_80386CC8;

extern "C" u32 fn_80011D90(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2) {
    f32 __attribute__((aligned(16))) temp_f1;
    f32 __attribute__((aligned(16))) temp_f3;
    f64 __attribute__((aligned(16))) var_f0;
    s16 __attribute__((aligned(16))) temp_r0;
    s16 __attribute__((aligned(16))) temp_r0_2;
    s16 __attribute__((aligned(16))) temp_r11;
    s16 __attribute__((aligned(16))) temp_r28;
    s16 __attribute__((aligned(16))) temp_r30;
    s32 __attribute__((aligned(16))) temp_r9;
    s16 __attribute__((aligned(16))) temp_r3;
    s16 __attribute__((aligned(16))) temp_r3_2;
    s16 __attribute__((aligned(16))) temp_r5;
    s16 __attribute__((aligned(16))) temp_r4_2;
    s16 __attribute__((aligned(16))) temp_r4;
    s16 __attribute__((aligned(16))) temp_r5_2;
    s16 __attribute__((aligned(16))) temp_r6;
    s16 __attribute__((aligned(16))) temp_r6_2;
    s16 __attribute__((aligned(16))) temp_r7;
    s16 __attribute__((aligned(16))) temp_r7_2;
    s16 __attribute__((aligned(16))) temp_r8;
    s32 __attribute__((aligned(16))) temp_r31;

    if ((lbl_80386CB8 != M2C_FIELD(arg0, f32 *, 0)) || (lbl_80386CB8 != M2C_FIELD(arg0, f32 *, 0xC))) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x18);
        temp_r30 = fn_8015F1BC(-M2C_FIELD(arg0, f32 *, 0x1C), M2C_FIELD(arg0, f32 *, 0x20), farg2);
        temp_f3 = -((temp_f1 * temp_f1) - lbl_80386CC8);
        if (lbl_80386CB8 == temp_f3) {
            var_f0 = lbl_80386CC0;
        } else {
            var_f0 = (f64) temp_f3 * __frsqrte(temp_f3);
        }
        temp_r31 = fn_8015F1BC( (f32)(temp_f1) , (f32) var_f0, (f32)(temp_f3) );
        temp_r3 = fn_8015F1BC(-M2C_FIELD(arg0, f32 *, 0xC), M2C_FIELD(arg0, f32 *, 0), (f32)(M2C_ERROR(/* Read from unset register $f3 */)) );
        temp_r6 = M2C_FIELD(arg1, s16 *, 2);
        temp_r0 = 0x8000 - temp_r31;
        temp_r9 = M2C_FIELD(arg1, s16 *, 4);
        temp_r4 = temp_r3 + 0x8000;
        temp_r5 = temp_r30 + 0x8000;
        temp_r28 = M2C_FIELD(arg1, s16 *, 0);
        temp_r8 = temp_r0 - temp_r6;
        temp_r6_2 = temp_r31 - temp_r6;
        temp_r7 = temp_r4 - temp_r9;
        temp_r5_2 = temp_r3 - temp_r9;
        temp_r11 = temp_r5 - temp_r28;
        temp_r7_2 = temp_r30 - temp_r28;
        if ((u32) ((temp_r7_2 * temp_r7_2) + ((temp_r6_2 * temp_r6_2) + (temp_r5_2 * temp_r5_2))) <= (u32) ((temp_r11 * temp_r11) + ((temp_r8 * temp_r8) + (temp_r7 * temp_r7)))) {
            M2C_FIELD(arg1, s16 *, 0) = temp_r30;
            M2C_FIELD(arg1, s16 *, 2) = temp_r31;
            M2C_FIELD(arg1, s16 *, 4) = temp_r3;
        } else {
            M2C_FIELD(arg1, s16 *, 0) = temp_r5;
            M2C_FIELD(arg1, s16 *, 2) = temp_r0;
            M2C_FIELD(arg1, s16 *, 4) = temp_r4;
        }
    } else {
        temp_r4_2 = M2C_FIELD(arg1, s16 *, 2);
        temp_r3_2 = 0x4000 - temp_r4_2;
        temp_r0_2 = 0xC000 - temp_r4_2;
        if ((s32) (temp_r3_2 * temp_r3_2) <= (s32) (temp_r0_2 * temp_r0_2)) {
            M2C_FIELD(arg1, s16 *, 2) = 0x4000;
            M2C_FIELD(arg1, s16 *, 0) = (s16) (-M2C_FIELD(arg1, s16 *, 4) + fn_8015F1BC(M2C_FIELD(arg0, f32 *, 0x14), M2C_FIELD(arg0, f32 *, 0x10), farg2));
        } else {
            M2C_FIELD(arg1, s16 *, 2) = -0x4000;
            M2C_FIELD(arg1, s16 *, 0) = (s16) (M2C_FIELD(arg1, s16 *, 4) + fn_8015F1BC(M2C_FIELD(arg0, f32 *, 0x14), M2C_FIELD(arg0, f32 *, 0x10), farg2));
        }
    }
    return __attribute__((aligned(16))) arg1;
}
