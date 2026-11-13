#include "types.h"

extern void *lbl_80386068;
extern void *lbl_80386118;
extern const f32 lbl_80388FE8;
extern f32 lbl_80389038;

u32 fn_800B4690(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 spC;
    s32 sp8;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *var_r29;
    M2C_UNK *var_r31;
    M2C_UNK *var_r3;
    M2C_UNK *var_r6;
    M2C_UNK *var_r6_2;
    M2C_UNK *var_r6_3;
    M2C_UNK *var_r6_4;
    s32 var_r3_2;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r7_4;
    s32 var_r8_4;
    u16 temp_r9;
    u16 var_ctr_2;
    u16 var_ctr_3;
    u16 var_ctr_4;
    u16 var_r4;
    u32 temp_r4;
    u32 var_ctr;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r3;
    u8 *var_r5;
    u8 *var_r8;
    u8 *var_r8_2;
    u8 *var_r8_3;

    var_r7 = 0;
    var_r5 = lbl_80386118;
    var_r3 = (int *) (var_r5 + 0x40);
    temp_r0 = M2C_FIELD(var_r5, u8 *, 0x68);
    var_r6 = var_r3;
    var_r8 = var_r5;
    goto loop_6;
block_1:
    temp_r4 = M2C_FIELD(var_r8, u32 *, 0x58);
    var_r31 = (int *) (*var_r6);
    var_ctr = temp_r4;
    if (temp_r4 <= 0U) {
        goto block_5;
    }
loop_2:
    if ((s32) M2C_FIELD(var_r31, u16 *, 4) != (s32) (u16) arg1) {
        goto block_4;
    }
    goto block_8;
block_4:
    var_r31 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_2;
    }
block_5:
    var_r8 += 4;
    var_r7 += 1;
    var_r6 += 4;
loop_6:
    if (var_r7 < (s32) temp_r0) {
        goto block_1;
    }
    var_r31 = NULL;
block_8:
    if ((M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 0x4C) == NULL) {
        goto block_61;
    }
    var_r4 = M2C_FIELD(arg0, u16 *, 0x38);
    if ((s32) var_r4 == 8) {
        goto block_51;
    }
    if ((s32) var_r4 >= 8) {
        goto block_14;
    }
    if ((s32) var_r4 == 6) {
        goto block_50;
    }
    if ((s32) var_r4 >= 6) {
        goto block_15;
    }
    goto block_51;
block_14:
    if ((s32) var_r4 >= 0xD) {
        goto block_51;
    }
block_15:
    var_r6_2 = var_r3;
    var_r8_2 = var_r5;
    var_r7_2 = 0;
    goto loop_21;
block_16:
    var_r4 = (u16) M2C_FIELD(var_r8_2, s32 *, 0x58);
    var_r29 = (int *) (*var_r6_2);
    var_ctr_2 = var_r4;
    if (var_r4 <= 0U) {
        goto block_20;
    }
loop_17:
    var_r4 = M2C_FIELD(var_r29, u16 *, 4);
    if ((s32) var_r4 != (s32) (u16) arg1) {
        goto block_19;
    }
    goto block_23;
block_19:
    var_r29 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_17;
    }
block_20:
    var_r8_2 += 4;
    var_r7_2 += 1;
    var_r6_2 += 4;
loop_21:
    if (var_r7_2 < (s32) temp_r0) {
        goto block_16;
    }
    var_r29 = NULL;
block_23:
    if (var_r29 == NULL) {
        goto block_46;
    }
    temp_r9 = M2C_FIELD(var_r29, u16 *, 6);
    if (temp_r9 == 0) {
        goto block_33;
    }
    var_r6_3 = var_r3;
    var_r8_3 = var_r5;
    var_r7_3 = 0;
    goto loop_31;
block_26:
    var_r4 = (u16) M2C_FIELD(var_r8_3, s32 *, 0x58);
    var_r29 = (int *) (*var_r6_3);
    var_ctr_3 = var_r4;
    if (var_r4 <= 0U) {
        goto block_30;
    }
loop_27:
    var_r4 = M2C_FIELD(var_r29, u16 *, 4);
    if ((s32) var_r4 != (s32) temp_r9) {
        goto block_29;
    }
    goto block_33;
block_29:
    var_r29 += 0x20;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_27;
    }
block_30:
    var_r8_3 += 4;
    var_r7_3 += 1;
    var_r6_3 += 4;
loop_31:
    if (var_r7_3 < (s32) temp_r0) {
        goto block_26;
    }
    var_r29 = NULL;
block_33:
    if (var_r29 == NULL) {
        goto block_46;
    }
    var_r8_4 = 0;
    goto loop_42;
block_35:
    var_r4 = (u16) M2C_FIELD(var_r5, s32 *, 0x58);
    var_r7_4 = 0;
    var_r6_4 = (int *) (*var_r3);
    var_ctr_4 = var_r4;
    if (var_r4 <= 0U) {
        goto block_41;
    }
loop_36:
    var_r4 = M2C_FIELD(var_r6_4, u16 *, 4);
    if ((s32) var_r4 != (s32) M2C_FIELD(var_r29, u16 *, 4)) {
        goto block_40;
    }
    if (&sp8 == NULL) {
        goto block_39;
    }
    sp8 = var_r8_4;
block_39:
    spC = var_r7_4;
    goto block_43;
block_40:
    var_r7_4 += 1;
    var_r6_4 += 0x20;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_36;
    }
block_41:
    var_r5 += 4;
    var_r8_4 += 1;
    var_r3 += 4;
loop_42:
    if (var_r8_4 < (s32) temp_r0) {
        goto block_35;
    }
block_43:
    if ((s16) M2C_FIELD(var_r29, s16 *, 0x12) != 0) {
        goto block_45;
    }
    var_r3_2 = -1;
    goto block_47;
block_45:
    var_r3_2 = fn_801FBB0C(M2C_FIELD(var_r29, s32 *, 0) + (strlen(M2C_FIELD(var_r29, s32 *, 0), (s32) var_r4) - 2));
    goto block_47;
block_46:
    var_r3_2 = -1;
block_47:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x80) == var_r3_2) {
        goto block_49;
    }
    M2C_FIELD(arg0, u16 *, 0x38) = 5U;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80388FE8;
    goto block_51;
block_49:
    M2C_FIELD(arg0, u16 *, 0x38) = (u16) M2C_FIELD(var_r31, u8 *, 0xA);
    goto block_51;
block_50:
    M2C_FIELD(arg0, u16 *, 0x38) = 1U;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80388FE8;
block_51:
    var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
    if (var_r3 == NULL) {
        goto block_62;
    }
    temp_r0_2 = M2C_FIELD(var_r3, u8 *, 0xD);
    if (temp_r0_2 == 5) {
        goto block_62;
    }
    if (temp_r0_2 == 0) {
        goto block_62;
    }
    M2C_FIELD(arg0, f32 *, 0x6C) = (f32) lbl_80388FE8;
    if (fn_800C3AB8(M2C_FIELD(lbl_80386068, s32 *, 0x3C)) != 0U) {
        goto block_56;
    }
    fn_800C3AF8(M2C_FIELD(lbl_80386068, s32 *, 0x3C));
block_56:
    temp_r4_2 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
    temp_r0_3 = M2C_FIELD(temp_r4_2, u8 *, 0xD);
    if (temp_r0_3 == 5) {
        goto block_60;
    }
    if (temp_r0_3 == 0) {
        goto block_60;
    }
    temp_r3 = M2C_FIELD(temp_r4_2, u8 *, 0xE);
    if (temp_r3 >= 0xFFU) {
        goto block_60;
    }
    M2C_FIELD(temp_r4_2, u8 *, 0xE) = (u8) (temp_r3 + 1);
block_60:
    temp_r4_3 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
    M2C_FIELD(temp_r4_3, f32 *, 0x18) = (f32) (s8) M2C_FIELD(temp_r4_3, u8 *, 0xC);
    var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
    M2C_FIELD(var_r3, u8 *, 0xD) = 4U;
    goto block_62;
block_61:
    M2C_FIELD(arg0, u16 *, 0x38) = 1U;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80388FE8;
block_62:
    M2C_FIELD(var_r31, s8 *, 0xD) = 2;
    M2C_FIELD(var_r31, f32 *, 0x18) = (f32) lbl_80389038;
    M2C_FIELD(var_r31, f32 *, 0x14) = (f32) lbl_80389038;
    M2C_FIELD(arg0, M2C_UNK **, 0x4C) = var_r31;
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) lbl_80388FE8;
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) lbl_80388FE8;
    return (u32) var_r3;
}
