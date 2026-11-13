#include "types.h"

void *fn_8_4E378(void *, void *, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32); /* extern */
void *fn_8_4E694(void *, void *);                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8_data_2AEC;
__declspec(section ".data") extern M2C_UNK lbl_8_data_2B00;

void fn_8_50D10(void *arg0, void *arg1, void *arg2) {
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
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
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    u32 temp_r3_2;
    void **temp_r3;
    void *temp_r31;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *var_r29;

    var_r29 = arg2;
    if ((void *) M2C_FIELD(arg0, void **, 0xF8) != NULL) {
        temp_r3 = M2C_FIELD(arg0, void ***, 0x10);
        temp_r3_2 = fn_801EF850(M2C_FIELD(*temp_r3, u32 (**)(void **, s32), 0x10)(temp_r3, M2C_FIELD(arg1, s32 *, 4)), 8U, (u32) &lbl_8_data_2B00, (u32) &lbl_8_data_2AEC, 0U);
        if (temp_r3_2 != 0) {
            temp_r31 = M2C_FIELD(temp_r3_2, void **, 0xC);
            if (var_r29 == NULL) {
                var_r29 = arg1;
            }
            temp_r3_3 = fn_8_4E694(arg0, var_r29);
            temp_f2 = M2C_FIELD(arg0, f32 *, 0xC0);
            temp_f0 = M2C_FIELD(temp_r3_3, f32 *, 0x14);
            temp_f5 = M2C_FIELD(arg0, f32 *, 0xC8);
            temp_f3 = M2C_FIELD(temp_r3_3, f32 *, 8);
            temp_f4 = M2C_FIELD(temp_r3_3, f32 *, 0xC);
            temp_f8 = M2C_FIELD(arg0, f32 *, 0xBC);
            temp_f7 = temp_f2 * temp_f3;
            temp_f12 = M2C_FIELD(temp_r3_3, f32 *, 0x10);
            temp_f11 = M2C_FIELD(arg0, f32 *, 0xC4);
            temp_f6 = temp_f2 * temp_f4;
            temp_f9 = M2C_FIELD(temp_r3_3, f32 *, 0);
            temp_f3_2 = temp_f5 * temp_f3;
            temp_f10 = M2C_FIELD(temp_r3_3, f32 *, 4);
            temp_f2_2 = temp_f5 * temp_f4;
            temp_f4_2 = (temp_f8 * temp_f12) + (temp_f2 * temp_f0);
            temp_f5_2 = M2C_FIELD(arg0, f32 *, 0xCC);
            temp_f1 = M2C_FIELD(arg0, f32 *, 0xD0);
            temp_f31 = (temp_f8 * temp_f9) + temp_f7;
            temp_f30 = (temp_f8 * temp_f10) + temp_f6;
            temp_f28 = (temp_f11 * temp_f9) + temp_f3_2;
            temp_f27 = (temp_f11 * temp_f10) + temp_f2_2;
            temp_r3_4 = fn_8_4E378(arg0, var_r29, temp_f1, temp_f2_2, temp_f3_2, temp_f4_2, temp_f5_2, temp_f6, temp_f7, temp_f8, temp_f9, temp_f10, temp_f11, temp_f12);
            temp_f2_3 = M2C_FIELD(temp_r3_4, f32 *, 0);
            sp8 = M2C_FIELD(arg0, f32 *, 0xD4) * temp_f2_3;
            sp18 = (M2C_FIELD(arg0, f32 *, 0xE4) * temp_f2_3) + M2C_FIELD(temp_r3_4, f32 *, 0x10);
            temp_f2_4 = M2C_FIELD(temp_r3_4, f32 *, 4);
            spC = M2C_FIELD(arg0, f32 *, 0xD8) * temp_f2_4;
            sp1C = (M2C_FIELD(arg0, f32 *, 0xE8) * temp_f2_4) + M2C_FIELD(temp_r3_4, f32 *, 0x14);
            temp_f2_5 = M2C_FIELD(temp_r3_4, f32 *, 8);
            sp10 = M2C_FIELD(arg0, f32 *, 0xDC) * temp_f2_5;
            sp20 = (M2C_FIELD(arg0, f32 *, 0xEC) * temp_f2_5) + M2C_FIELD(temp_r3_4, f32 *, 0x18);
            temp_f2_6 = M2C_FIELD(temp_r3_4, f32 *, 0xC);
            sp14 = M2C_FIELD(arg0, f32 *, 0xE0) * temp_f2_6;
            sp24 = (M2C_FIELD(arg0, f32 *, 0xF0) * temp_f2_6) + M2C_FIELD(temp_r3_4, f32 *, 0x1C);
            temp_f0_2 = M2C_FIELD(temp_r31, f32 *, 0x18);
            temp_f2_7 = M2C_FIELD(temp_r31, f32 *, 0x10);
            sp28 = (temp_f31 * temp_f2_7) + (temp_f30 * temp_f0_2);
            temp_f0_3 = M2C_FIELD(temp_r31, f32 *, 0x1C);
            temp_f4_3 = M2C_FIELD(temp_r31, f32 *, 0x14);
            sp2C = (temp_f31 * temp_f4_3) + (temp_f30 * temp_f0_3);
            temp_f0_4 = M2C_FIELD(temp_r31, f32 *, 0x24);
            temp_f4_4 = M2C_FIELD(temp_r31, f32 *, 0x20);
            temp_f3_3 = temp_f30 * temp_f0_4;
            sp30 = (temp_f28 * temp_f2_7) + (temp_f27 * temp_f0_2);
            temp_f2_8 = (temp_f31 * temp_f4_4) + temp_f3_3;
            sp34 = (temp_f28 * temp_f4_3) + (temp_f27 * temp_f0_3);
            temp_f1_2 = temp_f5_2 + temp_f4_2 + temp_f2_8;
            sp38 = temp_f1_2;
            sp3C = temp_f1 + ((temp_f11 * temp_f12) + (temp_f5 * temp_f0)) + ((temp_f28 * temp_f4_4) + (temp_f27 * temp_f0_4));
            temp_r3_5 = M2C_FIELD(arg0, void **, 0xF8);
            M2C_FIELD(M2C_FIELD(temp_r3_5, void **, 4), M2C_UNK (**)(void *, s32, u32, f32 *, f32 *, f32, f32, f32, f32), 0x24)(temp_r3_5, M2C_FIELD(arg0, s32 *, 0xF4), temp_r3_2, &sp28, &sp8, temp_f1_2, temp_f2_8, temp_f3_3, temp_f4_4);
        }
    }
}
