#include "types.h"

__declspec(section ".data") extern u8 lbl_8021CA30;
__declspec(section ".data") extern M2C_UNK lbl_802986F0;
__declspec(section ".data") extern M2C_UNK lbl_80298858;
__declspec(section ".data") extern M2C_UNK lbl_80298958;
extern f32 lbl_80385AAC;
extern f64 lbl_80385AB8;

f64 fn_801F2A4C(u8 *arg0, s32 arg1) {
    u16 sp1C8;
    s32 sp1C4;
    s32 sp1C0;
    s32 sp1BC;
    s32 sp1B8;
    s32 sp1B4;
    s32 sp1B0;
    s32 sp1AC;
    s32 sp1A8;
    u8 sp1A5;
    u8 sp1A4;
    s32 sp1A0;
    u8 sp179;
    s8 sp178;
    s16 sp176;
    s8 sp174;
    u16 sp170;
    s32 sp16C;
    s32 sp168;
    s32 sp164;
    s32 sp160;
    s32 sp15C;
    s32 sp158;
    s32 sp154;
    s32 sp150;
    f32 __m2c_bw1;
    u8 *sp14A;
    u8 *sp14D;
    u8 *unksp1C;
    u8 *unksp1A2;
    u8 *unksp39;
    u8 *unksp14;
    u8 *unksp2C;
    u8 *sp140;
    u8 *sp13C;
    u8 *sp138;
    u8 *sp134;
    u8 *sp130;
    u8 *sp12C;
    u8 *sp128;
    u8 *sp124;
    u8 *sp120;
    u8 *sp144;
    u8 *unksp34;
    u8 *sp11E;
    u8 *sp121;
    u8 *unkspC;
    u8 *spC8;
    u8 *spF4;
    u8 *spF2;
    u8 *spC9;
    u8 *spF5;
    u8 *spA4;
    u8 *spA0;
    u8 *sp9C;
    u8 *unksp24;
    u8 *spC6;
    u8 *sp9D;
    u8 *spC0;
    u8 *spBC;
    u8 *spB8;
    u8 *spB4;
    u8 *spB0;
    u8 *spAC;
    u8 *spA8;
    u8 *sp9A;
    u8 *sp44;
    u8 *sp70;
    u8 *sp6E;
    u8 *sp45;
    u8 *sp71;
    u8 *sp42;
    u8 sp14C;                                       /* compiler-managed */
    s16 sp148;                                      /* compiler-managed */
    s16 sp11C;
    M2C_UNK spF0;
    M2C_UNK spC4;
    s16 sp98;
    M2C_UNK sp6C;
    M2C_UNK sp40;
    s32 sp3C;
    s32 sp38;
    f64 sp30;
    f64 sp28;                                       /* compiler-managed */
    f64 sp20;                                       /* compiler-managed */
    f64 sp18;
    f64 sp10;
    f64 sp8;
    M2C_UNK *var_r4_12;
    M2C_UNK *var_r4_16;
    M2C_UNK *var_r5_5;
    M2C_UNK *var_r5_7;
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f0_3;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 var_f1;
    s16 *var_r4_14;
    s16 *var_r5_3;
    s16 *var_r5_4;
    s16 var_ctr_5;
    s16 var_r31_2;
    s16 var_r4_4;
    s32 *var_r4_10;
    s32 *var_r4_6;
    s32 *var_r4_8;
    s32 *var_r5_6;
    s32 temp_r0_3;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r31;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_8;
    s32 temp_r4_3;
    s32 temp_r4_6;
    s32 var_ctr;
    s32 var_ctr_11;
    s32 var_ctr_13;
    s32 var_ctr_15;
    s32 var_ctr_17;
    s32 var_ctr_7;
    s32 var_ctr_9;
    s32 var_r0;
    s32 var_r0_10;
    s32 var_r0_12;
    s32 var_r0_14;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r0_6;
    s32 var_r0_7;
    s32 var_r0_8;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r3_6;
    s32 var_r3_7;
    s32 var_r6_2;
    s32 var_r8;
    s32 var_r9;
    s32 var_r9_2;
    s8 *var_r5_2;
    s8 var_r5;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_r4_3;
    u8 *temp_r0_4;
    u8 *var_r31;
    u8 *var_r3;
    u8 *var_r4_5;
    u8 *var_r6_3;
    u8 *var_r7;
    u8 *var_r8_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3_6;
    u8 temp_r3_7;
    u8 temp_r4_4;
    u8 temp_r4_5;
    u8 temp_r6;
    u8 temp_r7;
    u8 temp_r7_2;
    u8 temp_r7_3;
    u8 temp_r7_4;
    u8 temp_r7_5;
    u8 temp_r7_6;
    u8 temp_r8;
    u8 temp_r8_2;
    u8 temp_r8_3;
    u8 temp_r8_4;
    u8 temp_r8_5;
    u8 temp_r8_6;
    u8 var_ctr_10;
    u8 var_ctr_12;
    u8 var_ctr_14;
    u8 var_ctr_16;
    u8 var_ctr_6;
    u8 var_ctr_8;
    u8 var_r0_11;
    u8 var_r0_13;
    u8 var_r0_15;
    u8 var_r0_3;
    u8 var_r0_5;
    u8 var_r0_9;
    u8 var_r4;
    u8 var_r4_2;
    u8 var_r6;
    u8 *var_r4_11;
    u8 *var_r4_13;
    u8 *var_r4_15;
    u8 *var_r4_17;
    u8 *var_r4_7;
    u8 *var_r4_9;

    if ((u8) M2C_FIELD(arg0, u8 *, 4) != 0) {
        goto block_5;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0) != 0) {
        goto block_3;
    }
    goto block_4;
block_3:
block_4:
    return copysign((s32) arg0, arg1);
block_5:
    temp_r0 = M2C_FIELD(arg0, u8 *, 5);
    if ((s32) temp_r0 == 0x49) {
        goto block_15;
    }
    if ((s32) temp_r0 >= 0x49) {
        goto block_9;
    }
    if ((s32) temp_r0 == 0x30) {
        goto block_11;
    }
    goto block_41;
block_9:
    if ((s32) temp_r0 == 0x4E) {
        goto block_19;
    }
    goto block_41;
block_11:
    if ((s8) M2C_FIELD(arg0, u8 *, 0) != 0) {
        goto block_13;
    }
    goto block_14;
block_13:
block_14:
    return copysign((s32) arg0, arg1);
block_15:
    if ((s8) M2C_FIELD(arg0, u8 *, 0) != 0) {
        goto block_17;
    }
        goto block_75;
block_17:
block_18:
    return copysign((s32) &lbl_80385AAC, arg1);
block_19:
    sp3C = 0;
    sp38 = 0x7FF00000;
    if ((s8) M2C_FIELD(arg0, u8 *, 0) == 0) {
        goto block_21;
    }
    sp3C = 0;
    sp38 = 0x7FF00000 | 0x80000000;
block_21:
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 4);
    if (temp_r0_2 != 1) {
        goto block_23;
    }
    sp38 |= 0x80000;
    goto block_40;
block_23:
    var_r6 = temp_r0_2;
    var_r7 = (unsigned char *) (&unksp39);
    var_r8 = 0;
    var_r9 = 1;
    if ((s32) temp_r0_2 <= 0xE) {
        goto block_25;
    }
    var_r6 = 0xE;
block_25:
    var_r10 = 1;
    var_ctr = var_r6 - 1;
    if ((s32) var_r6 <= 1) {
        goto block_38;
    }
loop_26:
    temp_r6 = *(arg0 + (var_r10 + 5));
    if (!(*((u8 *)&lbl_80298858 + temp_r6) & 0x10)) {
        goto block_28;
    }
    var_r4 = temp_r6 - 0x30;
    goto block_32;
block_28:
    if ((s32) temp_r6 != -1) {
        goto block_30;
    }
    var_r4_2 = -1U;
    goto block_31;
block_30:
    var_r4_2 = *((u8 *)&lbl_80298958 + temp_r6);
block_31:
    var_r4 = var_r4_2 - 0x57;
block_32:
    if (var_r4 == 0) {
        goto block_34;
    }
    var_r8 = 1;
block_34:
    if (var_r9 == 0) {
        goto block_36;
    }
    *var_r7 |= var_r4;
    var_r7 += 1;
    goto block_37;
block_36:
    *var_r7 = (var_r4 * 0x10) & 0xF0;
block_37:
    var_r10 += 1;
    var_r9 = !var_r9;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_26;
    }
block_38:
    if (var_r8 != 0) {
        goto block_40;
    }
    sp38 |= 0x80000;
block_40:
    return (*( f64 *)(void *)&(sp38));
block_41:
    temp_r0_3 = (s32) M2C_FIELD(arg0, u8 *, 4);
    var_r31 = &sp1A5;
    *((s32 *) &sp1A4) = temp_r0_3;
    temp_r0_4 = &(&sp1A5)[temp_r0_3];
    var_r10_2 = M2C_FIELD(arg0, s32 *, 0x10);
    var_r9_2 = M2C_FIELD(arg0, s32 *, 0x14);
    var_r4_3 = temp_r0_4 - &sp1A5;
    var_r6_2 = M2C_FIELD(arg0, s32 *, 0x20);
    sp1A0 = (s32) M2C_FIELD(arg0, u8 *, 0);
    sp1A8 = M2C_FIELD(arg0, s32 *, 8);
    sp1AC = M2C_FIELD(arg0, s32 *, 0xC);
    *((s32 *) &sp1B0) = var_r10_2;
    sp1B4 = var_r9_2;
    sp1B8 = M2C_FIELD(arg0, s32 *, 0x18);
    sp1BC = M2C_FIELD(arg0, s32 *, 0x1C);
    sp1C0 = var_r6_2;
    sp1C4 = M2C_FIELD(arg0, s32 *, 0x24);
    sp1C8 = M2C_FIELD(arg0, u16 *, 0x28);
    if (&sp1A5 >= temp_r0_4) {
        goto block_47;
    }
    temp_r3 = var_r4_3 >> 3U;
    var_ctr_2 = temp_r3;
    if (temp_r3 == 0) {
        goto block_45;
    }
loop_43:
    M2C_FIELD(var_r31, u8 *, 0) -= 0x30;
    M2C_FIELD(var_r31, u8 *, 1) = (u8) (M2C_FIELD(var_r31, u8 *, 1) - 0x30);
    M2C_FIELD(var_r31, u8 *, 2) = (u8) (M2C_FIELD(var_r31, u8 *, 2) - 0x30);
    M2C_FIELD(var_r31, u8 *, 3) = (u8) (M2C_FIELD(var_r31, u8 *, 3) - 0x30);
    M2C_FIELD(var_r31, u8 *, 4) = (u8) (M2C_FIELD(var_r31, u8 *, 4) - 0x30);
    M2C_FIELD(var_r31, u8 *, 5) = (u8) (M2C_FIELD(var_r31, u8 *, 5) - 0x30);
    M2C_FIELD(var_r31, u8 *, 6) = (u8) (M2C_FIELD(var_r31, u8 *, 6) - 0x30);
    M2C_FIELD(var_r31, u8 *, 7) = (u8) (M2C_FIELD(var_r31, u8 *, 7) - 0x30);
    var_r31 += 8;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_43;
    }
    var_r4_3 &= 7;
    if (var_r4_3 == 0) {
        goto block_47;
    }
block_45:
    var_ctr_3 = var_r4_3;
loop_46:
    *var_r31 -= 0x30;
    var_r31 += 1;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_46;
    }
block_47:
    var_r8_2 = &sp1A5 + 1;
    var_r4_4 = (short) ((sp1A4 + unksp1A2) - 1);
    unksp1A2 = (unsigned char *) (var_r4_4);
    var_r31_2 = var_r4_4;
    sp30 = (f64) sp1A5;
    goto loop_59;
block_48:
    temp_r4 = temp_r0_4 - var_r8_2;
    var_r9_2 = 0;
    temp_r4_2 = temp_r4 >> 0x1FU;
    temp_r3_2 = (temp_r4 << 0x1D) - temp_r4_2;
    var_r10_2 = ((temp_r3_2 << 3) | (temp_r3_2 >> 0x1DU)) + temp_r4_2;
    if (var_r10_2 != 0) {
        goto block_50;
    }
    var_r10_2 = 8;
block_50:
    var_r4_4 = (s16) var_r10_2;
    if (var_r10_2 <= 0) {
        goto block_56;
    }
    temp_r3_3 = (u32) var_r10_2 >> 3U;
    var_ctr_4 = temp_r3_3;
    if (temp_r3_3 == 0) {
        goto block_54;
    }
loop_52:
    var_r6_2 = (s32) M2C_FIELD(var_r8_2, u8 *, 7);
    temp_r3_4 = (M2C_FIELD(var_r8_2, u8 *, 6) + ((M2C_FIELD(var_r8_2, u8 *, 5) + ((M2C_FIELD(var_r8_2, u8 *, 4) + ((M2C_FIELD(var_r8_2, u8 *, 3) + ((M2C_FIELD(var_r8_2, u8 *, 2) + ((M2C_FIELD(var_r8_2, u8 *, 1) + ((M2C_FIELD(var_r8_2, u8 *, 0) + (var_r9_2 * 0xA)) * 0xA)) * 0xA)) * 0xA)) * 0xA)) * 0xA)) * 0xA)) * 0xA;
    var_r8_2 += 8;
    var_r9_2 = var_r6_2 + temp_r3_4;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_52;
    }
    var_r4_4 &= 7;
    if (var_r4_4 == 0) {
        goto block_56;
    }
block_54:
    var_ctr_5 = var_r4_4;
loop_55:
    var_r6_2 = (s32) *var_r8_2;
    var_r8_2 += 1;
    var_r9_2 = var_r6_2 + (var_r9_2 * 0xA);
    var_ctr_5 -= 1;
    if (var_ctr_5 != 0) {
        goto loop_55;
    }
block_56:
    temp_f1 = sp30 * M2C_FIELD(((u8 *)&lbl_802986F0 + (var_r10_2 * 8)), f64 *, -8);
    temp_f0 = temp_f1 + (f64) var_r9_2;
    if ((u32) var_r9_2 == 0U) {
        goto block_58;
    }
    if ((f32) temp_f1 == (f32) temp_f0) {
        goto block_60;
    }
block_58:
    sp30 = temp_f0;
    var_r31_2 -= var_r10_2;
loop_59:
    if (var_r8_2 < temp_r0_4) {
        goto block_48;
    }
block_60:
    if (var_r31_2 >= 0) {
        goto block_62;
    }
    fn_801FFD40(-var_r31_2 ^ 0x80000000, (s32) var_r4_4, (s32) &lbl_802986F0, var_r6_2, 0x43300000, (s32) var_r8_2, var_r9_2, var_r10_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_f1 = sp30 / ((s32)0);
    goto block_63;
block_62:
    fn_801FFD40(var_r31_2 ^ 0x80000000, (s32) var_r4_4, (s32) &lbl_802986F0, var_r6_2, 0x43300000, (s32) var_r8_2, var_r9_2, var_r10_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_f1 = sp30 * ((s32)0);
block_63:
    sp30 = var_f1;
    __m2c_bw1 = (fn_801FF870((u32) var_r31_2, (f32) var_f1));
    temp_f1_2 = (*( f64 *)(void *)&__m2c_bw1);
    sp18 = temp_f1_2;
    temp_r4_3 = (*( s32 *)(void *)&(sp18));
    sp30 = temp_f1_2;
    temp_r3_5 = temp_r4_3 & 0x7FF00000;
    if (temp_r3_5 == 0x7FF00000) {
        goto block_67;
    }
    if (temp_r3_5 >= 0x7FF00000) {
    goto block_18;
    }
    if (temp_r3_5 == 0) {
        goto block_71;
    }
    goto block_75;
block_67:
    if (temp_r4_3 & 0xFFFFF) {
        goto block_69;
    }
    if (unksp1C == 0) {
        goto block_70;
    }
block_69:
    var_r0 = 1;
    goto block_76;
block_70:
    var_r0 = 2;
    goto block_76;
block_71:
    if (temp_r4_3 & 0xFFFFF) {
        goto block_73;
    }
    if (unksp1C == 0) {
        goto block_74;
    }
block_73:
    var_r0 = 5;
    goto block_76;
block_74:
    var_r0 = 3;
    goto block_76;
block_75:
    var_r0 = 4;
block_76:
    if (var_r0 != 2) {
        goto block_119;
    }
    var_r5 = 0;
    sp174 = 0;
    var_r6_3 = &lbl_8021CA30;
    sp176 = 0x134;
    goto loop_79;
block_78:
    temp_r4_4 = *var_r6_3;
    temp_r0_5 = var_r5 + 5;
    var_r6_3 += 1;
    var_r5 += 1;
    (&sp174)[temp_r0_5] = temp_r4_4 - 0x30;
loop_79:
    if (var_r5 >= 0x24) {
        goto block_81;
    }
    if ((s8) *var_r6_3 != 0) {
        goto block_78;
    }
block_81:
    temp_r3_6 = *var_r6_3;
    sp178 = var_r5;
    if ((s8) temp_r3_6 == 0) {
        goto block_95;
    }
    if ((s8) temp_r3_6 < 5) {
        goto block_95;
    }
    if ((s8) temp_r3_6 > 5) {
        goto block_89;
    }
    var_r3 = var_r6_3 + 1;
    goto loop_87;
block_85:
    if ((s8) temp_r4_5 != 0x30) {
        goto block_89;
    }
    var_r3 += 1;
loop_87:
    temp_r4_5 = *var_r3;
    if ((s8) temp_r4_5 != 0) {
        goto block_85;
    }
    if (!((u8) (&sp178)[var_r5] & 1)) {
        goto block_95;
    }
block_89:
    var_r4_5 = &M2C_FIELD(&(&sp179)[(u8) sp178], u8 *, -1);
loop_90:
    temp_r3_7 = *var_r4_5;
    if (temp_r3_7 >= 9U) {
        goto block_92;
    }
    *var_r4_5 = temp_r3_7 + 1;
    goto block_95;
block_92:
    if (var_r4_5 != &sp179) {
        goto block_94;
    }
    *var_r4_5 = 1;
    sp176 += 1;
    goto block_95;
block_94:
    *var_r4_5 = 0;
    var_r4_5 -= 1;
    goto loop_90;
block_95:
    if (sp179 != 0) {
        goto block_99;
    }
    if (sp1A5 == 0) {
        goto block_98;
    }
    var_r0_2 = 1;
    goto block_117;
block_98:
    var_r0_2 = 0;
    goto block_117;
block_99:
    if (sp1A5 != 0) {
        goto block_101;
    }
    var_r0_2 = 0;
    goto block_117;
block_101:
    if (sp176 != (u32) unksp1A2) {
        goto block_116;
    }
    var_r0_3 = (u8) sp178;
    if ((s32) (u8) sp178 <= (s32) sp1A4) {
        goto block_104;
    }
    var_r0_3 = sp1A4;
block_104:
    var_r4_6 = &sp1A0;
    var_r5_2 = &sp174;
    var_r3_2 = 0;
    var_ctr_6 = var_r0_3;
    if ((s32) var_r0_3 <= 0) {
        goto block_110;
    }
loop_105:
    temp_r7 = M2C_FIELD(var_r5_2, u8 *, 5);
    temp_r8 = M2C_FIELD(var_r4_6, u8 *, 5);
    if (temp_r7 >= temp_r8) {
        goto block_107;
    }
    var_r0_2 = 1;
    goto block_117;
block_107:
    if (temp_r8 >= temp_r7) {
        goto block_109;
    }
    var_r0_2 = 0;
    goto block_117;
block_109:
    var_r4_6 += 1;
    var_r5_2 += 1;
    var_r3_2 += 1;
    var_ctr_6 -= 1;
    if (var_ctr_6 != 0) {
        goto loop_105;
    }
block_110:
    if ((s32) var_r0_3 != (s32) (u8) sp178) {
        goto block_115;
    }
    var_r4_7 = (unsigned char *) (&sp1A0 + var_r3_2);
    var_ctr_7 = sp1A4 - var_r3_2;
    if (var_r3_2 >= (s32) sp1A4) {
        goto block_115;
    }
loop_112:
    if ((u8) M2C_FIELD(var_r4_7, u8 *, 5) == 0) {
        goto block_114;
    }
    var_r0_2 = 1;
    goto block_117;
block_114:
    var_r4_7 += 1;
    var_ctr_7 -= 1;
    if (var_ctr_7 != 0) {
        goto loop_112;
    }
block_115:
    var_r0_2 = 0;
    goto block_117;
block_116:
    var_r0_2 = (unsigned char *) sp176 < (unsigned char *) (u32) (unsigned char *) (u32) (unsigned char *) (u32) unksp1A2;
block_117:
    if (var_r0_2 != 0) {
        goto block_277;
    }
    sp30 = lbl_80385AB8;
block_119:
    fn_801F3C70((u32) &sp148, (f32) sp30);
    if (__equals_dec(&sp148, &sp1A0) != 0) {
        goto block_277;
    }
    if (sp14D != 0) {
        goto block_124;
    }
    if (sp1A5 == 0) {
        goto block_123;
    }
    var_r0_4 = 1;
    goto block_142;
block_123:
    var_r0_4 = 0;
    goto block_142;
block_124:
    if (sp1A5 != 0) {
        goto block_126;
    }
    var_r0_4 = 0;
    goto block_142;
block_126:
    if (sp14A != unksp1A2) {
        goto block_141;
    }
    var_r0_5 = sp14C;
    if ((s32) sp14C <= (s32) sp1A4) {
        goto block_129;
    }
    var_r0_5 = sp1A4;
block_129:
    var_r4_8 = &sp1A0;
    var_r5_3 = &sp148;
    var_r3_3 = 0;
    var_ctr_8 = var_r0_5;
    if ((s32) var_r0_5 <= 0) {
        goto block_135;
    }
loop_130:
    temp_r7_2 = M2C_FIELD(var_r5_3, u8 *, 5);
    temp_r8_2 = M2C_FIELD(var_r4_8, u8 *, 5);
    if (temp_r7_2 >= temp_r8_2) {
        goto block_132;
    }
    var_r0_4 = 1;
    goto block_142;
block_132:
    if (temp_r8_2 >= temp_r7_2) {
        goto block_134;
    }
    var_r0_4 = 0;
    goto block_142;
block_134:
    var_r4_8 += 1;
    var_r5_3 += 1;
    var_r3_3 += 1;
    var_ctr_8 -= 1;
    if (var_ctr_8 != 0) {
        goto loop_130;
    }
block_135:
    if ((s32) var_r0_5 != (s32) sp14C) {
        goto block_140;
    }
    var_r4_9 = (unsigned char *) (&sp1A0 + var_r3_3);
    var_ctr_9 = sp1A4 - var_r3_3;
    if (var_r3_3 >= (s32) sp1A4) {
        goto block_140;
    }
loop_137:
    if ((u8) M2C_FIELD(var_r4_9, u8 *, 5) == 0) {
        goto block_139;
    }
    var_r0_4 = 1;
    goto block_142;
block_139:
    var_r4_9 += 1;
    var_ctr_9 -= 1;
    if (var_ctr_9 != 0) {
        goto loop_137;
    }
block_140:
    var_r0_4 = 0;
    goto block_142;
block_141:
    var_r0_4 = sp14A < unksp1A2;
block_142:
    if (var_r0_4 == 0) {
        goto block_225;
    }
    sp28 = sp30;
    unksp2C += 1;
    sp28 = (*( s32 *)(void *)&(sp28)) + M2C_CARRY;
    temp_f1_3 = (*( f64 *)(void *)&(sp28));
    sp10 = temp_f1_3;
    temp_r4_6 = (*( s32 *)(void *)&(sp10));
    temp_r3_8 = temp_r4_6 & 0x7FF00000;
    if (temp_r3_8 == 0x7FF00000) {
        goto block_147;
    }
    if (temp_r3_8 >= 0x7FF00000) {
        goto block_155;
    }
    if (temp_r3_8 == 0) {
        goto block_151;
    }
    goto block_155;
block_147:
    if (temp_r4_6 & 0xFFFFF) {
        goto block_149;
    }
    if (unksp14 == 0) {
        goto block_150;
    }
block_149:
    var_r0_6 = 1;
    goto block_156;
block_150:
    var_r0_6 = 2;
    goto block_156;
block_151:
    if (temp_r4_6 & 0xFFFFF) {
        goto block_153;
    }
    if (unksp14 == 0) {
        goto block_154;
    }
block_153:
    var_r0_6 = 5;
    goto block_156;
block_154:
    var_r0_6 = 3;
    goto block_156;
block_155:
    var_r0_6 = 4;
block_156:
    if (var_r0_6 != 2) {
        goto block_158;
    }
    sp30 = temp_f1_3;
    goto block_277;
block_158:
    fn_801F3C70((u32) &sp11C, (f32) temp_f1_3);
    goto loop_175;
block_159:
    temp_f0_2 = (*( f64 *)(void *)&(sp28));
    unksp2C += 1;
    sp28 += M2C_CARRY;
    temp_f1_4 = (*( f64 *)(void *)&(sp28));
    sp8 = temp_f1_4;
    temp_r31 = (*( s32 *)(void *)&(sp8));
    temp_r0_6 = temp_r31 & 0x7FF00000;
    sp148 = (s32) sp11C;
    sp14C = (s32) sp120;
    sp150 = (int) (sp124);
    sp154 = (int) (sp128);
    sp158 = (int) (sp12C);
    sp15C = (int) (sp130);
    sp160 = (int) (sp134);
    sp164 = (int) (sp138);
    sp168 = (int) (sp13C);
    sp16C = (int) (sp140);
    sp170 = (unsigned short) (sp144);
    sp30 = temp_f0_2;
    if (temp_r0_6 == 0x7FF00000) {
        goto block_163;
    }
    if (temp_r0_6 >= 0x7FF00000) {
        goto block_171;
    }
    if (temp_r0_6 == 0) {
        goto block_167;
    }
    goto block_171;
block_163:
    if (temp_r31 & 0xFFFFF) {
        goto block_165;
    }
    if (unkspC == 0) {
        goto block_166;
    }
block_165:
    var_r0_7 = 1;
    goto block_172;
block_166:
    var_r0_7 = 2;
    goto block_172;
block_167:
    if (temp_r31 & 0xFFFFF) {
        goto block_169;
    }
    if (unkspC == 0) {
        goto block_170;
    }
block_169:
    var_r0_7 = 5;
    goto block_172;
block_170:
    var_r0_7 = 3;
    goto block_172;
block_171:
    var_r0_7 = 4;
block_172:
    if (var_r0_7 != 2) {
        goto block_174;
    }
    sp30 = temp_f1_4;
    goto block_277;
block_174:
    fn_801F3C70((u32) &sp11C, (f32) temp_f1_4);
loop_175:
    if (sp121 != 0) {
        goto block_179;
    }
    if (sp1A5 == 0) {
        goto block_178;
    }
    var_r0_8 = 1;
    goto block_197;
block_178:
    var_r0_8 = 0;
    goto block_197;
block_179:
    if (sp1A5 != 0) {
        goto block_181;
    }
    var_r0_8 = 0;
    goto block_197;
block_181:
    if (sp11E != unksp1A2) {
        goto block_196;
    }
    var_r0_9 = (unsigned char) (sp120);
    if ((s32) sp120 <= (s32) sp1A4) {
        goto block_184;
    }
    var_r0_9 = sp1A4;
block_184:
    var_r4_10 = &sp1A0;
    var_r5_4 = &sp11C;
    var_r3_4 = 0;
    var_ctr_10 = var_r0_9;
    if ((s32) var_r0_9 <= 0) {
        goto block_190;
    }
loop_185:
    temp_r7_3 = M2C_FIELD(var_r5_4, u8 *, 5);
    temp_r8_3 = M2C_FIELD(var_r4_10, u8 *, 5);
    if (temp_r7_3 >= temp_r8_3) {
        goto block_187;
    }
    var_r0_8 = 1;
    goto block_197;
block_187:
    if (temp_r8_3 >= temp_r7_3) {
        goto block_189;
    }
    var_r0_8 = 0;
    goto block_197;
block_189:
    var_r4_10 += 1;
    var_r5_4 += 1;
    var_r3_4 += 1;
    var_ctr_10 -= 1;
    if (var_ctr_10 != 0) {
        goto loop_185;
    }
block_190:
    if ((s32) var_r0_9 != (s32) sp120) {
        goto block_195;
    }
    var_r4_11 = (unsigned char *) (&sp1A0 + var_r3_4);
    var_ctr_11 = sp1A4 - var_r3_4;
    if (var_r3_4 >= (s32) sp1A4) {
        goto block_195;
    }
loop_192:
    if ((u8) M2C_FIELD(var_r4_11, u8 *, 5) == 0) {
        goto block_194;
    }
    var_r0_8 = 1;
    goto block_197;
block_194:
    var_r4_11 += 1;
    var_ctr_11 -= 1;
    if (var_ctr_11 != 0) {
        goto loop_192;
    }
block_195:
    var_r0_8 = 0;
    goto block_197;
block_196:
    var_r0_8 = sp11E < unksp1A2;
block_197:
    if (var_r0_8 != 0) {
        goto block_159;
    }
    fn_801F4024(&spF0, &sp1A0, &sp148);
    fn_801F4024(&spC4, &sp11C, &sp1A0);
    if (__equals_dec(&spF0, &spC4) == 0) {
        goto block_201;
    }
    if (((((u32) unksp34 & 1) ^ 0) | (((*( s32 *)(void *)&(sp30)) & 0) ^ 0)) == 0) {
        goto block_277;
    }
    sp30 = (*( f64 *)(void *)&(sp28));
    goto block_277;
block_201:
    if (spF5 != 0) {
        goto block_205;
    }
    if (!spC9) {
        goto block_204;
    }
    var_r0_10 = 1;
    goto block_223;
block_204:
    var_r0_10 = 0;
    goto block_223;
block_205:
    if (spC9 != 0) {
        goto block_207;
    }
    var_r0_10 = 0;
    goto block_223;
block_207:
    if (spF2 != spC6) {
        goto block_222;
    }
    var_r0_11 = (unsigned char) (spF4);
    if ((s32) spF4 <= (s32) spC8) {
        goto block_210;
    }
    var_r0_11 = (unsigned char) (spC8);
block_210:
    var_r4_12 = &spC4;
    var_r5_5 = &spF0;
    var_r3_5 = 0;
    var_ctr_12 = var_r0_11;
    if ((s32) var_r0_11 <= 0) {
        goto block_216;
    }
loop_211:
    temp_r7_4 = M2C_FIELD(var_r5_5, u8 *, 5);
    temp_r8_4 = M2C_FIELD(var_r4_12, u8 *, 5);
    if (temp_r7_4 >= temp_r8_4) {
        goto block_213;
    }
    var_r0_10 = 1;
    goto block_223;
block_213:
    if (temp_r8_4 >= temp_r7_4) {
        goto block_215;
    }
    var_r0_10 = 0;
    goto block_223;
block_215:
    var_r4_12 += 1;
    var_r5_5 += 1;
    var_r3_5 += 1;
    var_ctr_12 -= 1;
    if (var_ctr_12 != 0) {
        goto loop_211;
    }
block_216:
    if ((s32) var_r0_11 != (s32) spF4) {
        goto block_221;
    }
    var_r4_13 = (unsigned char *) (&spC4 + var_r3_5);
    var_ctr_13 = (int) (spC8 - var_r3_5);
    if (var_r3_5 >= (s32) spC8) {
        goto block_221;
    }
loop_218:
    if ((u8) M2C_FIELD(var_r4_13, u8 *, 5) == 0) {
        goto block_220;
    }
    var_r0_10 = 1;
    goto block_223;
block_220:
    var_r4_13 += 1;
    var_ctr_13 -= 1;
    if (var_ctr_13 != 0) {
        goto loop_218;
    }
block_221:
    var_r0_10 = 0;
    goto block_223;
block_222:
    var_r0_10 = spF2 < spC6;
block_223:
    if (var_r0_10 != 0) {
        goto block_277;
    }
    sp30 = (*( f64 *)(void *)&(sp28));
    goto block_277;
block_225:
    sp20 = sp30;
    unksp24 -= 1;
    sp20 = (*( s32 *)(void *)&(sp20)) - 1 + M2C_CARRY;
    fn_801F3C70((u32) &sp98, (f32) (*( f64 *)(void *)&(sp20)));
    goto loop_227;
block_226:
    temp_f0_3 = (*( f64 *)(void *)&(sp20));
    unksp24 -= 1;
    sp20 = sp20 - 1 + M2C_CARRY;
    sp148 = (s32) sp98;
    sp14C = (s32) sp9C;
    sp150 = (int) (spA0);
    sp154 = (int) (spA4);
    sp158 = (int) (spA8);
    sp15C = (int) (spAC);
    sp160 = (int) (spB0);
    sp164 = (int) (spB4);
    sp168 = (int) (spB8);
    sp16C = (int) (spBC);
    sp170 = (unsigned short) (spC0);
    sp30 = temp_f0_3;
    fn_801F3C70((u32) &sp98, (f32) (*( f64 *)(void *)&(sp20)));
loop_227:
    if (sp1A5 != 0) {
        goto block_231;
    }
    if (sp9D == 0) {
        goto block_230;
    }
    var_r0_12 = 1;
    goto block_249;
block_230:
    var_r0_12 = 0;
    goto block_249;
block_231:
    if (sp9D != 0) {
        goto block_233;
    }
    var_r0_12 = 0;
    goto block_249;
block_233:
    if (unksp1A2 != sp9A) {
        goto block_248;
    }
    var_r0_13 = sp1A4;
    if ((s32) sp1A4 <= (s32) sp9C) {
        goto block_236;
    }
    var_r0_13 = (unsigned char) (sp9C);
block_236:
    var_r4_14 = &sp98;
    var_r5_6 = &sp1A0;
    var_r3_6 = 0;
    var_ctr_14 = var_r0_13;
    if ((s32) var_r0_13 <= 0) {
        goto block_242;
    }
loop_237:
    temp_r7_5 = M2C_FIELD(var_r5_6, u8 *, 5);
    temp_r8_5 = M2C_FIELD(var_r4_14, u8 *, 5);
    if (temp_r7_5 >= temp_r8_5) {
        goto block_239;
    }
    var_r0_12 = 1;
    goto block_249;
block_239:
    if (temp_r8_5 >= temp_r7_5) {
        goto block_241;
    }
    var_r0_12 = 0;
    goto block_249;
block_241:
    var_r4_14 += 1;
    var_r5_6 += 1;
    var_r3_6 += 1;
    var_ctr_14 -= 1;
    if (var_ctr_14 != 0) {
        goto loop_237;
    }
block_242:
    if ((s32) var_r0_13 != (s32) sp1A4) {
        goto block_247;
    }
    var_r4_15 = (unsigned char *) (&sp98 + var_r3_6);
    var_ctr_15 = (int) (sp9C - var_r3_6);
    if (var_r3_6 >= (s32) sp9C) {
        goto block_247;
    }
loop_244:
    if ((u8) M2C_FIELD(var_r4_15, u8 *, 5) == 0) {
        goto block_246;
    }
    var_r0_12 = 1;
    goto block_249;
block_246:
    var_r4_15 += 1;
    var_ctr_15 -= 1;
    if (var_ctr_15 != 0) {
        goto loop_244;
    }
block_247:
    var_r0_12 = 0;
    goto block_249;
block_248:
    var_r0_12 = unksp1A2 < sp9A;
block_249:
    if (var_r0_12 != 0) {
        goto block_226;
    }
    fn_801F4024(&sp6C, &sp1A0, &sp98);
    fn_801F4024(&sp40, &sp148, &sp1A0);
    if (__equals_dec(&sp6C, &sp40) == 0) {
        goto block_253;
    }
    if (((((u32) unksp34 & 1) ^ 0) | (((*( s32 *)(void *)&(sp30)) & 0) ^ 0)) == 0) {
        goto block_277;
    }
    sp30 = (*( f64 *)(void *)&(sp20));
    goto block_277;
block_253:
    if (sp71 != 0) {
        goto block_257;
    }
    if (!sp45) {
        goto block_256;
    }
    var_r0_14 = 1;
    goto block_275;
block_256:
    var_r0_14 = 0;
    goto block_275;
block_257:
    if (sp45 != 0) {
        goto block_259;
    }
    var_r0_14 = 0;
    goto block_275;
block_259:
    if (sp6E != sp42) {
        goto block_274;
    }
    var_r0_15 = (unsigned char) (sp70);
    if ((s32) sp70 <= (s32) sp44) {
        goto block_262;
    }
    var_r0_15 = (unsigned char) (sp44);
block_262:
    var_r4_16 = &sp40;
    var_r5_7 = &sp6C;
    var_r3_7 = 0;
    var_ctr_16 = var_r0_15;
    if ((s32) var_r0_15 <= 0) {
        goto block_268;
    }
loop_263:
    temp_r7_6 = M2C_FIELD(var_r5_7, u8 *, 5);
    temp_r8_6 = M2C_FIELD(var_r4_16, u8 *, 5);
    if (temp_r7_6 >= temp_r8_6) {
        goto block_265;
    }
    var_r0_14 = 1;
    goto block_275;
block_265:
    keep the source, add -opt nocse so temp_r7_6 is reloaded per chain {
        goto block_267;
    }
    var_r0_14 = 0;
    goto block_275;
block_267:
    var_r4_16 += 1;
    var_r5_7 += 1;
    var_r3_7 += 1;
    var_ctr_16 -= 1;
    if (var_ctr_16 != 0) {
        goto loop_263;
    }
block_268:
    if ((s32) var_r0_15 != (s32) sp70) {
        goto block_273;
    }
    var_r4_17 = (unsigned char *) (&sp40 + var_r3_7);
    var_ctr_17 = (int) (sp44 - var_r3_7);
    if (var_r3_7 >= (s32) sp44) {
        goto block_273;
    }
loop_270:
    if ((u8) M2C_FIELD(var_r4_17, u8 *, 5) == 0) {
        goto block_272;
    }
    var_r0_14 = 1;
    goto block_275;
block_272:
    var_r4_17 += 1;
    var_ctr_17 -= 1;
    if (var_ctr_17 != 0) {
        goto loop_270;
    }
block_273:
    var_r0_14 = 0;
    goto block_275;
block_274:
    var_r0_14 = sp6E < sp42;
block_275:
    if (var_r0_14 == 0) {
        goto block_277;
    }
    sp30 = (*( f64 *)(void *)&(sp20));
block_277:
    if ((s8) (u8) sp1A0 == 0) {
        goto block_279;
    }
    sp30 = -sp30;
block_279:
    return sp30;
}
