#include "types.h"

u8 *double2hex_801F8758(M2C_UNK *, s32 *, s32, s32, s32, f64); /* extern */
u8 *float2str_801F7F10(M2C_UNK *, s32 *, s32, s32, s32, f64); /* extern */
u8 *long2str_801F8DA4(s8, M2C_UNK *, s32 *, s32, s32, s32); /* extern */
u8 *longlong2str_801F8A90(s32, s32, M2C_UNK *, s32 *, s32, s32, s32); /* extern */
u8 *parse_format_801F8FFC(s8 *, u32, s32 *);        /* extern */
extern u8 @stringBase0_8021CB18;
extern M2C_UNK @wstringBase0_80385A98;

s32 __pformatter_801F779C(u32 (*arg0)(s32, u8 *, u8), s32 arg1, u8 *arg2, u32 arg3) {
    M2C_UNK sp27C;
    M2C_UNK sp27B;
    u8 sp7C;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u8 sp9;
    u8 sp8;
    M2C_UNK *var_r4_2;
    f64 var_f1;
    f64 var_f1_2;
    s32 temp_r5;
    s32 var_r22;
    s32 var_r23;
    s32 var_r27;
    s32 var_r28;
    s8 *temp_r3_2;
    s8 *temp_ret;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_ret_10;
    u32 temp_ret_9;
    u32 var_r4;
    u8 *temp_ret_2;
    u8 *temp_ret_3;
    u8 *temp_ret_4;
    u8 *temp_ret_5;
    u8 *temp_ret_6;
    u8 *temp_ret_7;
    u8 *temp_ret_8;
    u8 *var_r20;
    u8 *var_r26;
    u8 temp_r0;
    u8 var_r0;
    u8 var_r19;
    u8 var_r25;
    void *temp_r3_4;
    void *temp_r3_5;
    u8 *temp_r3_6;
    void *temp_r3_7;

    var_r22 = saved_reg_r22;
    var_r23 = saved_reg_r23;
    var_r28 = saved_reg_r28;
    var_r26 = arg2;
    var_r27 = 0;
    sp9 = 0x20;
    goto loop_135;
block_1:
    temp_ret = strchr(var_r26, 0x25);
    temp_r3_2 = temp_ret;
    if (temp_r3_2 != NULL) {
        goto block_5;
    }
    temp_r3_3 = strlen((s32) var_r26, (s32) (u32) (u64) temp_ret);
    var_r27 += temp_r3_3;
    if (temp_r3_3 == 0) {
        goto block_136;
    }
    if (arg0(arg1, var_r26) != 0U) {
        goto block_136;
    }
    return -1;
block_5:
    temp_r5 = temp_r3_2 - var_r26;
    var_r27 += temp_r5;
    if (temp_r5 == 0) {
        goto block_8;
    }
    if (arg0(arg1, var_r26) != 0U) {
        goto block_8;
    }
    return -1;
block_8:
    temp_ret_2 = parse_format_801F8FFC(temp_r3_2, arg3, &sp6C);
    var_r4 = (u32) (u64) temp_ret_2;
    var_r26 = temp_ret_2;
    if ((s32) sp71 == 0x68) {
        goto block_107;
    }
    if ((s32) sp71 >= 0x68) {
        goto block_25;
    }
    if ((s32) sp71 == 0x58) {
        goto block_54;
    }
    if ((s32) sp71 >= 0x58) {
        goto block_19;
    }
    if ((s32) sp71 == 0x41) {
        goto block_73;
    }
    if ((s32) sp71 >= 0x41) {
        goto block_16;
    }
    if ((s32) sp71 == 0x25) {
        goto block_106;
    }
    goto block_107;
block_16:
    if ((s32) sp71 >= 0x48) {
        goto block_107;
    }
    if ((s32) sp71 >= 0x45) {
        goto block_68;
    }
    goto block_107;
block_19:
    if ((s32) sp71 == 0x63) {
        goto block_105;
    }
    if ((s32) sp71 >= 0x63) {
        goto block_23;
    }
    if ((s32) sp71 == 0x61) {
        goto block_73;
    }
    goto block_107;
block_23:
    if ((s32) sp71 >= 0x65) {
        goto block_68;
    }
    goto block_40;
block_25:
    if ((s32) sp71 == 0x74) {
        goto block_107;
    }
    if ((s32) sp71 >= 0x74) {
        goto block_34;
    }
    if ((s32) sp71 == 0x6F) {
        goto block_54;
    }
    if ((s32) sp71 >= 0x6F) {
        goto block_32;
    }
    if ((s32) sp71 >= 0x6E) {
        goto block_94;
    }
    if ((s32) sp71 >= 0x6A) {
        goto block_107;
    }
    goto block_40;
block_32:
    if ((s32) sp71 >= 0x73) {
        goto block_78;
    }
    goto block_107;
block_34:
    if ((s32) sp71 == 0x78) {
        goto block_54;
    }
    if ((s32) sp71 >= 0x78) {
        goto block_38;
    }
    if ((s32) sp71 >= 0x76) {
        goto block_107;
    }
    goto block_54;
block_38:
    if ((s32) sp71 == 0xFF) {
        goto block_107;
    }
    goto block_107;
block_40:
    if (sp70 != 3) {
        goto block_42;
    }
    var_r28 = *__va_arg(arg3, 1U);
    goto block_45;
block_42:
    if (sp70 != 4) {
        goto block_44;
    }
    temp_r3_4 = __va_arg(arg3, 2U);
    var_r22 = M2C_FIELD(temp_r3_4, s32 *, 0);
    var_r23 = M2C_FIELD(temp_r3_4, s32 *, 4);
    goto block_45;
block_44:
    var_r28 = *__va_arg(arg3, 1U);
block_45:
    if (sp70 != 2) {
        goto block_47;
    }
    var_r28 = (s32) (s16) var_r28;
block_47:
    if (sp70 != 1) {
        goto block_49;
    }
    var_r28 = (s32) (s8) var_r28;
block_49:
    if (sp70 != 4) {
        goto block_52;
    }
    sp5C = sp6C;
    sp60 = (s32) sp70;
    sp64 = sp74;
    sp68 = sp78;
    temp_ret_3 = longlong2str_801F8A90(var_r22, var_r23, &sp27C, &sp5C, sp74, (s32) sp70, sp6C);
    var_r4 = (u32) (u64) temp_ret_3;
    var_r20 = temp_ret_3;
    if (var_r20 == NULL) {
        goto block_107;
    }
    goto block_53;
block_52:
    sp4C = sp6C;
    sp50 = (s32) sp70;
    sp54 = sp74;
    sp58 = sp78;
    temp_ret_4 = long2str_801F8DA4((s8) var_r28, &sp27C, &sp4C, sp74, (s32) sp70, sp6C);
    var_r4 = (u32) (u64) temp_ret_4;
    var_r20 = temp_ret_4;
    if (var_r20 == NULL) {
        goto block_107;
    }
block_53:
    var_r25 = &sp27B - var_r20;
    goto block_111;
block_54:
    if (sp70 != 3) {
        goto block_56;
    }
    var_r28 = *__va_arg(arg3, 1U);
    goto block_59;
block_56:
    if (sp70 != 4) {
        goto block_58;
    }
    temp_r3_5 = __va_arg(arg3, 2U);
    var_r22 = M2C_FIELD(temp_r3_5, s32 *, 0);
    var_r23 = M2C_FIELD(temp_r3_5, s32 *, 4);
    goto block_59;
block_58:
    var_r28 = *__va_arg(arg3, 1U);
block_59:
    if (sp70 != 2) {
        goto block_61;
    }
    var_r28 = (s32) (u16) var_r28;
block_61:
    if (sp70 != 1) {
        goto block_63;
    }
    var_r28 = (s32) (u8) var_r28;
block_63:
    if (sp70 != 4) {
        goto block_66;
    }
    sp3C = sp6C;
    sp40 = (s32) sp70;
    sp44 = sp74;
    sp48 = sp78;
    temp_ret_5 = longlong2str_801F8A90(var_r22, var_r23, &sp27C, &sp3C, sp74, (s32) sp70, sp6C);
    var_r4 = (u32) (u64) temp_ret_5;
    var_r20 = temp_ret_5;
    if (var_r20 == NULL) {
        goto block_107;
    }
    goto block_67;
block_66:
    sp2C = sp6C;
    sp30 = (s32) sp70;
    sp34 = sp74;
    sp38 = sp78;
    temp_ret_6 = long2str_801F8DA4((s8) var_r28, &sp27C, &sp2C, sp74, (s32) sp70, sp6C);
    var_r4 = (u32) (u64) temp_ret_6;
    var_r20 = temp_ret_6;
    if (var_r20 == NULL) {
        goto block_107;
    }
block_67:
    var_r25 = &sp27B - var_r20;
    goto block_111;
block_68:
    if (sp70 != 5) {
        goto block_70;
    }
    var_f1 = *__va_arg(arg3, 3U);
    goto block_71;
block_70:
    var_f1 = *__va_arg(arg3, 3U);
block_71:
    sp1C = sp6C;
    sp20 = (s32) sp70;
    sp24 = sp74;
    sp28 = sp78;
    temp_ret_7 = float2str_801F7F10(&sp27C, &sp1C, sp74, (s32) sp70, sp6C, var_f1);
    var_r4 = (u32) (u64) temp_ret_7;
    var_r20 = temp_ret_7;
    if (var_r20 == NULL) {
        goto block_107;
    }
    var_r25 = &sp27B - var_r20;
    goto block_111;
block_73:
    if (sp70 != 5) {
        goto block_75;
    }
    var_f1_2 = *__va_arg(arg3, 3U);
    goto block_76;
block_75:
    var_f1_2 = *__va_arg(arg3, 3U);
block_76:
    spC = sp6C;
    sp10 = (s32) sp70;
    sp14 = sp74;
    sp18 = sp78;
    temp_ret_8 = double2hex_801F8758(&sp27C, &spC, sp74, (s32) sp70, sp6C, var_f1_2);
    var_r4 = (u32) (u64) temp_ret_8;
    var_r20 = temp_ret_8;
    if (var_r20 == NULL) {
        goto block_107;
    }
    var_r25 = &sp27B - var_r20;
    goto block_111;
block_78:
    if (sp70 != 6) {
        goto block_83;
    }
    var_r4_2 = *__va_arg(arg3, 1U);
    if (var_r4_2 != NULL) {
        goto block_81;
    }
    var_r4_2 = &@wstringBase0_80385A98;
block_81:
    temp_ret_9 = wcstombs((u32) &sp7C, (u32) var_r4_2, 0x200U);
    var_r4 = (u32) (u64) temp_ret_9;
    if (temp_ret_9 < 0) {
        goto block_107;
    }
    var_r20 = &sp7C;
    goto block_84;
block_83:
    temp_ret_10 = __va_arg(arg3, 1U);
    var_r4 = (u32) (u64) temp_ret_10;
    var_r20 = *temp_ret_10;
block_84:
    if (var_r20 != NULL) {
        goto block_86;
    }
    var_r20 = &@stringBase0_8021CB18;
block_86:
    if (unksp6F == 0) {
        goto block_90;
    }
    var_r25 = *var_r20;
    var_r20 += 1;
    if (unksp6E == 0) {
        goto block_111;
    }
    if ((s32) var_r25 <= sp78) {
        goto block_111;
    }
    var_r25 = (u8) sp78;
    goto block_111;
block_90:
    if (unksp6E == 0) {
        goto block_93;
    }
    var_r25 = (u8) sp78;
    temp_r3_6 = memchr(var_r20, 0, (s32) var_r25);
    if (temp_r3_6 == NULL) {
        goto block_111;
    }
    var_r25 = temp_r3_6 - var_r20;
    goto block_111;
block_93:
    var_r25 = strlen((s32) var_r20, (s32) var_r4);
    goto block_111;
block_94:
    temp_r3_7 = *__va_arg(arg3, 1U);
    if ((s32) sp70 == 2) {
        goto block_102;
    }
    if ((s32) sp70 >= 2) {
        goto block_98;
    }
    if ((s32) sp70 == 0) {
        goto block_101;
    }
    goto loop_135;
block_98:
    if ((s32) sp70 == 4) {
        goto block_104;
    }
    if ((s32) sp70 >= 4) {
        goto loop_135;
    }
    goto block_103;
block_101:
    M2C_FIELD(temp_r3_7, s32 *, 0) = var_r27;
    goto loop_135;
block_102:
    M2C_FIELD(temp_r3_7, s32 *, 0) = (s16) var_r27;
    goto loop_135;
block_103:
    M2C_FIELD(temp_r3_7, s32 *, 0) = var_r27;
    goto loop_135;
block_104:
    M2C_FIELD(temp_r3_7, s32 *, 4) = var_r27;
    M2C_FIELD(temp_r3_7, s32 *, 0) = (s32) (var_r27 >> 0x1F);
    goto loop_135;
block_105:
    var_r20 = &sp7C;
    var_r25 = 1;
    sp7C = (u8) *__va_arg(arg3, 1U);
    goto block_111;
block_106:
    var_r20 = &sp7C;
    sp7C = 0x25;
    var_r25 = 1;
    goto block_111;
block_107:
    temp_r3 = strlen((s32) temp_r3_2, (s32) var_r4);
    if (temp_r3 == 0) {
        goto block_110;
    }
    if (arg0(arg1, (u8 *) temp_r3_2) != 0U) {
        goto block_110;
    }
    return -1;
block_110:
    return var_r27 + temp_r3;
block_111:
    var_r19 = var_r25;
    if ((u8) sp6C == 0) {
        goto block_125;
    }
    var_r0 = 0x20;
    if ((u8) sp6C != 2) {
        goto block_114;
    }
    var_r0 = 0x30;
block_114:
    sp9 = var_r0;
    temp_r0 = *var_r20;
    if ((s8) temp_r0 == 0x2B) {
        goto block_117;
    }
    if ((s8) temp_r0 == 0x2D) {
        goto block_117;
    }
    if ((s8) temp_r0 != 0x20) {
        goto loop_124;
    }
block_117:
    if ((s32) sp9 != 0x30) {
        goto loop_124;
    }
    if (arg0(arg1, var_r20, 1U) != 0U) {
        goto block_120;
    }
    return -1;
block_120:
    var_r20 += 1;
    var_r25 -= 1;
    goto loop_124;
block_121:
    if (arg0(arg1, &sp9, 1U) != 0U) {
        goto block_123;
    }
    return -1;
block_123:
    var_r19 += 1;
loop_124:
    if ((s32) var_r19 < sp74) {
        goto block_121;
    }
block_125:
    if ((s32) var_r25 == 0) {
        goto block_128;
    }
    if (arg0(arg1, var_r20, var_r25) != 0U) {
        goto block_128;
    }
    return -1;
block_128:
    if ((u8) sp6C != 0) {
        goto block_134;
    }
    goto loop_133;
block_130:
    sp8 = 0x20;
    if (arg0(arg1, &sp8, 1U) != 0U) {
        goto block_132;
    }
    return -1;
block_132:
    var_r19 += 1;
loop_133:
    if ((s32) var_r19 < sp74) {
        goto block_130;
    }
block_134:
    var_r27 += var_r19;
loop_135:
    if ((s8) *var_r26 != 0) {
        goto block_1;
    }
block_136:
    return var_r27;
}