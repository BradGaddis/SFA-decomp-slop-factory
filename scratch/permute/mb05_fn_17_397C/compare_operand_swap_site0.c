#include "types.h"

__declspec(section ".data") extern f32 lbl_17_rodata_10C;
__declspec(section ".data") extern f32 lbl_17_rodata_144;
__declspec(section ".data") extern f32 lbl_17_rodata_148;
__declspec(section ".data") extern f32 lbl_17_rodata_154;
__declspec(section ".data") extern f32 lbl_17_rodata_168;
__declspec(section ".data") extern f32 lbl_17_rodata_16C;
__declspec(section ".data") extern f32 lbl_17_rodata_170;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
extern f32 lbl_80385B00;

void fn_17_397C(void const *arg0, s32 arg1, f32 farg3) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x138);
    temp_f3 = -M2C_FIELD(arg0, f32 *, 0x134);
    if (arg1 == 0) {
        temp_f1_2 = temp_f1 - M2C_FIELD(arg0, f32 *, 0x104);
        temp_f2 = temp_f3 - M2C_FIELD(arg0, f32 *, 0x100);
        sp1C = lbl_17_rodata_C0;
        sp14 = temp_f2;
        sp18 = temp_f1_2;
        temp_f1_3 = M2C_BITWISE(f32, fn_8003C370(lbl_17_rodata_10C, lbl_17_rodata_144, lbl_17_rodata_148, lbl_17_rodata_148, M2C_BITWISE(f32, fn_8015ECE4(temp_f1_2, temp_f2, temp_f3, farg3))));
        if (temp_f1_3 > lbl_17_rodata_C0) {
            if (temp_f1_3 > (lbl_17_rodata_168 * lbl_80385B00)) {

            }
            fn_8015E904(&sp14, &sp14);
            fn_8015E8DC(&sp14, &sp14, M2C_ERROR(/* Read from unset register $r5 */));
            M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) + sp14);
            M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) + sp18);
        }
    } else {
        temp_f1_4 = temp_f1 - M2C_FIELD(arg0, f32 *, 0x104);
        temp_f2_2 = temp_f3 - M2C_FIELD(arg0, f32 *, 0x100);
        sp10 = lbl_17_rodata_C0;
        sp8 = temp_f2_2;
        spC = temp_f1_4;
        temp_f1_5 = M2C_BITWISE(f32, fn_8003C370(lbl_17_rodata_C0, lbl_17_rodata_144, lbl_17_rodata_16C, lbl_17_rodata_154, M2C_BITWISE(f32, fn_8015ECE4(temp_f1_4, temp_f2_2, temp_f3, farg3))));
        if (temp_f1_5 > lbl_17_rodata_C0) {
            if (temp_f1_5 > (lbl_17_rodata_170 * lbl_80385B00)) {

            }
            fn_8015E904(&sp8, &sp8);
            fn_8015E8DC(&sp8, &sp8, M2C_ERROR(/* Read from unset register $r5 */));
            M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) + sp8);
            M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) + spC);
        }
    }
}
