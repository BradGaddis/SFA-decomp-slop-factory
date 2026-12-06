#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA270;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern void *__restrict lbl_803861D8;
extern void *__restrict lbl_803861E0;
extern const f32 lbl_803894F0;
extern f32 lbl_803894F4;
extern const f32 lbl_803894FC;

void fn_800D9878(f32 *, u8 *, u8 *);

void fn_800D9E0C(u8 *arg0, u8 *arg1, f32 *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp[21];
    f32 *var_r4;
    register f32 temp_f0;
    register f32 temp_f0_2;
    register f32 temp_f1;
    register f32 temp_f2;
    register f32 temp_f2_2;
    register f32 temp_f2_3;
    register f32 temp_f2_4;

    register f32 temp_f4;
    register f32 temp_f4_2;
    register f32 temp_f5;
    register f32 temp_f5_2;
    register f32 temp_f6;
    register f32 temp_f6_2;
    register f32 temp_f6_3;
    register f32 temp_f6_4;
    register f32 temp_f7;
    register f32 temp_f7_2;
    register f32 temp_f7_3;
    register f32 temp_f8;
    register f32 temp_f8_2;
    f32 temp_r3;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f2;
    f32 var_f8;
    f32 var_f9;
    u8 var_r3;
    f64 temp_f3;

    var_r3 = 0;
    if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70) != 0) {
        if (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0) {
            var_r3 = 1;
        }
    }
    if (var_r3 != 0) {
        fn_800D9878(&sp[9], arg0, arg1);
        sp[15] = sp[9];
        sp[16] = sp[10];
        sp[17] = sp[11];
        fn_800D9878(&sp[6], arg0, arg1 + 1);
        {
            f32 ax, ay, az, bx, by, bz;
            az = sp[15] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x08) + sp[16] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18) + sp[17] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28) + M2C_FIELD(&lbl_802FA2B0, f32 *, 0x38);
            bz = sp[6] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x08) + sp[7] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18) + sp[8] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28) + M2C_FIELD(&lbl_802FA2B0, f32 *, 0x38);
            ay = sp[15] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x04) + sp[16] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14) + sp[17] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24) + M2C_FIELD(&lbl_802FA2B0, f32 *, 0x34);
            by = sp[6] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x04) + sp[7] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14) + sp[8] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24) + M2C_FIELD(&lbl_802FA2B0, f32 *, 0x34);
            ax = sp[15] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x00) + sp[16] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10) + sp[17] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20) + M2C_FIELD(&lbl_802FA2B0, f32 *, 0x30);
            bx = sp[6] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x00) + sp[7] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10) + sp[8] * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20) + M2C_FIELD(&lbl_802FA2B0, f32 *, 0x30);
            sp[17] = az;
            sp[20] = bz;
            sp[16] = ay;
            sp[19] = by;
            sp[15] = ax;
            sp[18] = bx;
        }
        var_f0 = lbl_803894F4 + farg0;
    } else {
        var_f0 = farg1 * ((f32) M2C_FIELD(lbl_803861D8, u16 *, 0x4E) / lbl_803894FC);
        temp_f5_2 = var_f0 - farg0;
        temp_f2 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * temp_f5_2;
        temp_f6_2 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * temp_f5_2;
        temp_f7 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * temp_f5_2;
        sp[15] = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) + temp_f2;
        sp[16] = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) + temp_f6_2;
        sp[17] = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) + temp_f7;
        sp[18] = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) - temp_f2;
        sp[19] = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) - temp_f6_2;
        sp[20] = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) - temp_f7;
    }
    var_f8 = 0.0f;
    temp_f7_2 = M2C_FIELD(&lbl_802FA270, f32 *, 0x2C) * sp[17];
    if (temp_f7_2 != var_f8) {
        var_f8 = ((M2C_FIELD(&lbl_802FA270, f32 *, 0) * sp[15]) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x20) * sp[17])) / temp_f7_2;
        var_f9 = ((M2C_FIELD(&lbl_802FA270, f32 *, 0x14) * sp[16]) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x24) * sp[17])) / temp_f7_2;
    } else {
        var_f9 = var_f8;
    }
    var_f2 = 0.0f;
    temp_f7_3 = M2C_FIELD(&lbl_802FA270, f32 *, 0x2C) * sp[20];
    if (temp_f7_3 != var_f2) {
        var_f2 = ((M2C_FIELD(&lbl_802FA270, f32 *, 0) * sp[18]) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x20) * sp[20])) / temp_f7_3;
        var_f1_2 = ((M2C_FIELD(&lbl_802FA270, f32 *, 0x14) * sp[19]) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x24) * sp[20])) / temp_f7_3;
    } else {
        var_f1_2 = var_f2;
    }
    if ((f32) farg0 <= var_f0) {
        var_r4 = &sp[3];
        sp[5] = lbl_803894F0;
        sp[3] = var_f8 - var_f2;
        sp[4] = var_f1_2 - var_f9;
    } else {
        var_r4 = &sp[0];
        sp[2] = lbl_803894F0;
        sp[0] = var_f2 - var_f8;
        sp[1] = var_f9 - var_f1_2;
    }
    {
        typedef struct { f32 x, y, z; } V3;
        *(V3 *) (void *) &sp[12] = *(V3 *) (void *) var_r4;
    }
    temp_f0 = (sp[12] * sp[12]) + (sp[13] * sp[13]);
    if (temp_f0 != lbl_803894F0) {
        temp_f3 = (f64) farg0 * __frsqrte(temp_f0);
        sp[12] = (f32) ((f64) sp[12] * temp_f3);
        sp[13] = (f32) ((f64) sp[13] * temp_f3);
        sp[14] = (f32) ((f64) sp[14] * temp_f3);
    } else {
        sp[13] = lbl_803894F0;
        sp[14] = lbl_803894F0;
        sp[12] = (f32) (f64) farg0;
    }
    temp_f8 = sp[12];
    temp_f6_3 = sp[13];
    temp_f1 = -temp_f8;
    temp_f2_2 = temp_f8 + sp[15];
    temp_f0_2 = -temp_f6_3;
    temp_f4 = temp_f6_3 + sp[16];
    M2C_FIELD(arg2, f32 *, 0xC) = temp_f2_2;
    M2C_FIELD(arg2, f32 *, 0) = temp_f2_2;
    M2C_FIELD(arg2, f32 *, 0x10) = temp_f4;
    M2C_FIELD(arg2, f32 *, 4) = temp_f4;
    M2C_FIELD(arg2, f32 *, 0x14) = sp[17];
    M2C_FIELD(arg2, f32 *, 8) = sp[17];
    sp[12] = temp_f1;
    temp_f2_3 = M2C_FIELD(arg2, f32 *, 0) + temp_f6_3;
    sp[13] = temp_f0_2;
    M2C_FIELD(arg2, f32 *, 0) = temp_f2_3;
    M2C_FIELD(arg2, f32 *, 4) = (f32) (M2C_FIELD(arg2, f32 *, 4) - temp_f8);
    temp_f6_4 = (f32) (f64) temp_f0_2;
    M2C_FIELD(arg2, f32 *, 0xC) = (f32) (M2C_FIELD(arg2, f32 *, 0xC) - temp_f6_3);
    temp_f4_2 = temp_f6_4 + sp[19];
    sp[13] = -temp_f6_4;
    temp_f8_2 = (f32) (f64) temp_f1;
    M2C_FIELD(arg2, f32 *, 0x10) = (f32) (M2C_FIELD(arg2, f32 *, 0x10) + temp_f8);
    temp_f2_4 = temp_f8_2 + sp[18];
    M2C_FIELD(arg2, f32 *, 0x24) = temp_f2_4;
    M2C_FIELD(arg2, f32 *, 0x18) = temp_f2_4;
    M2C_FIELD(arg2, f32 *, 0x28) = temp_f4_2;
    M2C_FIELD(arg2, f32 *, 0x1C) = temp_f4_2;
    M2C_FIELD(arg2, f32 *, 0x2C) = sp[20];
    M2C_FIELD(arg2, f32 *, 0x20) = sp[20];
    sp[12] = -temp_f8_2;
    M2C_FIELD(arg2, f32 *, 0x18) = (f32) (M2C_FIELD(arg2, f32 *, 0x18) + temp_f6_4);
    M2C_FIELD(arg2, f32 *, 0x1C) = (f32) (M2C_FIELD(arg2, f32 *, 0x1C) - temp_f8_2);
    M2C_FIELD(arg2, f32 *, 0x24) = (f32) (M2C_FIELD(arg2, f32 *, 0x24) - temp_f6_4);
    M2C_FIELD(arg2, f32 *, 0x28) = (f32) (M2C_FIELD(arg2, f32 *, 0x28) + temp_f8_2);
}
