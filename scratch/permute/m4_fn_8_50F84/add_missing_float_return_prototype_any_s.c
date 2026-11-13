#include "types.h"

void *fn_8_4E378(void *, void *, f32, f32, f32, f32, f32, f32, f32, f32); /* extern */
void *fn_8_4E694(void *, void *);                   /* extern */

void fn_8_50F84(void *arg0, void *arg1, void *arg2) {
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
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    s32 temp_r31;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r6;
    void *var_r30;

    if ((void *) M2C_FIELD(arg0, void **, 0xF8) == NULL) {
        goto block_4;
    }
    var_r30 = arg2;
    temp_r6 = M2C_FIELD(arg0, void **, 0x20);
    temp_r31 = (int) (M2C_FIELD(temp_r6, u8 ***, 0) + M2C_FIELD(M2C_FIELD(temp_r6, s32 *, 0x20) + ((M2C_FIELD(arg1, s32 *, 8) * 8) + 4), M2C_UNK *, 0));
    if (var_r30 != NULL) {
        goto block_3;
    }
    var_r30 = arg1;
block_3:
    temp_r3 = fn_8_4E694(arg0, var_r30);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xC0);
    temp_f2 = M2C_FIELD(temp_r3, f32 *, 8);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0xBC);
    temp_f8 = M2C_FIELD(temp_r3, f32 *, 0);
    sp28 = (temp_f3 * temp_f8) + (temp_f1 * temp_f2);
    temp_f6 = M2C_FIELD(temp_r3, f32 *, 0xC);
    temp_f7 = M2C_FIELD(temp_r3, f32 *, 4);
    sp2C = (temp_f3 * temp_f7) + (temp_f1 * temp_f6);
    temp_f4 = M2C_FIELD(temp_r3, f32 *, 0x14);
    temp_f5 = M2C_FIELD(temp_r3, f32 *, 0x10);
    sp38 = M2C_FIELD(arg0, f32 *, 0xCC) + ((temp_f3 * temp_f5) + (temp_f1 * temp_f4));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0xC8);
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0xC4);
    temp_f2_2 = (temp_f3_2 * temp_f8) + (temp_f0 * temp_f2);
    sp30 = temp_f2_2;
    sp34 = (temp_f3_2 * temp_f7) + (temp_f0 * temp_f6);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0xD0);
    sp3C = temp_f1_2 + ((temp_f3_2 * temp_f5) + (temp_f0 * temp_f4));
    /* add `extern f32 fn_8_4E378(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_8_4E378(arg0, var_r30, temp_f1_2, temp_f2_2, temp_f3_2, temp_f4, temp_f5, temp_f6, temp_f7, temp_f8);
    temp_f2_3 = M2C_FIELD(temp_r3_2, f32 *, 0);
    sp8 = M2C_FIELD(arg0, f32 *, 0xD4) * temp_f2_3;
    sp18 = (M2C_FIELD(arg0, f32 *, 0xE4) * temp_f2_3) + M2C_FIELD(temp_r3_2, f32 *, 0x10);
    temp_f2_4 = M2C_FIELD(temp_r3_2, f32 *, 4);
    spC = M2C_FIELD(arg0, f32 *, 0xD8) * temp_f2_4;
    sp1C = (M2C_FIELD(arg0, f32 *, 0xE8) * temp_f2_4) + M2C_FIELD(temp_r3_2, f32 *, 0x14);
    temp_f2_5 = M2C_FIELD(temp_r3_2, f32 *, 8);
    sp10 = M2C_FIELD(arg0, f32 *, 0xDC) * temp_f2_5;
    sp20 = (M2C_FIELD(arg0, f32 *, 0xEC) * temp_f2_5) + M2C_FIELD(temp_r3_2, f32 *, 0x18);
    temp_f2_6 = M2C_FIELD(temp_r3_2, f32 *, 0xC);
    sp14 = M2C_FIELD(arg0, f32 *, 0xE0) * temp_f2_6;
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0xF0);
    sp24 = (temp_f1_3 * temp_f2_6) + M2C_FIELD(temp_r3_2, f32 *, 0x1C);
    temp_r3_3 = M2C_FIELD(arg0, void **, 0xF8);
    M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 4), M2C_UNK (**)(void *, s32, void *, s32, s32, f32 *, f32 *, f32, f32), 0x28)(temp_r3_3, M2C_FIELD(arg0, s32 *, 0xF4), arg0, temp_r31, temp_r31 + 0x1C, &sp28, &sp8, temp_f1_3, temp_f2_6);
block_4:
    return;
}
