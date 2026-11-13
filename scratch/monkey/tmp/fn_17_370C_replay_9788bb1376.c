#include "types.h"

__declspec(section ".data") extern f32 lbl_17_rodata_144;
__declspec(section ".data") extern f32 lbl_17_rodata_14C;
__declspec(section ".data") extern f32 lbl_17_rodata_150;
__declspec(section ".data") extern f32 lbl_17_rodata_154;
__declspec(section ".data") extern f32 lbl_17_rodata_158;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_E0;
__declspec(section ".data") extern f32 lbl_17_rodata_E4;
__declspec(section ".data") extern f32 lbl_17_rodata_E8;
extern f32 lbl_80385B00;

void fn_17_370C(void *arg0, u32 arg1) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 var_f31;
    f32 var_f31_2;
    s32 temp_r30;

    temp_f1 = lbl_17_rodata_E0 * (lbl_17_rodata_E4 * (f32) M2C_FIELD(arg0, u8 *, 0x176));
    temp_r30 = (s32) (temp_f1 / lbl_17_rodata_E8);
    temp_f1_2 = M2C_BITWISE(f32, fn_8015F068((u32) temp_r30, arg1, temp_f1));
    temp_f31 = -((lbl_17_rodata_14C * temp_f1_2) - -M2C_FIELD(arg0, f32 *, 0x134));
    temp_f0 = -((lbl_17_rodata_14C * M2C_BITWISE(f32, fn_8015EFD0((u32) temp_r30, (u32) &lbl_17_rodata_14C, temp_f1_2))) - M2C_FIELD(arg0, f32 *, 0x138));
    if ((s32) arg1 == 0) {
        temp_f1_3 = temp_f0 - M2C_FIELD(arg0, f32 *, 0x104);
        temp_f2 = temp_f31 - M2C_FIELD(arg0, f32 *, 0x100);
        sp1C = lbl_17_rodata_C0;
        sp14 = temp_f2;
        sp18 = temp_f1_3;
        temp_f1_4 = M2C_BITWISE(f32, fn_8003C370(lbl_17_rodata_C0, lbl_17_rodata_144, lbl_17_rodata_150, lbl_17_rodata_154, M2C_BITWISE(f32, fn_8015ECE4(temp_f1_3, temp_f2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)))));
        if (temp_f1_4 > lbl_17_rodata_C0) {
            var_f31 = lbl_17_rodata_158 * lbl_80385B00;
            if (temp_f1_4 > var_f31) {

            } else {
                var_f31 = temp_f1_4;
            }
            fn_8015E904(&sp14, &sp14);
            fn_8015E8DC(var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) + sp14);
            M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) + sp18);
        }
    } else {
        temp_f1_5 = temp_f0 - M2C_FIELD(arg0, f32 *, 0x104);
        temp_f2_2 = temp_f31 - M2C_FIELD(arg0, f32 *, 0x100);
        sp10 = lbl_17_rodata_C0;
        sp8 = temp_f2_2;
        spC = temp_f1_5;
        temp_f1_6 = M2C_BITWISE(f32, fn_8003C370(lbl_17_rodata_14C, lbl_17_rodata_144, lbl_17_rodata_150, lbl_17_rodata_154, M2C_BITWISE(f32, fn_8015ECE4(temp_f1_5, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)))));
        if (temp_f1_6 > lbl_17_rodata_C0) {
            var_f31_2 = lbl_17_rodata_158 * lbl_80385B00;
            if (temp_f1_6 > var_f31_2) {

            } else {
                var_f31_2 = temp_f1_6;
            }
            fn_8015E904(&sp8, &sp8);
            fn_8015E8DC(var_f31_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) + sp8);
            M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) + spC);
        }
    }
}
