#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802BD430;
extern "C" const f32 lbl_8038810C;
extern "C" const f32 lbl_80388110;
extern "C" f32 lbl_80388120;
extern "C" f32 lbl_80388124;
extern "C" const f32 lbl_80388128;

extern "C" void fn_80074BDC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f6;
    s32 temp_r0;
    s32 temp_r11;
    s32 temp_r12;
    s32 temp_r31;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r8;
    u8 *temp_r10;
    u8 *temp_r11_2;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r6;
    u8 *temp_r6_2;
    u8 *temp_r8_2;
    u8 *temp_r9;

    temp_f4 = ((lbl_8038810C * M2C_FIELD(&lbl_802BD430, f32 *, 0)) + farg0) * (lbl_80388120 * M2C_FIELD(&lbl_802BD430, f32 *, 8));
    temp_f3 = ((lbl_8038810C * M2C_FIELD(&lbl_802BD430, f32 *, 4)) + farg1) * (lbl_80388120 * M2C_FIELD(&lbl_802BD430, f32 *, 0xC));
    temp_r31 = (s32) (temp_f4 + lbl_80388124) + 0xFFF0BDC1;
    temp_r4 = (s32) (lbl_80388124 + temp_f3) + 0xFFF0BDC1;
    temp_r12 = temp_r31 & 7;
    temp_r11 = temp_r4 & 7;
    temp_f4_2 = temp_f4 - (f32) temp_r31;
    temp_f1 = lbl_80388110 - temp_f4_2;
    temp_f3_2 = temp_f3 - (f32) temp_r4;
    temp_f2 = lbl_80388110 - temp_f3_2;
    if (arg0 != 0) {
        temp_r6 = (u8 *)&lbl_802BD430 + (((temp_r11 + 1) & 7) * 0x60);
        temp_r8 = temp_r11 * 0x60;
        temp_r4_2 = (u8 *)&lbl_802BD430 + temp_r8;
        temp_r6_2 = temp_r6 + 0x118;
        temp_r0 = ((temp_r12 + 1) & 7) * 0xC;
        temp_r4_3 = temp_r4_2 + 0x118;
        temp_r10 = temp_r6 + 0x11C;
        temp_r9 = temp_r4_2 + 0x11C;
        temp_r5 = temp_r12 * 0xC;
        temp_r11_2 = temp_r6 + 0x120;
        temp_r8_2 = (u8 *)&lbl_802BD430 + temp_r8 + 0x120;
        M2C_FIELD(arg0, f32 *, 0) = (f32) ((((*(temp_r4_3 + temp_r5) * temp_f1) + (*(temp_r4_3 + temp_r0) * temp_f4_2)) * temp_f2) + (((*(temp_r6_2 + temp_r5) * temp_f1) + (*(temp_r6_2 + temp_r0) * temp_f4_2)) * temp_f3_2));
        M2C_FIELD(arg0, f32 *, 4) = (f32) ((((*(temp_r9 + temp_r5) * temp_f1) + (*(temp_r9 + temp_r0) * temp_f4_2)) * temp_f2) + (((*(temp_r10 + temp_r5) * temp_f1) + (*(temp_r10 + temp_r0) * temp_f4_2)) * temp_f3_2));
        M2C_FIELD(arg0, f32 *, 8) = (f32) ((((*(temp_r8_2 + temp_r5) * temp_f1) + (*(temp_r8_2 + temp_r0) * temp_f4_2)) * temp_f2) + (((*(temp_r11_2 + temp_r5) * temp_f1) + (*(temp_r11_2 + temp_r0) * temp_f4_2)) * temp_f3_2));
        temp_f6 = M2C_FIELD(arg0, f32 *, 0);
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 4);
        temp_f3_3 = M2C_FIELD(arg0, f32 *, 8);
        temp_f4_3 = (temp_f3_3 * temp_f3_3) + ((temp_f6 * temp_f6) + (temp_f1_2 * temp_f1_2));
        if (lbl_80388128 < temp_f4_3) {
            temp_f2_2 = (f32) __frsqrte(temp_f4_3);
            M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f6 * temp_f2_2);
            M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) * temp_f2_2);
            M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) * temp_f2_2);
        } else {
            M2C_FIELD(arg0, f32 *, 0) = (f32) *(temp_r4_3 + temp_r5);
            M2C_FIELD(arg0, f32 *, 4) = (f32) *(temp_r9 + temp_r5);
            M2C_FIELD(arg0, f32 *, 8) = (f32) *(temp_r5 + temp_r8_2);
        }
    }
}
