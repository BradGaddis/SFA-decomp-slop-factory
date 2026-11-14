#include "types.h"

typedef struct S_fn_801891D4_0 {
    s32 f_000;
} S_fn_801891D4_0;
extern const f32 lbl_8038AF80;
extern const f32 lbl_8038AF84;
extern const f32 lbl_8038AF88;
extern s32 lbl_80386AF0;

void fn_801891D4(S_fn_801891D4_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f6;
    f32 temp_f9;
    f32 var_f2;
    s8 *temp_r3;
    s8 *temp_r3_2;
    s8 *temp_r3_3;
    s8 *temp_r3_4;
    s8 *temp_r3_5;
    s8 *temp_r3_6;
    s8 *temp_r3_7;
    s8 *temp_r3_8;
    s8 *temp_r3_9;

    var_f2 = farg1;
    if (arg0 == NULL) {
        var_f2 -= lbl_8038AF80;
    }
    temp_r3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    temp_f9 = farg2 * lbl_8038AF80;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3 + 1);
    temp_f6 = lbl_8038AF84 * farg5;
    *temp_r3 = 0x10;
    sp1C = temp_f9;
    temp_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp18 = -farg3 * lbl_8038AF80;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_2 + 2);
    *temp_r3_2 = 5;
    sp14 = temp_f6 - (lbl_8038AF84 * farg4);
    temp_r3_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp10 = lbl_8038AF88 + (farg0 + temp_f9);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_3 + 2);
    *temp_r3_3 = 0x101A;
    spC = lbl_8038AF88 + ((farg3 * lbl_8038AF80) + var_f2);
    temp_r3_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp8 = temp_f6;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_4 + 4);
    *temp_r3_4 = sp1C;
    temp_r3_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_5 + 4);
    *temp_r3_5 = sp18;
    temp_r3_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_6 + 4);
    *temp_r3_6 = sp14;
    temp_r3_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_7 + 4);
    *temp_r3_7 = sp10;
    temp_r3_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_8 + 4);
    *temp_r3_8 = spC;
    temp_r3_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_9 + 4);
    *temp_r3_9 = sp8;
}