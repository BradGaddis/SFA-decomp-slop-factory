#include "types.h"

extern M2C_UNK fn_6_190(); /* extern */
extern void *lbl_6_bss_260;
__declspec(section ".data") extern M2C_UNK lbl_6_data_8;
__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_570;
__declspec(section ".data") extern f32 lbl_6_rodata_57C;
__declspec(section ".data") extern f32 lbl_6_rodata_588;
__declspec(section ".data") extern f32 lbl_6_rodata_58C;
__declspec(section ".data") extern f32 lbl_6_rodata_590;
__declspec(section ".data") extern f32 lbl_6_rodata_5AC;
__declspec(section ".data") extern f32 lbl_6_rodata_5B0;
__declspec(section ".data") extern f32 lbl_6_rodata_5C4;
__declspec(section ".data") extern f32 lbl_6_rodata_650;
__declspec(section ".data") extern f32 lbl_6_rodata_654;
__declspec(section ".data") extern f32 lbl_6_rodata_658;
__declspec(section ".data") extern f32 lbl_6_rodata_65C;
__declspec(section ".data") extern f32 lbl_6_rodata_660;
__declspec(section ".data") extern f32 lbl_6_rodata_664;
__declspec(section ".data") extern f32 lbl_6_rodata_668;
__declspec(section ".data") extern f32 lbl_6_rodata_66C;
__declspec(section ".data") extern f32 lbl_6_rodata_670;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_674;
__declspec(section ".data") extern f32 lbl_6_rodata_67C;
__declspec(section ".data") extern f32 lbl_6_rodata_680;
__declspec(section ".data") extern f32 lbl_6_rodata_684;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_688;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_690;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_698;
__declspec(section ".data") extern f32 lbl_6_rodata_6A0;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_802A2D0C;

void fn_6_2BE4(u8 *arg0) {
    M2C_UNK *var_r21;
    M2C_UNK *var_r22;
    f32 var_f0;
    f32 var_f0_2;
    s32 *var_r15;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r18;
    s32 temp_r27;
    s32 temp_r30;
    s32 var_r14;
    s32 var_r14_2;
    s32 var_r16;
    s32 var_r17_2;
    s32 var_r18;
    s32 var_r19;
    s32 var_r19_2;
    s32 var_r23;
    s32 var_r25;
    s32 var_r26;
    u32 temp_r14;
    u32 temp_r20;
    u32 temp_r4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r14_3;
    u32 var_r15_3;
    u32 var_r4;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 *var_r15_2;
    u8 *var_r17;
    u8 *var_r24;

    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s8 *, 8) = 1;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) != 1) {
        goto block_124;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A) != 2) {
        goto block_3;
    }
    var_f0 = lbl_6_rodata_650;
    goto block_6;
block_3:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A) != 3) {
        goto block_5;
    }
    var_f0 = lbl_6_rodata_654;
    goto block_6;
block_5:
    var_f0 = lbl_6_rodata_658;
block_6:
    temp_r30 = (s32) var_f0;
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A) != 2) {
        goto block_8;
    }
    var_f0_2 = lbl_6_rodata_65C;
    goto block_11;
block_8:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A) != 3) {
        goto block_10;
    }
    var_f0_2 = lbl_6_rodata_660;
    goto block_11;
block_10:
    var_f0_2 = lbl_6_rodata_664;
block_11:
  var_r15 = (int *) (arg0 + 0x2DC);
   var_r17 = arg0;
    var_r14 = 0;
    var_r16 = 0;
    temp_r27 = (s32) var_f0_2;
    goto loop_17;
block_12:
    temp_r0 = *var_r15;
    if (temp_r0 >= 0xD) {
        goto block_16;
    }
    if (temp_r0 >= 3) {
        goto block_15;
    }
    goto block_16;
block_15:
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) lbl_6_rodata_510;
    fn_6_190(arg0, var_r17 + 0x2DC, 6, &lbl_6_rodata_668, &lbl_6_rodata_570, (f32) (temp_r30 + var_r16), lbl_6_rodata_668, lbl_6_rodata_66C, lbl_6_rodata_670);
block_16:
    var_r16 += temp_r27;
    var_r17 += 0x3C;
    var_r14 += 1;
    var_r15 += 0x3C;
loop_17:
    if (var_r14 < (s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A)) {
        goto block_12;
    }
    fn_801775E4();
    fn_8017703C(lbl_6_rodata_514, lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0, lbl_6_rodata_514, lbl_6_rodata_510);
    fn_800A7134((s32) &lbl_6_rodata_510, (s32) (u32) (u64) fn_80180218(0x2000U, lbl_6_rodata_588, lbl_6_rodata_58C, lbl_6_rodata_590));
    fn_800A8E6C(0, 9);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_20;
    }
    goto block_21;
block_20:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_22;
block_21:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_22:
    temp_ret = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_674, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0x280U, temp_ret, 3U, (*( f32 *)(void *)&(temp_ret)));
    fn_800A8DA8(0);
    fn_800A7134((s32) &lbl_6_rodata_510);
    var_r26 = 0;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x50) != 7) {
        goto block_120;
    }
    var_r14_2 = 0;
    var_r17_2 = 0;
    var_r15_2 = arg0 + 0x2DC;
    goto loop_68;
block_24:
    temp_r0_2 = M2C_FIELD(var_r15_2, s32 *, 0);
    if (temp_r0_2 == 3) {
        goto block_31;
    }
    if (temp_r0_2 >= 3) {
        goto block_28;
    }
    if (temp_r0_2 == 1) {
        goto block_31;
    }
    goto block_67;
block_28:
    if (temp_r0_2 >= 0xD) {
        goto block_67;
    }
    if (temp_r0_2 >= 8) {
        goto block_31;
    }
    goto block_67;
block_31:
    temp_r18 = temp_r30 + var_r17_2;
    var_r19 = 0x5A;
    temp_r4 = (u32) (u64) fn_8001C924((u32) (s8) M2C_FIELD(var_r15_2, u8 *, 0x21));
    if ((u32) M2C_FIELD(var_r15_2, s32 *, 0) != 3U) {
        goto block_33;
    }
    fn_800A7134((s32) &lbl_6_rodata_67C, (s32) &lbl_6_rodata_510);
    goto block_35;
block_33:
    fn_800A7134((s32) &lbl_6_rodata_510, (s32) temp_r4);
    if ((u32) M2C_FIELD(var_r15_2, s32 *, 0) != 1U) {
        goto block_35;
    }
    var_r19 = 0xBE;
    fn_800A1160(0x1002002CU, temp_r18 + 0x3A, 0xA0U, M2C_FIELD(arg0, f32 *, 0xB4));
    fn_8001C924((u32) (s8) M2C_FIELD(var_r15_2, u8 *, 0x22));
block_35:
    fn_800A70F4((s32) &lbl_6_rodata_680);
    fn_800A70E4(-2);
    fn_800A719C(temp_r18, var_r19 - 2);
    fn_800A70F4((s32) &lbl_6_rodata_510, (s32) (u32) (u64) fn_800A6CF4(0x8CU));
    fn_800A70E4(0);
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A) == 4) {
        goto block_45;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A) >= 4) {
        goto block_67;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A) >= 3) {
        goto block_39;
    }
    goto block_67;
block_39:
    if ((s32) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) == 1) {
        goto block_41;
    }
    goto block_67;
block_41:
    if (var_r14_2 == 0) {
        goto block_43;
    }
    goto block_44;
block_43:
    fn_800A1160(0x10020037U, temp_r18 + 0x51, 0x79U, lbl_6_rodata_510);
    goto block_67;
block_44:
    fn_800A1160(0x10020038U, temp_r18 + 0x51, 0x79U, lbl_6_rodata_510);
    goto block_67;
block_45:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) == 2) {
        goto block_55;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) >= 2) {
        goto block_49;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) >= 1) {
        goto block_51;
    }
    goto block_67;
block_49:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x11) >= 4) {
        goto block_67;
    }
    goto block_60;
block_51:
    if (var_r14_2 == 0) {
        goto block_53;
    }
    goto block_54;
block_53:
    fn_800A1160(0x10020037U, temp_r18 + 0x51, 0x79U, lbl_6_rodata_510);
    goto block_67;
block_54:
    fn_800A1160(0x10020038U, temp_r18 + 0x51, 0x79U, lbl_6_rodata_510);
    goto block_67;
block_55:
    if (var_r14_2 >= 2) {
        goto block_59;
    }
    if (var_r14_2 >= 0) {
        goto block_58;
    }
    goto block_59;
block_58:
    fn_800A1160(0x10020037U, temp_r18 + 0x51, 0x79U, lbl_6_rodata_510);
    goto block_67;
block_59:
    fn_800A1160(0x10020038U, temp_r18 + 0x51, 0x79U, lbl_6_rodata_510);
    goto block_67;
block_60:
    if (var_r14_2 == 1) {
        goto block_65;
    }
    if (var_r14_2 >= 1) {
        goto block_66;
    }
    if (var_r14_2 >= 0) {
        goto block_64;
    }
    goto block_66;
block_64:
    fn_800A1160(0x10020037U, temp_r18 + 0x51, 0x79U, lbl_6_rodata_510);
    goto block_67;
block_65:
    fn_800A1160(0x10020038U, temp_r18 + 0x51, 0x79U, lbl_6_rodata_510);
    goto block_67;
block_66:
    fn_800A1160(0x10020039U, temp_r18 + 0x51, 0x79U, lbl_6_rodata_510);
block_67:
    var_r17_2 += temp_r27;
    var_r14_2 += 1;
    var_r15_2 += 0x3C;
loop_68:
    if (var_r14_2 < (s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A)) {
        goto block_24;
    }
    var_r25 = 0;
    var_r22 = &lbl_802995E0;
    var_r24 = arg0 + 0x2DC;
    var_r23 = 0;
    goto loop_119;
block_70:
    temp_r0_3 = M2C_FIELD(var_r24, s32 *, 0);
    if (temp_r0_3 == 8) {
        goto block_76;
    }
    if (temp_r0_3 >= 8) {
        goto block_74;
    }
    if (temp_r0_3 == 3) {
        goto block_100;
    }
    goto block_118;
block_74:
    if (temp_r0_3 == 0xB) {
        goto block_117;
    }
    goto block_118;
block_76:
    temp_r14 = temp_r30 + var_r23 + 1;
    var_r4 = (u32) (u64) fn_800A1160(0x10020029U, temp_r14, 0x10EU, lbl_6_rodata_510);
    if ((s32) M2C_FIELD(var_r24, s32 *, 0) == 8) {
        goto block_78;
    }
    goto block_79;
block_78:
    var_r4 = (u32) (u64) fn_800A1160(0x10020027U, temp_r14, 0x126U, M2C_FIELD(arg0, f32 *, 0xB4));
block_79:
    fn_800A70F4((s32) &lbl_6_rodata_684, (s32) var_r4);
    temp_r0_4 = M2C_FIELD(var_r22, u8 *, 0x13);
    if ((s8) temp_r0_4 == 1) {
        goto block_90;
    }
    if ((s8) temp_r0_4 >= 1) {
        goto block_83;
    }
    if ((s8) temp_r0_4 >= 0) {
        goto block_85;
    }
    goto block_118;
block_83:
    if ((s8) temp_r0_4 >= 3) {
        goto block_118;
    }
    goto block_95;
block_85:
    fn_800A8E6C((s32) temp_r14, 0x121);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_87;
    }
    goto block_88;
block_87:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_89;
block_88:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_89:
    /* add `extern f32 fn_800A8E98(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_688, (u32) ((M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1) | (1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6))) >> 0x1FU);
    fn_800A8278(0x88U, temp_ret_2, 3U, (*( f32 *)(void *)&(temp_ret_2)));
    fn_800A8DA8(0);
    goto block_118;
block_90:
    fn_800A8E6C((s32) temp_r14, 0x121);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_92;
    }
    goto block_93;
block_92:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_94;
block_93:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_94:
    temp_ret_3 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_690, (u32) ((M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1) | (1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6))) >> 0x1FU);
    fn_800A8278(0x88U, temp_ret_3, 3U, (*( f32 *)(void *)&(temp_ret_3)));
    fn_800A8DA8(0);
    goto block_118;
block_95:
    fn_800A8E6C((s32) temp_r14, 0x121);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_97;
    }
    goto block_98;
block_97:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_99;
block_98:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_99:
    temp_ret_4 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_698, (u32) ((M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1) | (1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6))) >> 0x1FU);
    fn_800A8278(0x88U, temp_ret_4, 3U, (*( f32 *)(void *)&(temp_ret_4)));
    fn_800A8DA8(0);
    goto block_118;
block_100:
    temp_r20 = temp_r30 + (var_r23 + 2);
    fn_800A0FF0(0x10020010U, temp_r20, 0xF0U, lbl_6_rodata_6A0 * M2C_FIELD(arg0, f32 *, 0xB4), lbl_6_rodata_5C4, lbl_6_rodata_5C4);
    fn_800A0FF0(0x10020011U, temp_r20 + 0x7A, 0xF0U, 0x10020000U, lbl_6_rodata_6A0 * M2C_FIELD(arg0, f32 *, 0xB4), lbl_6_rodata_5C4, lbl_6_rodata_5C4);
    if ((s8) M2C_FIELD(var_r24, u8 *, 0x20) == 0) {
        goto block_118;
    }
    fn_800A1160(0x1002002FU, temp_r20, 0x77U, lbl_6_rodata_510);
    var_r21 = &lbl_6_data_8;
    var_r19_2 = 0;
    var_r14_3 = 0x8D;
loop_102:
    var_r15_3 = temp_r20 + 0x30;
    var_r18 = 0;
    goto loop_104;
block_103:
    fn_800A1160(0x1002002EU, var_r15_3, var_r14_3, lbl_6_rodata_510);
    var_r15_3 += 0x11;
    var_r18 += 1;
loop_104:
    temp_r0_5 = M2C_FIELD(var_r24, u8 *, 0x11);
    if (var_r18 < (s8) *(var_r21 + ((s8) temp_r0_5 * 6))) {
        goto block_103;
    }
    var_r19_2 += 1;
    var_r21 += 1;
    var_r14_3 += 0x29;
    if (var_r19_2 < 6) {
        goto loop_102;
    }
    if ((s8) temp_r0_5 == 4) {
        goto block_115;
    }
    if ((s8) temp_r0_5 >= 4) {
        goto block_111;
    }
    if ((s8) temp_r0_5 == 2) {
        goto block_113;
    }
    if ((s8) temp_r0_5 >= 2) {
        goto block_114;
    }
    goto block_118;
block_111:
    if ((s8) temp_r0_5 >= 6) {
        goto block_118;
    }
    goto block_116;
block_113:
    fn_800A1160(0x10020034U, temp_r20 + 8, 0x174U, lbl_6_rodata_510);
    goto block_118;
block_114:
    fn_800A1160(0x10020033U, temp_r20 + 8, 0x174U, lbl_6_rodata_510);
    goto block_118;
block_115:
    fn_800A1160(0x10020035U, temp_r20 + 8, 0x174U, lbl_6_rodata_510);
    goto block_118;
block_116:
    fn_800A1160(0x10020036U, temp_r20 + 3, 0xF5U, lbl_6_rodata_510);
    goto block_118;
block_117:
    var_r26 += 1;
block_118:
    var_r23 += temp_r27;
    var_r22 += 1;
    var_r25 += 1;
    var_r24 += 0x3C;
loop_119:
    if (var_r25 < (s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A)) {
        goto block_70;
    }
block_120:
    if (var_r26 < (s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A)) {
        goto block_122;
    }
    M2C_FIELD(arg0, s32 *, 0x80) = 1;
    fn_800A1160(0x1002002DU, 0x90U, 0x108U, (lbl_6_rodata_57C * M2C_FIELD(arg0, f32 *, 0xB4)) + lbl_6_rodata_57C);
    goto block_123;
block_122:
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
block_123:
    fn_80177604();
block_124:
    return;
}
