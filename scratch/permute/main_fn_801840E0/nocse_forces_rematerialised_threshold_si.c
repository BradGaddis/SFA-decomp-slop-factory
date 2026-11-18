#include "types.h"
extern u32 lbl_80385AA8;
extern u8 *lbl_80386AF0;
extern u32 lbl_8038AEF0;
extern u32 lbl_8038AF08;
extern u32 lbl_8038AF24;
extern f64 lbl_8038AF28;
extern f64 lbl_8038AF30;
extern f64 lbl_8038AF38;


u32 fn_801840E0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1_4;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f1;
    f32 var_f7;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    s32 temp_r4;
    s32 var_r0;
    u16 temp_r4_2;
    u16 var_r0_2;
    u8 *temp_r3;
    u8 *temp_r3_10;
    u8 *temp_r3_11;
    u8 *temp_r3_12;
    u8 *temp_r3_13;
    u8 *temp_r3_14;
    u8 *temp_r3_15;
    u8 *temp_r3_16;
    u8 *temp_r3_17;
    u8 *temp_r3_18;
    u8 *temp_r3_19;
    u8 *temp_r3_20;
    u8 *temp_r3_21;
    u8 *temp_r3_22;
    u8 *temp_r3_23;
    u8 *temp_r3_24;
    u8 *temp_r3_25;
    u8 *temp_r3_26;
    u8 *temp_r3_27;
    u8 *temp_r3_28;
    u8 *temp_r3_29;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_8;
    u8 *temp_r3_9;

    temp_f6 = -farg1;
    temp_f5 = -farg0;
    temp_f0 = (*( f32 *)(u8 *)&(lbl_8038AEF0));
    temp_f31 = (*( f32 *)(u8 *)&(lbl_8038AF08)) - farg2;
    var_f7 = (temp_f31 * temp_f31) + ((temp_f5 * temp_f5) + (temp_f6 * temp_f6));
    if (temp_f0 == var_f7) {
        goto block_20;
    }
    if (!(var_f7 > temp_f0)) {
        goto block_3;
    }
    temp_f1 = __frsqrte(var_f7);
    temp_f1_2 = lbl_8038AF28 * temp_f1 * -(((f64) var_f7 * (temp_f1 * temp_f1)) - lbl_8038AF30);
    temp_f1_3 = lbl_8038AF28 * temp_f1_2 * -(((f64) var_f7 * (temp_f1_2 * temp_f1_2)) - lbl_8038AF30);
    var_f1 = (f32) ((f64) var_f7 * (lbl_8038AF28 * temp_f1_3 * -(((f64) var_f7 * (temp_f1_3 * temp_f1_3)) - lbl_8038AF30)));
    goto block_19;
block_3:
    if (!(var_f7 < lbl_8038AF38)) {
        goto block_5;
    }
    var_f1 = (*( f32 *)(u8 *)&(lbl_80385AA8));
    goto block_19;
block_5:
    sp8 = var_f7;
    temp_r4 = (*( s32 *)(u8 *)&(sp8)) & 0x7F800000;
    if (temp_r4 == 0x7F800000) {
        goto block_9;
    }
    keep the source, add -opt nocse so 0x7F800000 is reloaded per chain {
        goto block_15;
    }
    if (temp_r4 == 0) {
        goto block_12;
    }
    goto block_15;
block_9:
    if (!((*( s32 *)(u8 *)&(sp8)) & 0x7FFFFF)) {
        goto block_11;
    }
    var_r0 = 1;
    goto block_16;
block_11:
    var_r0 = 2;
    goto block_16;
block_12:
    if (!((*( s32 *)(u8 *)&(sp8)) & 0x7FFFFF)) {
        goto block_14;
    }
    var_r0 = 5;
    goto block_16;
block_14:
    var_r0 = 3;
    goto block_16;
block_15:
    var_r0 = 4;
block_16:
    if (var_r0 != 1) {
        goto block_18;
    }
    var_f1 = (*( f32 *)(u8 *)&(lbl_80385AA8));
    goto block_19;
block_18:
    var_f1 = var_f7;
block_19:
    var_f7 = (*( f32 *)(u8 *)&(lbl_8038AF08)) / var_f1;
block_20:
    temp_f1_4 = (*( f32 *)(u8 *)&(lbl_8038AF24));
    var_r0_2 = 0x1F - CLZ(arg0);
    temp_f27 = temp_f5 * var_f7;
    temp_f26 = temp_f6 * var_f7;
    temp_f25 = temp_f31 * var_f7;
    temp_f30 = temp_f1_4 * temp_f5;
    temp_f29 = temp_f1_4 * temp_f6;
    temp_f28 = temp_f1_4 * -farg2;
    if (var_r0_2 <= 7U) {
        goto block_22;
    }
    var_r0_2 = 0;
block_22:
    temp_r4_2 = ((var_r0_2 * 0x10) & 0xFFF0) + 0x60A;
    if ((u32) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 1) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_24;
    }
    fn_8018199C();
block_24:
    temp_r3_2 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_2 + 1);
    *temp_r3_2 = 0x10;
    if ((u32)((u8 *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 2)) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_26;
    }
    fn_8018199C();
block_26:
    temp_r3_3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_3 + 1);
    *temp_r3_3 = 0;
    temp_r3_4 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_4 + 1);
    *temp_r3_4 = 5;
    if ((u32)((u8 *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 2)) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_28;
    }
    fn_8018199C();
block_28:
    sp20 = temp_f30;
    temp_r3_5 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_5 + 1);
    *temp_r3_5 = (u8) (temp_r4_2 >> 8U);
    temp_r3_6 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_6 + 1);
    *temp_r3_6 = (u8) temp_r4_2;
    if ((u32)((u8 *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4)) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_30;
    }
    fn_8018199C();
block_30:
    temp_r3_7 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_7 + 1);
    *temp_r3_7 = (u8) ((*( u32 *)(u8 *)&(sp20)) >> 0x18U);
    sp1C = temp_f29;
    temp_r3_8 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_8 + 1);
    *temp_r3_8 = (u8) ((*( u32 *)(u8 *)&(sp20)) >> 0x10U);
    temp_r3_9 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_9 + 1);
    *temp_r3_9 = (u8) ((*( u32 *)(u8 *)&(sp20)) >> 8U);
    temp_r3_10 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_10 + 1);
    *temp_r3_10 = (u8) (*( u32 *)(u8 *)&(sp20));
    if ((u32)((u8 *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4)) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_32;
    }
    fn_8018199C();
block_32:
    temp_r3_11 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_11 + 1);
    *temp_r3_11 = (u8) ((*( u32 *)(u8 *)&(sp1C)) >> 0x18U);
    sp18 = temp_f28;
    temp_r3_12 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_12 + 1);
    *temp_r3_12 = (u8) ((*( u32 *)(u8 *)&(sp1C)) >> 0x10U);
    temp_r3_13 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_13 + 1);
    *temp_r3_13 = (u8) ((*( u32 *)(u8 *)&(sp1C)) >> 8U);
    temp_r3_14 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_14 + 1);
    *temp_r3_14 = (u8) (*( u32 *)(u8 *)&(sp1C));
    if ((u32)((u8 *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4)) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_34;
    }
    fn_8018199C();
block_34:
    temp_r3_15 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_15 + 1);
    *temp_r3_15 = (u8) ((*( u32 *)(u8 *)&(sp18)) >> 0x18U);
    sp14 = temp_f27;
    temp_r3_16 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_16 + 1);
    *temp_r3_16 = (u8) ((*( u32 *)(u8 *)&(sp18)) >> 0x10U);
    temp_r3_17 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_17 + 1);
    *temp_r3_17 = (u8) ((*( u32 *)(u8 *)&(sp18)) >> 8U);
    temp_r3_18 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_18 + 1);
    *temp_r3_18 = (u8) (*( u32 *)(u8 *)&(sp18));
    if ((u32)((u8 *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4)) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_36;
    }
    fn_8018199C();
block_36:
    temp_r3_19 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_19 + 1);
    *temp_r3_19 = (u8) ((*( u32 *)(u8 *)&(sp14)) >> 0x18U);
    sp10 = temp_f26;
    temp_r3_20 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_20 + 1);
    *temp_r3_20 = (u8) ((*( u32 *)(u8 *)&(sp14)) >> 0x10U);
    temp_r3_21 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_21 + 1);
    *temp_r3_21 = (u8) ((*( u32 *)(u8 *)&(sp14)) >> 8U);
    temp_r3_22 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_22 + 1);
    *temp_r3_22 = (u8) (*( u32 *)(u8 *)&(sp14));
    if ((u32)((u8 *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4)) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_38;
    }
    fn_8018199C();
block_38:
    temp_r3_23 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_23 + 1);
    *temp_r3_23 = (u8) ((*( u32 *)(u8 *)&(sp10)) >> 0x18U);
    spC = temp_f25;
    temp_r3_24 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_24 + 1);
    *temp_r3_24 = (u8) ((*( u32 *)(u8 *)&(sp10)) >> 0x10U);
    temp_r3_25 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_25 + 1);
    *temp_r3_25 = (u8) ((*( u32 *)(u8 *)&(sp10)) >> 8U);
    temp_r3_26 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_26 + 1);
    *temp_r3_26 = (u8) (*( u32 *)(u8 *)&(sp10));
    if ((u32)((u8 *) (M2C_FIELD(lbl_80386AF0, u8 **, 8) + 4)) <= (u32) M2C_FIELD(lbl_80386AF0, u32 *, 0xC)) {
        goto block_40;
    }
    fn_8018199C();
block_40:
    temp_r3_27 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_27 + 1);
    *temp_r3_27 = (u8) ((*( u32 *)(u8 *)&(spC)) >> 0x18U);
    temp_r3_28 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_28 + 1);
    *temp_r3_28 = (u8) ((*( u32 *)(u8 *)&(spC)) >> 0x10U);
    temp_r3_29 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_29 + 1);
    *temp_r3_29 = (u8) ((*( u32 *)(u8 *)&(spC)) >> 8U);
    temp_r3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
    M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3 + 1);
    *temp_r3 = (u8) (*( u32 *)(u8 *)&(spC));
    return (u32) temp_r3;
}
