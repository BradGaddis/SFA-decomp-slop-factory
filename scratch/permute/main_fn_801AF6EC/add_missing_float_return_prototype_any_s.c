#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80219F30;

void fn_801AF6EC(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp134;
    s32 sp130;                                      /* compiler-managed */
    s32 sp12C;
    u32 sp128;
    s32 sp120;
    s32 sp11C;
    u32 sp118;
    s32 sp114;
    s32 sp110;
    u32 sp10C;
    s32 sp100;
    s32 spFC;                                       /* compiler-managed */
    s32 spF8;
    u32 spF4;
    s32 spEC;
    s32 spE8;
    u32 spE4;
    s32 spE0;
    s32 spDC;
    u32 spD8;
    s32 spCC;
    s32 spC8;                                       /* compiler-managed */
    s32 spC4;
    u32 spC0;
    s32 spB8;
    s32 spB4;
    u32 spB0;
    s32 spAC;
    s32 spA8;
    u32 spA4;
    s32 sp98;
    s32 sp94;                                       /* compiler-managed */
    s32 sp90;
    u32 sp8C;
    s32 sp84;
    s32 sp80;
    u32 sp7C;
    s32 sp78;
    s32 sp74;
    u32 sp70;
    s32 sp64;
    s32 sp60;                                       /* compiler-managed */
    s32 sp5C;
    u32 sp58;
    s32 sp50;
    s32 sp4C;
    u32 sp48;
    s32 sp44;
    s32 sp40;
    u32 sp3C;
    s32 sp30;
    s32 sp2C;                                       /* compiler-managed */
    s32 sp28;
    u32 sp24;
    s32 sp1C;
    s32 sp18;
    u32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    s32 temp_r0;
    s32 temp_r3_10;
    s32 temp_r3_12;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 temp_r3_6;
    s32 temp_r3_8;
    s32 temp_ret;
    u32 temp_r3;
    u32 temp_r3_11;
    u32 temp_r3_3;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r3_9;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_r5_4;
    u32 temp_ret_2;

    temp_r0 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_r0 == 0x61) {
        goto block_85;
    }
    if (temp_r0 >= 0x61) {
        goto block_12;
    }
    if (temp_r0 == 0x31) {
        goto block_68;
    }
    if ((temp_r0 >= 0x31) != 0) {
        goto block_8;
    }
    if (temp_r0 == 0x21) {
        goto block_67;
    }
    if ((temp_r0 >= 0x21) != 0) {
        goto block_119;
    }
    if (temp_r0 == 0x11) {
        goto block_22;
    }
    goto block_119;
block_8:
    if (temp_r0 == 0x51) {
        goto block_85;
    }
    if (temp_r0 >= 0x51) {
        goto block_119;
    }
    if (temp_r0 == 0x41) {
        goto block_85;
    }
    goto block_119;
block_12:
    if (temp_r0 == 0x101) {
        goto block_53;
    }
    if (temp_r0 >= 0x101) {
        goto block_18;
    }
    if (temp_r0 == 0xF1) {
        goto block_66;
    }
    if (temp_r0 >= 0xF1) {
        goto block_119;
    }
    if (temp_r0 == 0x71) {
        goto block_119;
    }
    goto block_119;
block_18:
    if (temp_r0 == 0x1001) {
        goto block_102;
    }
    if (temp_r0 >= 0x1001) {
        goto block_119;
    }
    if (temp_r0 == 0x111) {
        goto block_119;
    }
    goto block_119;
block_22:
    temp_ret = fn_801AD550((void *) arg0);
    if (temp_ret == 1) {
        goto block_36;
    }
    sp10C = M2C_FIELD(arg1, u32 *, 4);
    sp110 = M2C_FIELD(arg1, s32 *, 0x14);
    sp114 = M2C_FIELD(arg1, s32 *, 0x24);
    sp118 = M2C_FIELD(arg1, u32 *, 8);
    sp11C = M2C_FIELD(arg1, s32 *, 0x18);
    sp120 = M2C_FIELD(arg1, s32 *, 0x28);
    *((s32 *) &sp128) = arg2;
    sp12C = M2C_FIELD(arg1, s32 *, 0x44);
    if (fn_801ADB34((void *) arg0) != 1) {
        goto block_25;
    }
    temp_r3 = M2C_FIELD(arg1, u32 *, 0x48);
    sp130 = (s32) ((temp_r3 >> 0x1FU) + temp_r3) >> 1;
    goto block_26;
block_25:
    sp130 = M2C_FIELD(arg1, u32 *, 0x48);
block_26:
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_r3_2 != 0) {
        goto block_28;
    }
    sp134 = M2C_FIELD(arg1, u32 *, 8) * 4;
    goto block_31;
block_28:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x14) != 0) {
        goto block_30;
    }
    sp134 = temp_r3_2 / 4;
    goto block_31;
block_30:
    *((s32 *) &sp134) = temp_r3_2;
block_31:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 1) {
        goto block_33;
    }
    fn_801ADC00(&sp128);
block_33:
    if ((s32) M2C_FIELD(arg1, s32 *, 0x74) != 1) {
        goto block_35;
    }
    fn_801E7828((s32) &sp10C, (s32) &sp128, 0);
    return;
block_35:
    fn_801E7828((s32) &sp10C, (s32) &sp128, 0);
    return;
block_36:
    fn_801AD658(arg0, arg1, 0x15U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    spD8 = M2C_FIELD(arg1, u32 *, 4);
    spDC = M2C_FIELD(arg1, s32 *, 0x14);
    spE0 = M2C_FIELD(arg1, s32 *, 0x24);
    spE4 = M2C_FIELD(arg1, u32 *, 8);
    spE8 = M2C_FIELD(arg1, s32 *, 0x18);
    spEC = M2C_FIELD(arg1, s32 *, 0x28);
    *((s32 *) &spF4) = arg2;
    spF8 = M2C_FIELD(arg1, s32 *, 0x44);
    if (fn_801ADB34((void *) arg0) != 1) {
        goto block_38;
    }
    temp_r3_3 = M2C_FIELD(arg1, u32 *, 0x48);
    spFC = (s32) ((temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1;
    goto block_39;
block_38:
    spFC = M2C_FIELD(arg1, u32 *, 0x48);
block_39:
    temp_r3_4 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_r3_4 != 0) {
        goto block_41;
    }
    sp100 = M2C_FIELD(arg1, u32 *, 8) * 4;
    goto block_44;
block_41:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x14) != 0) {
        goto block_43;
    }
    sp100 = temp_r3_4 / 4;
    goto block_44;
block_43:
    *((s32 *) &sp100) = temp_r3_4;
block_44:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 1) {
        goto block_46;
    }
    fn_801ADC00(&spF4);
block_46:
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x40);
    if ((s32) M2C_FIELD(arg1, s32 *, 0x74) != 1) {
        goto block_50;
    }
    if (temp_r5 == 0U) {
        goto block_49;
    }
    fn_801E7828((s32) &spD8, (s32) &spF4, (s32) temp_r5);
    return;
block_49:
    fn_801E7828((s32) &spD8, (s32) &spF4, 0);
    return;
block_50:
    if (temp_r5 == 0U) {
        goto block_52;
    }
    fn_801E7828((s32) &spD8, (s32) &spF4, (s32) temp_r5);
    return;
block_52:
    fn_801E7828((s32) &spD8, (s32) &spF4, 0);
    return;
block_53:
    spA4 = M2C_FIELD(arg1, u32 *, 4);
    spA8 = M2C_FIELD(arg1, s32 *, 0x14);
    spAC = M2C_FIELD(arg1, s32 *, 0x24);
    spB0 = M2C_FIELD(arg1, u32 *, 8);
    spB4 = M2C_FIELD(arg1, s32 *, 0x18);
    spB8 = M2C_FIELD(arg1, s32 *, 0x28);
    spC0 = arg2;
    spC4 = M2C_FIELD(arg1, s32 *, 0x44);
    if (fn_801ADB34((void *) arg0) != 1) {
        goto block_55;
    }
    temp_r3_5 = M2C_FIELD(arg1, u32 *, 0x48);
    spC8 = (s32) ((temp_r3_5 >> 0x1FU) + temp_r3_5) >> 1;
    goto block_56;
block_55:
    spC8 = M2C_FIELD(arg1, u32 *, 0x48);
block_56:
    temp_r3_6 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_r3_6 != 0) {
        goto block_58;
    }
    spCC = M2C_FIELD(arg1, u32 *, 8) * 4;
    goto block_61;
block_58:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x14) != 0) {
        goto block_60;
    }
    spCC = temp_r3_6 / 4;
    goto block_61;
block_60:
    *((s32 *) &spCC) = temp_r3_6;
block_61:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 1) {
        goto block_63;
    }
    fn_801ADC00(&spC0);
block_63:
    if ((s32) M2C_FIELD(arg1, s32 *, 0x74) != 1) {
        goto block_65;
    }
    fn_801E7828((s32) &spA4, (s32) &spC0, 0);
    return;
block_65:
    fn_801E7828((s32) &spA4, (s32) &spC0, 0);
    return;
block_66:
    fn_801E81F8(M2C_FIELD(arg1, u32 *, 4), arg2, M2C_FIELD(arg1, u32 *, 8), M2C_FIELD(arg1, u32 *, 0xC));
    return;
block_67:
    fn_801AD658(arg0, arg1, 1U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    fn_801AF4EC(arg0, arg1, arg2);
    return;
block_68:
    fn_801AD658(arg0, arg1, 2U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    sp70 = M2C_FIELD(arg1, u32 *, 4);
    sp74 = M2C_FIELD(arg1, s32 *, 0x14);
    sp78 = M2C_FIELD(arg1, s32 *, 0x24);
    sp7C = M2C_FIELD(arg1, u32 *, 8);
    sp80 = M2C_FIELD(arg1, s32 *, 0x18);
    sp84 = M2C_FIELD(arg1, s32 *, 0x28);
    *((s32 *) &sp8C) = arg2;
    sp90 = M2C_FIELD(arg1, s32 *, 0x44);
    if (fn_801ADB34((void *) arg0) != 1) {
        goto block_70;
    }
    temp_r3_7 = M2C_FIELD(arg1, u32 *, 0x48);
    sp94 = (s32) ((temp_r3_7 >> 0x1FU) + temp_r3_7) >> 1;
    goto block_71;
block_70:
    sp94 = M2C_FIELD(arg1, u32 *, 0x48);
block_71:
    temp_r3_8 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_r3_8 != 0) {
        goto block_73;
    }
    sp98 = M2C_FIELD(arg1, u32 *, 8) * 4;
    goto block_76;
block_73:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x14) != 0) {
        goto block_75;
    }
    sp98 = temp_r3_8 / 4;
    goto block_76;
block_75:
    *((s32 *) &sp98) = temp_r3_8;
block_76:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 1) {
        goto block_78;
    }
    fn_801ADC00(&sp8C);
block_78:
    temp_r5_2 = M2C_FIELD(arg0, u32 *, 0x40);
    if ((s32) M2C_FIELD(arg1, s32 *, 0x74) != 1) {
        goto block_82;
    }
    if (temp_r5_2 == 0U) {
        goto block_81;
    }
    fn_801E7828((s32) &sp70, (s32) &sp8C, (s32) temp_r5_2);
    return;
block_81:
    fn_801E7828((s32) &sp70, (s32) &sp8C, 0);
    return;
block_82:
    if (temp_r5_2 == 0U) {
        goto block_84;
    }
    fn_801E7828((s32) &sp70, (s32) &sp8C, (s32) temp_r5_2);
    return;
block_84:
    fn_801E7828((s32) &sp70, (s32) &sp8C, 0);
    return;
block_85:
    /* add `extern f32 fn_801ADAD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_801ADAD0((void *) arg0, temp_r0);
    fn_801AD658(arg0, arg1, temp_ret_2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_BITWISE(f32, temp_ret_2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    sp3C = M2C_FIELD(arg1, u32 *, 4);
    sp40 = M2C_FIELD(arg1, s32 *, 0x14);
    sp44 = M2C_FIELD(arg1, s32 *, 0x24);
    sp48 = M2C_FIELD(arg1, u32 *, 8);
    sp4C = M2C_FIELD(arg1, s32 *, 0x18);
    sp50 = M2C_FIELD(arg1, s32 *, 0x28);
    *((s32 *) &sp58) = arg2;
    sp5C = M2C_FIELD(arg1, s32 *, 0x44);
    if (fn_801ADB34((void *) arg0) != 1) {
        goto block_87;
    }
    temp_r3_9 = M2C_FIELD(arg1, u32 *, 0x48);
    sp60 = (s32) ((temp_r3_9 >> 0x1FU) + temp_r3_9) >> 1;
    goto block_88;
block_87:
    sp60 = M2C_FIELD(arg1, u32 *, 0x48);
block_88:
    temp_r3_10 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_r3_10 != 0) {
        goto block_90;
    }
    sp64 = M2C_FIELD(arg1, u32 *, 8) * 4;
    goto block_93;
block_90:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x14) != 0) {
        goto block_92;
    }
    sp64 = temp_r3_10 / 4;
    goto block_93;
block_92:
    sp64 = temp_r3_10;
block_93:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 1) {
        goto block_95;
    }
    fn_801ADC00(&sp58);
block_95:
    temp_r5_3 = M2C_FIELD(arg0, u32 *, 0x40);
    if ((s32) M2C_FIELD(arg1, s32 *, 0x74) != 1) {
        goto block_99;
    }
    if (temp_r5_3 == 0U) {
        goto block_98;
    }
    fn_801E7828((s32) &sp3C, (s32) &sp58, (s32) temp_r5_3);
    return;
block_98:
    fn_801E7828((s32) &sp3C, (s32) &sp58, 0);
    return;
block_99:
    if (temp_r5_3 == 0U) {
        goto block_101;
    }
    fn_801E7828((s32) &sp3C, (s32) &sp58, (s32) temp_r5_3);
    return;
block_101:
    fn_801E7828((s32) &sp3C, (s32) &sp58, 0);
    return;
block_102:
    fn_801AD658(arg0, arg1, 0x15U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    sp8 = M2C_FIELD(arg1, u32 *, 4);
    spC = M2C_FIELD(arg1, s32 *, 0x14);
    sp10 = M2C_FIELD(arg1, s32 *, 0x24);
    sp14 = M2C_FIELD(arg1, u32 *, 8);
    sp18 = M2C_FIELD(arg1, s32 *, 0x18);
    sp1C = M2C_FIELD(arg1, s32 *, 0x28);
    sp24 = arg2;
    sp28 = M2C_FIELD(arg1, s32 *, 0x44);
    if (fn_801ADB34((void *) arg0) != 1) {
        goto block_104;
    }
    temp_r3_11 = M2C_FIELD(arg1, u32 *, 0x48);
    sp2C = (s32) ((temp_r3_11 >> 0x1FU) + temp_r3_11) >> 1;
    goto block_105;
block_104:
    sp2C = M2C_FIELD(arg1, u32 *, 0x48);
block_105:
    temp_r3_12 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_r3_12 != 0) {
        goto block_107;
    }
    sp30 = M2C_FIELD(arg1, u32 *, 8) * 4;
    goto block_110;
block_107:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x14) != 0) {
        goto block_109;
    }
    sp30 = temp_r3_12 / 4;
    goto block_110;
block_109:
    *((s32 *) &sp30) = temp_r3_12;
block_110:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 1) {
        goto block_112;
    }
    fn_801ADC00(&sp24);
block_112:
    temp_r5_4 = M2C_FIELD(arg0, u32 *, 0x40);
    if ((s32) M2C_FIELD(arg1, s32 *, 0x74) != 1) {
        goto block_116;
    }
    if (temp_r5_4 == 0U) {
        goto block_115;
    }
    fn_801E7828((s32) &sp8, (s32) &sp24, (s32) temp_r5_4);
    return;
block_115:
    fn_801E7828((s32) &sp8, (s32) &sp24, 0);
    return;
block_116:
    if (temp_r5_4 == 0U) {
        goto block_118;
    }
    fn_801E7828((s32) &sp8, (s32) &sp24, (s32) temp_r5_4);
    return;
block_118:
    fn_801E7828((s32) &sp8, (s32) &sp24, 0);
    return;
block_119:
    fn_801ADC44(arg0, arg1, (u32) &lbl_80219F30);
    return;
}
