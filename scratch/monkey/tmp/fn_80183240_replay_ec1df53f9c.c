#include "types.h"

extern void *lbl_80386AF0;
extern const f32 lbl_8038AEF0;
extern f32 lbl_8038AEF4;
extern const f32 lbl_8038AEF8;
extern f32 lbl_8038AEFC;
extern const f32 lbl_8038AF00;
extern f32 lbl_8038AF04;
extern const f32 lbl_8038AF08;
extern const f32 lbl_8038AF0C;
extern const f32 lbl_8038AF10;
extern f32 lbl_8038AF14;
extern f32 lbl_8038AF18;
extern const f32 lbl_8038AF1C;

u32 fn_80183240(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    u16 temp_r0;
    u16 temp_r4;
    u8 *temp_r3;
    u8 *temp_r3_10;
    u8 *temp_r3_11;
    u8 *temp_r3_12;
    u8 *temp_r3_13;
    u8 *temp_r3_14;
    u8 *temp_r3_15;
    u8 *temp_r3_16;
    u8 *temp_r3_17;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_8;
    u8 *temp_r3_9;
    u32 phi_r31;
    f32 phi_f31;
    u16 phi_r0;
    f32 phi_f30;
    f32 phi_f29;

    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    phi_r31 = arg1;
    __typeof__(fn_801FF5C8((lbl_8038AEF8 * farg0) / lbl_8038AEFC)) __m2c_bw1;
    if ((farg0 == lbl_8038AEF0) || (farg0 > lbl_8038AEF4)) {
        phi_r31 = 0U;
    }
    __m2c_bw1 = (fn_801FF5C8((lbl_8038AEF8 * farg0) / lbl_8038AEFC));
    temp_f4 = (f32) (*( f64 *)(void *)&__m2c_bw1);
    switch (phi_r31) {
    case 1:
        phi_f31 = lbl_8038AF00 * temp_f4;
        phi_f30 = lbl_8038AF04;
        phi_f29 = lbl_8038AEF0;
        break;
    case 2:
        temp_f2 = lbl_8038AF08 - temp_f4;
        phi_f31 = -temp_f4 / temp_f2;
        phi_f30 = lbl_8038AF08 / temp_f2;
        phi_f29 = lbl_8038AEF0;
        break;
    case 3:
        temp_f2_2 = lbl_8038AF08 - temp_f4;
        phi_f31 = lbl_8038AEF0;
        phi_f30 = -temp_f4 / temp_f2_2;
        phi_f29 = lbl_8038AF08 / temp_f2_2;
        break;
    case 4:
        temp_f3 = lbl_8038AF08 - temp_f4;
        temp_f3_2 = temp_f3 * temp_f3;
        phi_f31 = (temp_f4 * (temp_f4 - lbl_8038AF0C)) / temp_f3_2;
        phi_f30 = lbl_8038AF0C / temp_f3_2;
        phi_f29 = lbl_8038AF10 / temp_f3_2;
        break;
    case 5:
        temp_f5 = lbl_8038AF08 - temp_f4;
        temp_f4_2 = temp_f5 * temp_f5;
        phi_f31 = (lbl_8038AF14 * temp_f4) / temp_f4_2;
        phi_f30 = (lbl_8038AF18 * (lbl_8038AF08 + temp_f4)) / temp_f4_2;
        phi_f29 = lbl_8038AF14 / temp_f4_2;
        break;
    case 6:
        temp_f5_2 = lbl_8038AF08 - temp_f4;
        temp_f5_3 = temp_f5_2 * temp_f5_2;
        phi_f31 = lbl_8038AF08 - ((lbl_8038AF0C * temp_f4 * temp_f4) / temp_f5_3);
        phi_f30 = (lbl_8038AF18 * temp_f4) / temp_f5_3;
        phi_f29 = lbl_8038AF1C / temp_f5_3;
        break;
    default:
        phi_f31 = lbl_8038AF08;
        phi_f30 = lbl_8038AEF0;
        phi_f29 = lbl_8038AEF0;
        break;
    }
    temp_r0 = 0x1F - CLZ(arg0);
    phi_r0 = temp_r0;
    if (temp_r0 > 7U) {
        phi_r0 = 0U;
    }
    temp_r4 = ((phi_r0 * 0x10) & 0xFFF0) + 0x604;
    if ((u32) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 1) > (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        fn_8018199C();
    }
    temp_r3_2 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_2 + 1);
    *temp_r3_2 = 0x10;
    if ((void *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 2) > (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        fn_8018199C();
    }
    temp_r3_3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_3 + 1);
    *temp_r3_3 = 0;
    temp_r3_4 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_4 + 1);
    *temp_r3_4 = 2;
    if ((void *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 2) > (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        fn_8018199C();
    }
    sp10 = phi_f31;
    temp_r3_5 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_5 + 1);
    *temp_r3_5 = (u8) (temp_r4 >> 8U);
    temp_r3_6 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_6 + 1);
    *temp_r3_6 = (u8) temp_r4;
    if ((void *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4) > (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        fn_8018199C();
    }
    temp_r3_7 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_7 + 1);
    *temp_r3_7 = (u8) ((*( u32 *)(void *)&(sp10)) >> 0x18U);
    spC = phi_f30;
    temp_r3_8 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_8 + 1);
    *temp_r3_8 = (u8) ((*( u32 *)(void *)&(sp10)) >> 0x10U);
    temp_r3_9 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_9 + 1);
    *temp_r3_9 = (u8) ((*( u32 *)(void *)&(sp10)) >> 8U);
    temp_r3_10 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_10 + 1);
    *temp_r3_10 = (*( u8 *)(void *)&(sp10));
    if ((void *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4) > (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        fn_8018199C();
    }
    temp_r3_11 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_11 + 1);
    *temp_r3_11 = (u8) ((*( u32 *)(void *)&(spC)) >> 0x18U);
    sp8 = phi_f29;
    temp_r3_12 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_12 + 1);
    *temp_r3_12 = (u8) ((*( u32 *)(void *)&(spC)) >> 0x10U);
    temp_r3_13 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_13 + 1);
    *temp_r3_13 = (u8) ((*( u32 *)(void *)&(spC)) >> 8U);
    temp_r3_14 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_14 + 1);
    *temp_r3_14 = (*( u8 *)(void *)&(spC));
    if ((void *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4) > (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        fn_8018199C();
    }
    temp_r3_15 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_15 + 1);
    *temp_r3_15 = (u8) ((*( u32 *)(void *)&(sp8)) >> 0x18U);
    temp_r3_16 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_16 + 1);
    *temp_r3_16 = (u8) ((*( u32 *)(void *)&(sp8)) >> 0x10U);
    temp_r3_17 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_17 + 1);
    *temp_r3_17 = (u8) ((*( u32 *)(void *)&(sp8)) >> 8U);
    temp_r3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3 + 1);
    *temp_r3 = (*( u8 *)(void *)&(sp8));
    return (u32) temp_r3;
}