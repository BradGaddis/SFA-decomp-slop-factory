#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802496B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern void *lbl_80385B10;
extern void *lbl_80386068;
extern void *lbl_80386118;
extern const f32 lbl_80388FE0;
extern f32 lbl_80388FE4;
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FEC;
extern f32 lbl_8038900C;
extern const f32 lbl_80389010;
extern const f32 lbl_80389028;
extern f32 lbl_80389030;
extern const f32 lbl_80389034;
extern const f32 lbl_80389038;
extern const f32 lbl_8038903C;
extern const f32 lbl_80389040;
extern const f32 lbl_80389044;
extern const f32 lbl_80389048;
extern const f32 lbl_8038904C;
extern const f32 lbl_80389050;
extern const f32 lbl_80389054;

void fn_800B22F0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 var_f31;
    s32 *var_r27;
    s32 temp_r4;
    s32 var_r26;
    s32 var_r3_4;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7_3;
    s32 var_r7_4;
    s32 var_r8_2;
    s32 var_r8_4;
    u16 temp_r0;
    u16 temp_r0_6;
    u16 temp_r24;
    u16 temp_r25;
    u16 temp_r6;
    u16 temp_r9;
    u16 var_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_r5_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_r29;
    u32 var_r3_5;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r5;
    u8 temp_r8;
    void **var_r3_2;
    void **var_r4;
    void **var_r4_3;
    void **var_r6_2;
    void **var_r7_2;
    void *temp_r3;
    void *var_r0_2;
    u8 *var_r24;
    void *var_r27_2;
    u8 *var_r3;
    u8 *var_r3_3;
    u8 *var_r6_3;
    u8 *var_r7;
    u8 *var_r8;
    u8 *var_r8_3;
    u8 *var_r9;
    u8 *var_r9_2;

    u32 saved_reg_f31;
    *((s32 *) &var_f31) = saved_reg_f31;
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 4) {
        goto block_104;
    }
    if ((void *) M2C_FIELD(arg0, void **, 0x4C) == NULL) {
        goto block_104;
    }
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 0) {
        goto block_4;
    }
    fn_80177604();
    fn_801775E4();
    M2C_FIELD(arg0, f32 *, 0xA8) = (f32) (lbl_80389028 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    fn_8016F89C(arg0 + 0xA0);
block_4:
    temp_r0 = M2C_FIELD(arg0, u16 *, 0x38);
    if ((s32) temp_r0 >= 0xD) {
        goto block_97;
    }
    if ((s32) temp_r0 >= 7) {
        goto block_7;
    }
    goto block_97;
block_7:
    temp_r3 = M2C_FIELD(arg0, void **, 0x4C);
    var_r0 = M2C_FIELD(temp_r3, u16 *, 6);
    if (var_r0 == 0) {
        goto block_9;
    }
    goto block_10;
block_9:
    var_r0 = M2C_FIELD(temp_r3, u16 *, 4);
block_10:
    var_r9 = lbl_80386118;
    var_r6 = 0;
    temp_r8 = M2C_FIELD(var_r9, u8 *, 0x68);
    var_r4 = (void **) (var_r9 + 0x40);
    goto loop_18;
block_11:
    temp_r0_2 = M2C_FIELD(var_r9, u32 *, 0x58);
    var_r5 = 0;
    var_r3 = *var_r4;
    *((s32 *) &var_ctr) = temp_r0_2;
    if (temp_r0_2 <= 0U) {
        goto block_17;
    }
loop_12:
    if ((s32) M2C_FIELD(var_r3, u16 *, 4) != (s32) var_r0) {
        goto block_16;
    }
    if (&sp24 == NULL) {
        goto block_15;
    }
    sp24 = var_r6;
block_15:
    sp20 = var_r5;
    goto block_19;
block_16:
    var_r5 += 1;
    var_r3 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_12;
    }
block_17:
    var_r9 += 4;
    var_r6 += 1;
    var_r4 += 4;
loop_18:
    if (var_r6 < (s32) temp_r8) {
        goto block_11;
    }
block_19:
    if ((u16) M2C_FIELD(arg0, u16 *, 0x38) == 7) {
        goto block_35;
    }
    if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), u8 *, 0xD) >= 3U) {
        goto block_35;
    }
    if (fn_800C3AB8(M2C_FIELD(lbl_80386068, s32 *, 0x3C)) != 0U) {
        goto block_23;
    }
    fn_800C3AF8(M2C_FIELD(lbl_80386068, s32 *, 0x3C));
block_23:
    var_r8 = M2C_FIELD(arg0, void **, 0x4C);
    temp_r6 = M2C_FIELD(var_r8, u16 *, 6);
    if (temp_r6 == 0) {
        goto block_32;
    }
    var_r7 = lbl_80386118;
    var_r4_2 = 0;
    temp_r5 = M2C_FIELD(var_r7, u8 *, 0x68);
    var_r3_2 = (void **) (var_r7 + 0x40);
    goto loop_30;
block_25:
    temp_r0_3 = M2C_FIELD(var_r7, u32 *, 0x58);
    var_r8 = *var_r3_2;
    var_ctr_2 = temp_r0_3;
    if (temp_r0_3 <= 0U) {
    goto block_97;
    }
loop_26:
    if ((s32) M2C_FIELD(var_r8, u16 *, 4) != (s32) temp_r6) {
        goto block_28;
    }
    goto block_32;
block_28:
    var_r8 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0U) {
        goto loop_26;
    }
block_29:
    var_r7 += 4;
    var_r4_2 += 1;
    var_r3_2 += 4;
loop_30:
    if (var_r4_2 < (s32) temp_r5) {
        goto block_25;
    }
    var_r8 = NULL;
block_32:
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 5) == 0) {
        goto block_34;
    }
    fn_800C3BDC((void *) M2C_FIELD(lbl_80386068, s32 *, 0x3C), (s32) M2C_FIELD(var_r8, u16 *, 8), (s32) M2C_FIELD((arg0 + (sp24 * 2)), u16 *, 0x50));
block_34:
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), u8 *, 0xD) = 3U;
block_35:
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 0) {
        goto block_69;
    }
    var_r3_3 = lbl_80386118;
    var_r8_2 = 0;
    var_r4_3 = (void **) (var_r3_3 + 0x40);
    temp_r0_4 = M2C_FIELD(var_r3_3, u8 *, 0x68);
    var_r7_2 = var_r4_3;
    var_r9_2 = var_r3_3;
    goto loop_42;
block_37:
    temp_r5_2 = M2C_FIELD(var_r9_2, u32 *, 0x58);
    var_r24 = *var_r7_2;
    var_ctr_3 = temp_r5_2;
    if (temp_r5_2 <= 0U) {
        goto block_41;
    }
loop_38:
    if ((s32) M2C_FIELD(var_r24, u16 *, 4) != (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), u16 *, 4)) {
        goto block_40;
    }
    goto block_44;
block_40:
    var_r24 += 0x20;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0U) {
        goto loop_38;
    }
block_41:
    var_r9_2 += 4;
    var_r8_2 += 1;
    var_r7_2 += 4;
loop_42:
    if (var_r8_2 < (s32) temp_r0_4) {
        goto block_37;
    }
    var_r24 = NULL;
block_44:
    if (var_r24 == NULL) {
        goto block_67;
    }
    temp_r9 = M2C_FIELD(var_r24, u16 *, 6);
    if (temp_r9 == 0) {
        goto block_54;
    }
    var_r6_2 = var_r4_3;
    var_r8_3 = var_r3_3;
    var_r7_3 = 0;
    goto loop_52;
block_47:
    temp_r5_3 = M2C_FIELD(var_r8_3, u32 *, 0x58);
    var_r24 = *var_r6_2;
    var_ctr_4 = temp_r5_3;
    if (temp_r5_3 <= 0U) {
        goto block_51;
    }
loop_48:
    if ((s32) M2C_FIELD(var_r24, u16 *, 4) != (s32) temp_r9) {
        goto block_50;
    }
    goto block_54;
block_50:
    var_r24 += 0x20;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0U) {
        goto loop_48;
    }
block_51:
    var_r8_3 += 4;
    var_r7_3 += 1;
    var_r6_2 += 4;
loop_52:
    if (var_r7_3 < (s32) temp_r0_4) {
        goto block_47;
    }
    var_r24 = NULL;
block_54:
    if (!var_r24) {
        goto block_67;
    }
    var_r8_4 = 0;
    goto loop_63;
block_56:
    temp_r5_4 = M2C_FIELD(var_r3_3, u32 *, 0x58);
    var_r7_4 = 0;
    var_r6_3 = *var_r4_3;
    var_ctr_5 = temp_r5_4;
    if (temp_r5_4 <= 0U) {
        goto block_62;
    }
loop_57:
    if ((s32) M2C_FIELD(var_r6_3, u16 *, 4) != (s32) M2C_FIELD(var_r24, u16 *, 4)) {
        goto block_61;
    }
    if (&sp18 == NULL) {
        goto block_60;
    }
    sp18 = var_r8_4;
block_60:
    *((s32 *) &sp1C) = var_r7_4;
    goto block_64;
block_61:
    var_r7_4 += 1;
    var_r6_3 += 0x20;
    var_ctr_5 -= 1;
    if (var_ctr_5 != 0U) {
        goto loop_57;
    }
block_62:
    var_r3_3 += 4;
    var_r8_4 += 1;
    var_r4_3 += 4;
loop_63:
    if (var_r8_4 < (s32) temp_r0_4) {
        goto block_56;
    }
block_64:
    if (M2C_FIELD(var_r24, s16 *, 0x12) != 0) {
        goto block_66;
    }
    var_r3_4 = -1;
    goto block_68;
block_66:
    var_r3_4 = fn_801FBB0C(M2C_FIELD(var_r24, s32 *, 0) + (strlen(M2C_FIELD(var_r24, s32 *, 0), (s32) var_r4_3) - 2));
    goto block_68;
block_67:
    var_r3_4 = -1;
block_68:
    M2C_FIELD(arg0, s32 *, 0x80) = var_r3_4;
        goto block_29;
block_69:
  temp_r24 = M2C_FIELD(arg0, u16 *, 0x74);
     var_r27 = (int *) (fn_800A9010(M2C_FIELD(lbl_80386118, void **, 0x64), *(M2C_FIELD((arg0 + (sp24 * 4)), u8 ***, 0x40) + ((sp20 << 5) + 0x12)) - 1, M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1));
    temp_r25 = M2C_FIELD(arg0, u16 *, 0x72);
    if (var_r27 != NULL) {
        goto block_71;
    }
    var_r26 = 0;
    goto block_82;
block_71:
    fn_800A90E0(M2C_FIELD(lbl_80386118, s32 *, 0x90));
    temp_r4 = *var_r27;
    var_r26 = -1;
    if ((u32) ((temp_r4 & 0xE0000000) + 0x60000000) != 0U) {
        goto loop_74;
    }
    var_r26 = temp_r4 & 0x7FFF;
    goto loop_74;
block_73:
    var_r27 += 4;
loop_74:
    if ((s16) *var_r27 != -1) {
        goto block_73;
    }
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_79;
    }
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) < 1) {
        goto block_81;
    }
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) >= 4) {
        goto block_81;
    }
    goto block_80;
block_79:
    /* add `extern f32 fn_800A8E6C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_800A8E6C(temp_r25 + 0x52, temp_r24 + 0x19);
    fn_800A8DF0(temp_ret, (s32) (u32) (u64) temp_ret);
    fn_800A8E04(((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A8DA8(0x23);
    fn_800A8D94(-1, 0);
    goto block_81;
block_80:
    temp_ret_2 = fn_800A8E6C(temp_r25 + 0x52, temp_r24 + 0xC);
    fn_800A8DF0(temp_ret_2, (s32) (u32) (u64) temp_ret_2);
    fn_800A8E04(((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A8DA8(0x18);
    fn_800A8D94(-2, 0);
block_81:
    fn_800A8774((u32) (var_r27 + 4), 3U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_82:
    M2C_FIELD(arg0, s32 *, 0x80) = var_r26;
    temp_r0_5 = *((u8 *)&lbl_802496B0 + 0x1D0 + M2C_FIELD(arg0, s32 *, 0x80));
    if ((s8) temp_r0_5 == 4) {
        goto block_93;
    }
    if ((s8) temp_r0_5 >= 4) {
    goto block_103;
    }
    if ((s8) temp_r0_5 == 0) {
        goto block_93;
    }
    if ((s8) temp_r0_5 >= 0) {
        goto block_89;
    }
    goto block_93;
block_87:
    if ((s8) temp_r0_5 >= 0xB) {
        goto block_93;
    }
    goto block_93;
block_89:
    var_f31 = fn_801107D4((s32) *((u8 *)&lbl_802496B0 + 0x10824 + (s8) temp_r0_5));
    if (!(var_f31 < lbl_8038900C)) {
        goto block_91;
    }
    var_r0_2 = (u8 *)&lbl_802496B0 + 0x10804;
    goto block_92;
block_91:
    var_r0_2 = (u8 *)&lbl_802496B0 + 0x107F4;
block_92:
    var_r27_2 = var_r0_2;
    var_r29 = 0x2FAF;
    goto block_94;
block_93:
    var_f31 = lbl_80388FE4;
    var_r27_2 = (u8 *)&lbl_802496B0 + 0x10814;
    var_r29 = 0x3A37;
block_94:
    var_r3_5 = 0x2AFB;
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        goto block_96;
    }
    var_r3_5 = 0x372D;
block_96:
    fn_800B1088(var_r3_5, 0U, lbl_80389010 + (f32) M2C_FIELD(arg0, u16 *, 0x72), (f32) M2C_FIELD(arg0, u16 *, 0x74) - lbl_80389030, lbl_80389034 + M2C_FIELD(lbl_80385B10, f32 *, 0x80), lbl_80389038, lbl_8038903C, lbl_80388FE8, lbl_8038903C * (f32) (s8) *((u8 *)&lbl_802496B0 + 0x1D0 + M2C_FIELD(arg0, s32 *, 0x80)), lbl_80388FE4);
    fn_800B1088(0x2FAEU, 0U, lbl_80388FEC + (f32) M2C_FIELD(arg0, u16 *, 0x72), lbl_80389040 + (f32) M2C_FIELD(arg0, u16 *, 0x74), lbl_80389034 + M2C_FIELD(lbl_80385B10, f32 *, 0x80), lbl_80389038, lbl_80389038, lbl_80388FE8, lbl_80388FE8, lbl_80388FE0);
    sp8 = M2C_FIELD(var_r27_2, f32 *, 4);
    spC = M2C_FIELD(var_r27_2, f32 *, 8);
    sp10 = M2C_FIELD(var_r27_2, f32 *, 0xC);
    fn_800B1274(var_r29, 0U, lbl_80389030 + (f32) M2C_FIELD(arg0, u16 *, 0x72), lbl_80389044 + (f32) M2C_FIELD(arg0, u16 *, 0x74), lbl_80389048 + M2C_FIELD(lbl_80385B10, f32 *, 0x80), lbl_8038904C * var_f31, lbl_80389038, lbl_80388FE8, lbl_80388FE8, M2C_FIELD(var_r27_2, f32 *, 0));
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) (lbl_80389050 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x2F8) = (f32) (lbl_80389050 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x328) = (f32) (lbl_80389050 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x358) = (f32) (lbl_80389050 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    fn_80171A34(arg0 + 0x2C0, 4U, 0x10002AFCU, 0x01020214U);
block_97:
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 0) {
        goto block_104;
    }
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) (lbl_80389048 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x208) = (f32) (lbl_80389034 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x178) = (f32) (lbl_80389048 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x238) = (f32) (lbl_80389034 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) (lbl_80389048 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x268) = (f32) (lbl_80389034 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) (lbl_80389048 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x298) = (f32) (lbl_80389034 + M2C_FIELD(lbl_80385B10, f32 *, 0x80));
    fn_80171A34(arg0 + 0x200, 4U, 0x10000002U, 0x01020214U);
    fn_80171A34(arg0 + 0x140, 4U, M2C_FIELD(arg0, u32 *, 0x94), 0x01020214U);
    temp_r0_6 = M2C_FIELD(arg0, u16 *, 0x38);
    if ((s32) temp_r0_6 >= 0xD) {
        goto block_103;
    }
    if ((s32) temp_r0_6 >= 7) {
        goto block_101;
    }
        goto block_87;
block_101:
    ((s32)0);
    if (var_f31 != lbl_80388FE8) {
        goto block_103;
    }
    fn_800B1088(0x39F9U, 0U, (f32) M2C_FIELD(arg0, u16 *, 0x72), (f32) M2C_FIELD(arg0, u16 *, 0x74) - lbl_80389054, lbl_80389034 + M2C_FIELD(lbl_80385B10, f32 *, 0x80), lbl_80389038, lbl_80389038, lbl_80388FE8, lbl_80388FE8, lbl_80388FE4);
block_103:
    fn_80177604();
    fn_801775E4();
block_104:
    return;
}
