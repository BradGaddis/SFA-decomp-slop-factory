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
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    u16 temp_r4;
    u16 var_r0;
    u32 var_r31;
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

    var_r31 = arg1;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    __typeof__(fn_801FF5C8((lbl_8038AEF8 * farg0) / lbl_8038AEFC)) __m2c_bw1;
    if (farg0 == lbl_8038AEF0) {
        goto block_2;
    }
    if (!(farg0 > lbl_8038AEF4)) {
        goto block_3;
    }
block_2:
    var_r31 = 0;
block_3:
    __m2c_bw1 = (fn_801FF5C8((lbl_8038AEF8 * farg0) / lbl_8038AEFC));
    temp_f4 = (f32) (*( f64 *)(void *)&__m2c_bw1);
    if (var_r31 > 6U) {
        goto block_11;
    }
    switch (var_r31);                               /* jump table: jumptable_80295DB8 */
case 1:
    var_f30 = lbl_8038AF04;
    var_f31 = lbl_8038AF00 * temp_f4;
    var_f29 = lbl_8038AEF0;
    goto block_12;
case 2:
    var_f29 = lbl_8038AEF0;
    temp_f2 = lbl_8038AF08 - temp_f4;
    var_f31 = -temp_f4 / temp_f2;
    var_f30 = lbl_8038AF08 / temp_f2;
    goto block_12;
case 3:
    var_f31 = lbl_8038AEF0;
    temp_f2_2 = lbl_8038AF08 - temp_f4;
    var_f30 = -temp_f4 / temp_f2_2;
    var_f29 = lbl_8038AF08 / temp_f2_2;
    goto block_12;
case 4:
    temp_f3 = lbl_8038AF08 - temp_f4;
    temp_f3_2 = temp_f3 * temp_f3;
    var_f30 = lbl_8038AF0C / temp_f3_2;
    var_f31 = (temp_f4 * (temp_f4 - lbl_8038AF0C)) / temp_f3_2;
    var_f29 = lbl_8038AF10 / temp_f3_2;
    goto block_12;
case 5:
    temp_f5 = lbl_8038AF08 - temp_f4;
    temp_f4_2 = temp_f5 * temp_f5;
    var_f31 = (lbl_8038AF14 * temp_f4) / temp_f4_2;
    var_f30 = (lbl_8038AF18 * (lbl_8038AF08 + temp_f4)) / temp_f4_2;
    var_f29 = lbl_8038AF14 / temp_f4_2;
    goto block_12;
case 6:
    temp_f5_2 = lbl_8038AF08 - temp_f4;
    temp_f5_3 = temp_f5_2 * temp_f5_2;
    var_f30 = (lbl_8038AF18 * temp_f4) / temp_f5_3;
    var_f29 = lbl_8038AF1C / temp_f5_3;
    var_f31 = lbl_8038AF08 - ((lbl_8038AF0C * temp_f4 * temp_f4) / temp_f5_3);
    goto block_12;
case 0:
block_11:
    var_f30 = lbl_8038AEF0;
    var_f31 = lbl_8038AF08;
    var_f29 = var_f30;
block_12:
    var_r0 = 0x1F - CLZ(arg0);
    if (var_r0 <= 7U) {
        goto block_14;
    }
    var_r0 = 0;
block_14:
    temp_r4 = ((var_r0 * 0x10) & 0xFFF0) + 0x604;
    if ((u32) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 1) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_16;
    }
    fn_8018199C();
block_16:
    temp_r3_2 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_2 + 1);
    *temp_r3_2 = 0x10;
    if ((void *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 2) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_18;
    }
    fn_8018199C();
block_18:
    temp_r3_3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_3 + 1);
    *temp_r3_3 = 0;
    temp_r3_4 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_4 + 1);
    *temp_r3_4 = 2;
    if ((void *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 2) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_20;
    }
    fn_8018199C();
block_20:
    sp10 = var_f31;
    temp_r3_5 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_5 + 1);
    *temp_r3_5 = (u8) (temp_r4 >> 8U);
    temp_r3_6 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_6 + 1);
    *temp_r3_6 = (u8) temp_r4;
    if ((void *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_22;
    }
    fn_8018199C();
block_22:
    temp_r3_7 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_7 + 1);
    *temp_r3_7 = (u8) ((*( u32 *)(void *)&(sp10)) >> 0x18U);
    spC = var_f30;
    temp_r3_8 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_8 + 1);
    *temp_r3_8 = (u8) ((*( u32 *)(void *)&(sp10)) >> 0x10U);
    temp_r3_9 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_9 + 1);
    *temp_r3_9 = (u8) ((*( u32 *)(void *)&(sp10)) >> 8U);
    temp_r3_10 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_10 + 1);
    *temp_r3_10 = (*( u8 *)(void *)&(sp10));
    if ((void *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_24;
    }
    fn_8018199C();
block_24:
    temp_r3_11 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_11 + 1);
    *temp_r3_11 = (u8) ((*( u32 *)(void *)&(spC)) >> 0x18U);
    sp8 = var_f29;
    temp_r3_12 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_12 + 1);
    *temp_r3_12 = (u8) ((*( u32 *)(void *)&(spC)) >> 0x10U);
    temp_r3_13 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_13 + 1);
    *temp_r3_13 = (u8) ((*( u32 *)(void *)&(spC)) >> 8U);
    temp_r3_14 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_14 + 1);
    *temp_r3_14 = (*( u8 *)(void *)&(spC));
    if ((void *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_26;
    }
    fn_8018199C();
block_26:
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