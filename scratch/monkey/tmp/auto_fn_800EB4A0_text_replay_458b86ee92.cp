#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800135E8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_803897F8;
extern "C" f32 lbl_803897FC;
extern "C" const f32 lbl_80389800;

extern "C" u32 fn_800EB4A0(u32 arg0) {
    f32 sp44;
    f32 sp40;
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
    u16 sp14;
    s32 sp10;
    s32 sp8;
    f32 *var_r28;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f2;
    f32 var_f2_2;
    s32 var_r23;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r4_3;
    s32 var_r4_4;
    s32 var_r8;
    u32 *temp_r3;
    u32 *temp_r4_2;
    u32 var_r0;
    u8 *var_r30;
    u8 *var_r3_4;
    u8 temp_r0;
    u8 temp_r0_10;
    u8 temp_r0_11;
    u8 temp_r0_12;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r0_9;
    u8 temp_r4;
    u8 temp_r6;
    u8 var_r3;
    u8 var_r4;
    u8 var_r4_2;
    u8 var_r5;
    void **var_r26;
    void *temp_r7;
    u8 *var_r24;
    u8 *var_r25;
    u8 *var_r27;
    u8 *var_r29;
    u8 *var_r7;

    u8 *spC;
    u8 *unksp12;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x3A) == 0) {
        goto block_55;
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x48);
    if (temp_r0 == 0) {
        goto block_3;
    }
    var_r30 = (unsigned char *) (arg0 + ((temp_r0 * 4) & 0x3FC));
    goto block_4;
block_3:
    var_r30 = (u8 *) 0;
block_4:
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x49);
    if (temp_r0_2 == 0) {
        goto block_6;
    }
    var_r25 = (unsigned char *) (arg0 + ((temp_r0_2 * 4) & 0x3FC));
    goto block_7;
block_6:
    var_r25 = (u8 *) 0;
block_7:
    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x4A);
    if (temp_r0_3 == 0) {
        goto block_9;
    }
    var_r24 = (unsigned char *) (arg0 + ((temp_r0_3 * 4) & 0x3FC));
    goto block_10;
block_9:
    var_r24 = (u8 *) 0;
block_10:
    temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x4C);
    if (temp_r0_4 == 0) {
        goto block_12;
    }
    var_r26 = (void **) (arg0 + ((temp_r0_4 * 4) & 0x3FC));
    goto block_13;
block_12:
    var_r26 = (void **) 0;
block_13:
    temp_r0_5 = M2C_FIELD(arg0, u8 *, 0x4D);
    if (temp_r0_5 == 0) {
        goto block_15;
    }
    var_r27 = (unsigned char *) (arg0 + ((temp_r0_5 * 4) & 0x3FC));
    goto block_16;
block_15:
    var_r27 = (u8 *) 0;
block_16:
    temp_r0_6 = M2C_FIELD(arg0, u8 *, 0x4E);
    if (temp_r0_6 == 0) {
        goto block_18;
    }
    var_r29 = (unsigned char *) (arg0 + ((temp_r0_6 * 4) & 0x3FC));
    goto block_19;
block_18:
    var_r29 = (u8 *) 0;
block_19:
    temp_r0_7 = M2C_FIELD(arg0, u8 *, 0x4F);
    if (temp_r0_7 == 0) {
        goto block_21;
    }
    var_r28 = (float *) (arg0 + ((temp_r0_7 * 4) & 0x3FC));
    goto block_22;
block_21:
    var_r28 = (f32 *) 0;
block_22:
    var_r23 = 0;
    goto loop_53;
block_23:
    if ((u8) *var_r30 == 0) {
        goto block_52;
    }
    temp_r3 = M2C_FIELD(var_r29, u32 **, 0);
    var_r4 = 0;
    if (temp_r3 == NULL) {
        goto block_27;
    }
    if ((u32) *temp_r3 != (u32) M2C_FIELD(var_r29, u32 *, 4)) {
        goto block_27;
    }
    var_r4 = 1;
block_27:
    if (var_r4 == 0) {
        goto block_34;
    }
    temp_f3 = *var_r28;
    var_f2 = lbl_803897F8;
    if (!(temp_f3 < var_f2)) {
        goto block_33;
    }
    temp_f0 = (M2C_FIELD(arg0, f32 *, 0x40) * lbl_80385B08) + temp_f3;
    if (!(temp_f0 > var_f2)) {
        goto block_31;
    }
    goto block_32;
block_31:
    var_f2 = temp_f0;
block_32:
    *var_r28 = var_f2;
    M2C_FIELD(var_r27, s8 *, 3) = (s8) (lbl_803897FC * *var_r28);
block_33:
    temp_r7 = *var_r26;
    temp_f10 = M2C_FIELD(temp_r7, f32 *, 0x30);
    sp18 = M2C_FIELD(temp_r7, f32 *, 0);
    sp1C = M2C_FIELD(temp_r7, f32 *, 4);
    sp20 = M2C_FIELD(temp_r7, f32 *, 8);
    sp24 = M2C_FIELD(temp_r7, f32 *, 0x10);
    sp28 = M2C_FIELD(temp_r7, f32 *, 0x14);
    sp2C = M2C_FIELD(temp_r7, f32 *, 0x18);
    sp30 = M2C_FIELD(temp_r7, f32 *, 0x20);
    sp34 = M2C_FIELD(temp_r7, f32 *, 0x24);
    sp38 = M2C_FIELD(temp_r7, f32 *, 0x28);
    sp3C = temp_f10;
    sp40 = M2C_FIELD(temp_r7, f32 *, 0x34);
    sp44 = M2C_FIELD(temp_r7, f32 *, 0x38);
    M2C_FIELD(var_r25, f32 *, 0) = (f32) temp_f10;
    M2C_FIELD(var_r25, f32 *, 4) = sp40;
    M2C_FIELD(var_r25, f32 *, 8) = sp44;
    fn_800135E8((s32) &sp18, (s32) &sp8, 4, 0);
    sp10 = sp8;
    M2C_FIELD(var_r24, s16 *, 0) = (s16) sp10;
    M2C_FIELD(var_r24, s16 *, 2) = (short) (unksp12);
    sp14 = (unsigned short) (spC);
    M2C_FIELD(var_r24, u16 *, 4) = (unsigned short) (spC);
    goto block_52;
block_34:
    temp_f3_2 = *var_r28;
    var_f2_2 = lbl_80389800;
    if (!(temp_f3_2 > var_f2_2)) {
        goto block_39;
    }
    temp_f0_2 = -((M2C_FIELD(arg0, f32 *, 0x44) * lbl_80385B08) - temp_f3_2);
    if (!(temp_f0_2 < var_f2_2)) {
        goto block_37;
    }
    goto block_38;
block_37:
    var_f2_2 = temp_f0_2;
block_38:
    *var_r28 = var_f2_2;
    M2C_FIELD(var_r27, s8 *, 3) = (s8) (lbl_803897FC * *var_r28);
block_39:
    if (lbl_80389800 != *var_r28) {
        goto block_52;
    }
    var_r3 = 0;
    ((s32)0);
    if ((f32) var_r23 != lbl_80389800) {
        goto block_43;
    }
    ((s32)0);
    if ((f32) var_r23 != (f32) (M2C_FIELD(arg0, u8 *, 0x3B) - 1)) {
        goto block_43;
    }
    var_r3 = 1;
block_43:
    if (var_r3 == 0) {
        goto block_52;
    }
    temp_r0_8 = M2C_FIELD(arg0, u8 *, 0x48);
    if (temp_r0_8 == 0) {
        goto block_46;
    }
    var_r3_2 = arg0 + ((temp_r0_8 * 4) & 0x3FC);
    goto block_47;
block_46:
    var_r3_2 = 0;
block_47:
    if ((u8) M2C_FIELD(var_r3_2 + var_r23, M2C_UNK *, 0) == 0) {
        goto block_52;
    }
    M2C_FIELD(arg0, u8 *, 0x3C) = (u8) (M2C_FIELD(arg0, u8 *, 0x3C) - 1);
    temp_r0_9 = M2C_FIELD(arg0, u8 *, 0x48);
    if (temp_r0_9 == 0) {
        goto block_50;
    }
    var_r3_3 = arg0 + ((temp_r0_9 * 4) & 0x3FC);
    goto block_51;
block_50:
    var_r3_3 = 0;
block_51:
    M2C_FIELD(var_r3_3 + var_r23, M2C_UNK *, 0) = 0;
block_52:
    var_r29 += 8;
    var_r28 += 4;
    var_r27 += 4;
    var_r26 += 4;
    var_r25 += 0xC;
    var_r24 += 6;
    var_r23 += 1;
    var_r30 += 1;
loop_53:
    if (var_r23 < (s32) M2C_FIELD(arg0, u8 *, 0x3B)) {
        goto block_23;
    }
    goto block_85;
block_55:
    temp_r4 = M2C_FIELD(arg0, u8 *, 0x4E);
    if (temp_r4 == 0) {
        goto block_57;
    }
    var_r0 = arg0 + ((temp_r4 * 4) & 0x3FC);
    goto block_58;
block_57:
    var_r0 = 0U;
block_58:
    if (var_r0 == 0U) {
        goto block_85;
    }
    temp_r0_10 = M2C_FIELD(arg0, u8 *, 0x48);
    if (temp_r0_10 == 0) {
        goto block_61;
    }
    var_r3_4 = (unsigned char *) (arg0 + ((temp_r0_10 * 4) & 0x3FC));
    goto block_62;
block_61:
    var_r3_4 = (u8 *) 0;
block_62:
    if (temp_r4 == 0) {
        goto block_64;
    }
    var_r7 = (unsigned char *) (arg0 + ((temp_r4 * 4) & 0x3FC));
    goto block_65;
block_64:
    var_r7 = (u8 *) 0;
block_65:
    var_r8 = 0;
    goto loop_84;
block_66:
    if ((u8) *var_r3_4 == 0) {
        goto block_83;
    }
    temp_r4_2 = M2C_FIELD(var_r7, u32 **, 0);
    var_r5 = 0;
    if (temp_r4_2 == NULL) {
        goto block_70;
    }
    if ((u32) *temp_r4_2 != (u32) M2C_FIELD(var_r7, u32 *, 4)) {
        goto block_70;
    }
    var_r5 = 1;
block_70:
    if (var_r5 != 0) {
        goto block_83;
    }
    var_r4_2 = 0;
    ((s32)0);
    if ((f32) var_r8 != lbl_80389800) {
        goto block_74;
    }
    ((s32)0);
    if ((f32) var_r8 != (f32) (temp_r6 - 1)) {
        goto block_74;
    }
    var_r4_2 = 1;
block_74:
    if (var_r4_2 == 0) {
        goto block_83;
    }
    temp_r0_11 = M2C_FIELD(arg0, u8 *, 0x48);
    if (temp_r0_11 == 0) {
        goto block_77;
    }
    var_r4_3 = arg0 + ((temp_r0_11 * 4) & 0x3FC);
    goto block_78;
block_77:
    var_r4_3 = 0;
block_78:
    if ((u8) M2C_FIELD(var_r4_3 + var_r8, M2C_UNK *, 0) == 0) {
        goto block_83;
    }
    M2C_FIELD(arg0, u8 *, 0x3C) = (u8) (M2C_FIELD(arg0, u8 *, 0x3C) - 1);
    temp_r0_12 = M2C_FIELD(arg0, u8 *, 0x48);
    if (temp_r0_12 == 0) {
        goto block_81;
    }
    var_r4_4 = arg0 + ((temp_r0_12 * 4) & 0x3FC);
    goto block_82;
block_81:
    var_r4_4 = 0;
block_82:
    M2C_FIELD(var_r4_4 + var_r8, M2C_UNK *, 0) = 0;
block_83:
    var_r7 += 8;
    var_r8 += 1;
    var_r3_4 += 1;
loop_84:
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x3B);
    if (var_r8 < (s32) temp_r6) {
        goto block_66;
    }
block_85:
    return (u32) M2C_FIELD(arg0, u8 *, 0x3C);
}
