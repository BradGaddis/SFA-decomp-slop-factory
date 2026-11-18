#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021D1B0;

void fn_8001475C(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
    return;
}

u32 fn_800147C0(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, void *arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;

    temp_f8 = M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0) = temp_f8;
    temp_f7 = M2C_FIELD(arg1, f32 *, 0xC);
    temp_f5 = -M2C_FIELD(arg1, f32 *, 0x28);
    temp_f6 = M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 4) = temp_f7;
    temp_f0 = M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 8) = temp_f6;
    temp_f3 = M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0xC) = temp_f0;
    temp_f4 = M2C_FIELD(arg1, f32 *, 0x1C);
    temp_f9 = -M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x10) = temp_f3;
    M2C_FIELD(arg0, f32 *, 0x14) = temp_f4;
    temp_f5_2 = M2C_FIELD(arg1, f32 *, 8);
    temp_f10 = -M2C_FIELD(arg1, f32 *, 0x2C);
    temp_f4_2 = M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x18) = temp_f5_2;
    temp_f3_2 = M2C_FIELD(arg1, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x1C) = temp_f4_2;
    M2C_FIELD(arg0, f32 *, 0x20) = temp_f3_2;
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) ((temp_f10 * temp_f5_2) + ((temp_f9 * temp_f8) + (temp_f5 * temp_f0)));
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) ((temp_f10 * temp_f4_2) + ((temp_f9 * temp_f7) + (temp_f5 * temp_f3)));
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) ((temp_f10 * temp_f3_2) + ((temp_f9 * temp_f6) + (temp_f5 * temp_f4)));
    return (u32) arg0;
}

void fn_80014854(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(&lbl_8021D1B0, f32 *, 0x2C);
    return;
}

u32 fn_800148BC(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, void *arg0, void *arg1, void *arg2) {
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f11_4;
    f32 temp_f11_5;
    f32 temp_f11_6;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f13_4;
    f32 temp_f13_5;
    f32 temp_f13_6;
    f32 temp_f1;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f64 temp_f0;
    f64 temp_f2;
    f64 temp_f4;
    f64 temp_f6;
    f64 temp_f7;

    M2C_ERROR(/* unknown instruction: mtspr GQR0, $r0 */);
    temp_f0 = M2C_FIELD(arg1, f64 *, 0);
    temp_f1 = M2C_FIELD(arg1, f32 *, 8);
    temp_f2 = M2C_FIELD(arg1, f64 *, 0x10);
    temp_f3 = M2C_FIELD(arg1, f32 *, 0x18);
    temp_f4 = M2C_FIELD(arg1, f64 *, 0x20);
    temp_f5 = M2C_FIELD(arg1, f32 *, 0x28);
    temp_f6 = M2C_FIELD(arg1, f64 *, 0x30);
    temp_f7 = M2C_FIELD(arg1, f64 *, 0x38);
    temp_f8 = M2C_PS_MERGE00(M2C_FIELD(arg2, f32 *, 0), M2C_FIELD(arg2, f32 *, 0x10));
    temp_f9 = M2C_PS_MERGE00(M2C_FIELD(arg2, f32 *, 0x20), M2C_FIELD(arg2, f32 *, 0x30));
    temp_f11 = (temp_f1 * temp_f9) + ((f32) temp_f0 * temp_f8);
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f11 + temp_f11);
    temp_f13 = (temp_f3 * temp_f9) + ((f32) temp_f2 * temp_f8);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f13 + temp_f13);
    temp_f11_2 = (temp_f5 * temp_f9) + ((f32) temp_f4 * temp_f8);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (temp_f11_2 + temp_f11_2);
    temp_f13_2 = ((f32) temp_f7 * temp_f9) + ((f32) temp_f6 * temp_f8);
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (temp_f13_2 + temp_f13_2);
    temp_f8_2 = M2C_PS_MERGE00(M2C_FIELD(arg2, f32 *, 4), M2C_FIELD(arg2, f32 *, 0x14));
    temp_f9_2 = M2C_PS_MERGE00(M2C_FIELD(arg2, f32 *, 0x24), M2C_FIELD(arg2, f32 *, 0x34));
    temp_f11_3 = (temp_f1 * temp_f9_2) + ((f32) temp_f0 * temp_f8_2);
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f11_3 + temp_f11_3);
    temp_f13_3 = (temp_f3 * temp_f9_2) + ((f32) temp_f2 * temp_f8_2);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_f13_3 + temp_f13_3);
    temp_f11_4 = (temp_f5 * temp_f9_2) + ((f32) temp_f4 * temp_f8_2);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (temp_f11_4 + temp_f11_4);
    temp_f13_4 = ((f32) temp_f7 * temp_f9_2) + ((f32) temp_f6 * temp_f8_2);
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (temp_f13_4 + temp_f13_4);
    temp_f8_3 = M2C_PS_MERGE00(M2C_FIELD(arg2, f32 *, 8), M2C_FIELD(arg2, f32 *, 0x18));
    temp_f9_3 = M2C_PS_MERGE00(M2C_FIELD(arg2, f32 *, 0x28), M2C_FIELD(arg2, f32 *, 0x38));
    temp_f11_5 = (temp_f1 * temp_f9_3) + ((f32) temp_f0 * temp_f8_3);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f11_5 + temp_f11_5);
    temp_f13_5 = (temp_f3 * temp_f9_3) + ((f32) temp_f2 * temp_f8_3);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (temp_f13_5 + temp_f13_5);
    temp_f11_6 = (temp_f5 * temp_f9_3) + ((f32) temp_f4 * temp_f8_3);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (temp_f11_6 + temp_f11_6);
    temp_f13_6 = ((f32) temp_f7 * temp_f9_3) + ((f32) temp_f6 * temp_f8_3);
    temp_f7_2 = M2C_PS_MERGE10(temp_f7, temp_f7);
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (temp_f13_6 + temp_f13_6);
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, f32 *, 0x3C) = temp_f7_2;
    return (u32) arg0;
}