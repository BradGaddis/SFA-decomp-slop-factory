#include "types.h"

typedef struct S_fn_8015EA1C_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_fn_8015EA1C_0;
typedef struct S_fn_8015EA1C_1 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_fn_8015EA1C_1;
extern const f32 lbl_8038AB70;
extern u8 lbl_802FA0B0[];

void fn_8015EA1C(S_fn_8015EA1C_0 *arg0, S_fn_8015EA1C_1 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8) {
    f32 temp_f5;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;

    temp_f5 = arg1->f_004;
    temp_f8 = arg1->f_000;
    temp_f9 = arg1->f_008;
    temp_f8_2 = M2C_FIELD(lbl_802FA0B0, f32 *, 0x3C) + ((M2C_FIELD(lbl_802FA0B0, f32 *, 0x2C) * temp_f9) + ((M2C_FIELD(lbl_802FA0B0, f32 *, 0xC) * temp_f8) + (M2C_FIELD(lbl_802FA0B0, f32 *, 0x1C) * temp_f5)));
    if (temp_f8_2 != lbl_8038AB70) {
        arg0->f_000 = (M2C_FIELD(lbl_802FA0B0, f32 *, 0x30) + ((M2C_FIELD(lbl_802FA0B0, f32 *, 0x20) * temp_f9) + ((M2C_FIELD(lbl_802FA0B0, f32 *, 0) * temp_f8) + (M2C_FIELD(lbl_802FA0B0, f32 *, 0x10) * temp_f5)))) / temp_f8_2;
        arg0->f_004 = (M2C_FIELD(lbl_802FA0B0, f32 *, 0x34) + ((M2C_FIELD(lbl_802FA0B0, f32 *, 0x24) * temp_f9) + ((M2C_FIELD(lbl_802FA0B0, f32 *, 4) * temp_f8) + (M2C_FIELD(lbl_802FA0B0, f32 *, 0x14) * temp_f5)))) / temp_f8_2;
        arg0->f_008 = (M2C_FIELD(lbl_802FA0B0, f32 *, 0x38) + ((M2C_FIELD(lbl_802FA0B0, f32 *, 0x28) * temp_f9) + ((M2C_FIELD(lbl_802FA0B0, f32 *, 8) * temp_f8) + (M2C_FIELD(lbl_802FA0B0, f32 *, 0x18) * temp_f5)))) / temp_f8_2;
        return;
    }
    arg0->f_008 = lbl_8038AB70;
    arg0->f_004 = lbl_8038AB70;
    arg0->f_000 = lbl_8038AB70;
}
