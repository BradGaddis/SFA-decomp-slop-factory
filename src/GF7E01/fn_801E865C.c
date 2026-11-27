#include "types.h"

extern const f32 lbl_8021C020;

void fn_801E865C(f32 *m, f32 *out) {
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f13;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;

    temp_f6 = m[1];
    temp_f7 = m[3];
    temp_f0 = m[5];
    temp_f9 = m[6];
    temp_f2 = temp_f6 * temp_f7;
    temp_f27 = temp_f6 * temp_f0;
    temp_f5 = m[0];
    temp_f8 = m[4];
    temp_f13 = m[2];
    temp_f11 = m[8];
    temp_f10 = m[7];
    temp_f3 = temp_f5 * temp_f8;
    temp_f25 = temp_f5 * temp_f0;
    temp_f26 = temp_f13 * temp_f7;
    temp_f30 = temp_f13 * temp_f8;
    temp_f4 = ((temp_f10 * temp_f26) + ((temp_f11 * temp_f3) + (temp_f9 * temp_f27))) - ((temp_f9 * temp_f30) + ((temp_f10 * temp_f25) + (temp_f11 * temp_f2)));
    out[0] = lbl_8021C020 * (((temp_f8 * temp_f11) - (temp_f0 * temp_f10)) / temp_f4);
    out[1] = lbl_8021C020 * (-((temp_f6 * temp_f11) - (temp_f13 * temp_f10)) / temp_f4);
    out[2] = lbl_8021C020 * ((temp_f27 - temp_f30) / temp_f4);
    out[3] = lbl_8021C020 * (-((temp_f7 * temp_f11) - (temp_f0 * temp_f9)) / temp_f4);
    out[4] = lbl_8021C020 * (((temp_f5 * temp_f11) - (temp_f13 * temp_f9)) / temp_f4);
    out[5] = lbl_8021C020 * (-(temp_f25 - temp_f26) / temp_f4);
    out[6] = lbl_8021C020 * (((temp_f7 * temp_f10) - (temp_f8 * temp_f9)) / temp_f4);
    out[7] = lbl_8021C020 * (-((temp_f5 * temp_f10) - (temp_f6 * temp_f9)) / temp_f4);
    out[8] = lbl_8021C020 * ((temp_f3 - temp_f2) / temp_f4);
}
