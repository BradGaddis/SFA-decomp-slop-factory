#include "types.h"

extern f32 fn_800C25B8();                           /* extern */
extern s32 fn_80126758();                           /* extern */
extern u8 fn_80126778();                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8024E584;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_803854BC;
extern u8 lbl_80385E10;
extern void *lbl_80385F88;
extern void *lbl_80385F8C;
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FEC;
extern const f32 lbl_80388FF0;
extern f32 lbl_80389010;
extern f32 lbl_80389014;
extern const f32 lbl_80389038;
extern const f32 lbl_80389068;
extern const f32 lbl_80389074;
extern const f32 lbl_80389078;
extern f32 lbl_80389080;
extern f32 lbl_80389098;
extern f32 lbl_803890B8;
extern const f32 lbl_803890C4;
extern const f32 lbl_803890C8;
extern const f32 lbl_803890CC;
extern const f32 lbl_803890D8;
extern const f32 lbl_803890E0;
extern f32 lbl_803890E4;

u32 fn_800BB370(u32 arg0, u32 arg1, f32 farg0) {
    s32 spC;
    f32 sp8;
    M2C_UNK *var_r25;
    f32 temp_f1;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    s32 temp_ret_72;
    s32 temp_ret_73;
    s16 var_r4;
    s32 temp_r0_10;
    s32 temp_r0_6;
    s32 temp_r23;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r24_3;
    s32 temp_r24_4;
    s32 temp_r3_13;
    s32 temp_r3_7;
    s32 temp_ret_54;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r26;
    s32 var_r5;
    s32 var_r6;
    s8 temp_r29;
    s8 var_r0_10;
    s8 var_r0_3;
    s8 var_r0_4;
    s8 var_r0_5;
    s8 var_r0_6;
    s8 var_r0_7;
    s8 var_r0_8;
    s8 var_r0_9;
    u16 temp_r0;
    u16 temp_r0_11;
    u16 temp_r0_3;
    u16 temp_r0_8;
    u16 temp_r24_5;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_10;
    u32 temp_ret_11;
    u32 temp_ret_12;
    u32 temp_ret_13;
    u32 temp_ret_16;
    u32 temp_ret_17;
    u32 temp_ret_18;
    u32 temp_ret_22;
    u32 temp_ret_23;
    u32 temp_ret_24;
    u32 temp_ret_39;
    u32 temp_ret_44;
    u32 temp_ret_45;
    u32 temp_ret_46;
    u32 temp_ret_47;
    u32 temp_ret_48;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_8;
    u32 temp_ret_9;
    u32 var_r24;
    u8 temp_r0_12;
    u8 temp_r0_13;
    u8 temp_r0_2;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_7;
    u8 temp_r0_9;
    u8 temp_r3_14;
    u8 temp_r3_3;
    u8 temp_r3_4;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_ret_53;
    u8 temp_ret_55;
    u8 temp_ret_56;
    u8 temp_ret_57;
    u8 temp_ret_60;
    u8 temp_ret_61;
    u8 temp_ret_63;
    void *temp_r27;
    void *temp_r3_10;
    void *temp_r3_11;
    void *temp_r3_12;
    void *temp_r3_15;
    void *temp_r3_2;
    void *temp_r3_8;
    void *temp_r3_9;
    void *temp_r6;
    void *temp_ret_14;
    void *temp_ret_15;
    void *temp_ret_19;
    void *temp_ret_20;
    void *temp_ret_21;
    void *temp_ret_25;
    void *temp_ret_26;
    void *temp_ret_27;
    void *temp_ret_28;
    void *temp_ret_29;
    void *temp_ret_2;
    void *temp_ret_30;
    void *temp_ret_31;
    void *temp_ret_32;
    void *temp_ret_33;
    void *temp_ret_34;
    void *temp_ret_35;
    void *temp_ret_36;
    void *temp_ret_37;
    void *temp_ret_38;
    void *temp_ret_3;
    void *temp_ret_40;
    void *temp_ret_41;
    void *temp_ret_42;
    void *temp_ret_43;
    void *temp_ret_49;
    void *temp_ret_50;
    void *temp_ret_51;
    void *temp_ret_52;
    void *temp_ret_58;
    void *temp_ret_59;
    void *temp_ret_62;
    void *temp_ret_64;
    void *temp_ret_65;
    void *temp_ret_66;
    void *temp_ret_67;
    void *temp_ret_68;
    void *temp_ret_69;
    void *temp_ret_6;
    void *temp_ret_70;
    void *temp_ret_71;
    void *temp_ret_74;
    void *temp_ret_75;
    void *temp_ret_76;
    void *temp_ret_77;
    void *temp_ret_78;
    void *temp_ret_79;
    void *temp_ret_7;
    void *temp_ret_80;
    void *temp_ret_81;
    void *temp_ret_82;
    void *temp_ret_83;
    void *temp_ret_84;
    void *temp_ret_85;
    void *temp_ret_86;
    void *temp_ret_87;
    void *temp_ret_88;
    void *temp_ret_89;
    void *temp_ret_90;
    void *temp_ret_91;
    void *temp_ret_92;
    void *temp_ret_93;
    void *temp_ret_94;

    temp_ret = fn_8001DBB8(0U);
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        goto block_2;
    }
    return 0U;
block_2:
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0xDE) > 0) {
        goto block_4;
    }
    return 0U;
block_4:
    temp_r27 = lbl_80385F88;
    temp_r29 = (s8) lbl_80385E10;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0xE) {
        goto block_15;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 5U) {
        goto block_15;
    }
    if (!(temp_r27 == NULL)) {
        return 0U;
    }
        goto block_8;
        }
        var_r5 = M2C_FIELD(temp_r27, s32 *, 0x184);
        goto block_9;
        block_8:
        var_r5 = 0;
        block_9:
        if (temp_r27 == NULL) {
        goto block_11;
        }
        var_r0 = M2C_FIELD(temp_r27, s32 *, 0x180);
        goto block_12;
        block_11:
        var_r0 = 0;
        block_12:
        var_r6 = var_r0;
        if (var_r5 == 0) {
        goto block_14;
        }
        var_f1 = lbl_80389098 * (f32) (var_r5 - var_r0);
        var_f31 = var_f1 / (f32) var_r5;
        goto block_16;
        block_14:
        var_f31 = lbl_80389098;
        goto block_16;
        block_15:
        var_f31 = lbl_80389098;
        var_r5 = 0;
        var_r6 = 0;
        block_16:
        var_r25 = &lbl_8024E584;
        var_r26 = 0;
        goto loop_738;
        block_17:
        if ((u8) M2C_FIELD(var_r25, u8 *, 0xD) != 0) {
        goto block_19;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x18);
        if (!(var_f1 > lbl_80388FE8)) {
        goto block_20;
        }
        block_19:
        var_r0_2 = 1;
        goto block_21;
        block_20:
        var_r0_2 = 0;
        block_21:
        if (var_r0_2 != 0) {
        goto block_737;
        }
        temp_r0 = M2C_FIELD(var_r25, u16 *, 4);
        if ((s32) temp_r0 == 0x271) {
        goto block_429;
        }
        if ((s32) temp_r0 >= 0x271) {
        goto block_102;
        }
        if ((s32) temp_r0 == 0x24F) {
        goto block_737;
        }
        if ((s32) temp_r0 >= 0x24F) {
        goto block_64;
        }
        if ((s32) temp_r0 == 0x23F) {
        goto block_214;
        }
        if ((s32) temp_r0 >= 0x23F) {
        goto block_46;
        }
        if ((s32) temp_r0 == 0x238) {
        goto block_248;
        }
        if ((s32) temp_r0 >= 0x238) {
        goto block_39;
        }
        if ((s32) temp_r0 == 0x232) {
        goto block_182;
        }
        if ((s32) temp_r0 >= 0x232) {
        goto block_36;
        }
        if ((s32) temp_r0 == 0x14) {
        goto block_517;
        }
        if ((s32) temp_r0 < 0x14) {
        goto block_737;
        }
        if ((s32) temp_r0 >= 0x231) {
        goto block_250;
        }
        goto block_737;
        block_36:
        if ((s32) temp_r0 == 0x234) {
        goto block_360;
        }
        if ((s32) temp_r0 >= 0x234) {
        goto block_737;
        }
        goto block_356;
        block_39:
        if ((s32) temp_r0 == 0x23C) {
        goto block_329;
        }
        if ((s32) temp_r0 >= 0x23C) {
        goto block_44;
        }
        if ((s32) temp_r0 == 0x23A) {
        goto block_305;
        }
        if ((s32) temp_r0 >= 0x23A) {
        goto block_308;
        }
        goto block_298;
        block_44:
        if ((s32) temp_r0 >= 0x23E) {
        goto block_212;
        }
        goto block_207;
        block_46:
        if ((s32) temp_r0 == 0x247) {
        goto block_270;
        }
        if ((s32) temp_r0 >= 0x247) {
        goto block_56;
        }
        if ((s32) temp_r0 == 0x243) {
        goto block_345;
        }
        if ((s32) temp_r0 >= 0x243) {
        goto block_53;
        }
        if ((s32) temp_r0 == 0x241) {
        goto block_241;
        }
        if ((s32) temp_r0 >= 0x241) {
        goto block_289;
        }
        goto block_234;
        block_53:
        if ((s32) temp_r0 == 0x245) {
        goto block_180;
        }
        if ((s32) temp_r0 >= 0x245) {
        goto block_184;
        }
        goto block_175;
        block_56:
        if ((s32) temp_r0 == 0x24B) {
        goto block_216;
        }
        if ((s32) temp_r0 >= 0x24B) {
        goto block_61;
        }
        if ((s32) temp_r0 == 0x249) {
        goto block_275;
        }
        if ((s32) temp_r0 >= 0x249) {
        goto block_277;
        }
        goto block_273;
        block_61:
        if ((s32) temp_r0 == 0x24D) {
        goto block_737;
        }
        if ((s32) temp_r0 >= 0x24D) {
        goto block_243;
        }
        goto block_228;
        block_64:
        if ((s32) temp_r0 == 0x261) {
        goto block_383;
        }
        if ((s32) temp_r0 >= 0x261) {
        goto block_84;
        }
        if ((s32) temp_r0 == 0x259) {
        goto block_318;
        }
        if ((s32) temp_r0 >= 0x259) {
        goto block_76;
        }
        if ((s32) temp_r0 == 0x253) {
        goto block_296;
        }
        if ((s32) temp_r0 >= 0x253) {
        goto block_73;
        }
        if ((s32) temp_r0 == 0x251) {
        goto block_291;
        }
        if ((s32) temp_r0 >= 0x251) {
        goto block_737;
        }
        goto block_282;
        block_73:
        if ((s32) temp_r0 >= 0x258) {
        goto block_311;
        }
        if ((s32) temp_r0 >= 0x255) {
        goto block_737;
        }
        goto block_279;
        block_76:
        if ((s32) temp_r0 == 0x25D) {
        goto block_197;
        }
        if ((s32) temp_r0 >= 0x25D) {
        goto block_81;
        }
        if ((s32) temp_r0 == 0x25B) {
        goto block_350;
        }
        if ((s32) temp_r0 >= 0x25B) {
        goto block_362;
        }
        goto block_321;
        block_81:
        if ((s32) temp_r0 == 0x25F) {
        goto block_339;
        }
        if ((s32) temp_r0 >= 0x25F) {
        goto block_342;
        }
        goto block_193;
        block_84:
        if ((s32) temp_r0 == 0x269) {
        goto block_381;
        }
        if ((s32) temp_r0 >= 0x269) {
        goto block_94;
        }
        if ((s32) temp_r0 == 0x265) {
        goto block_408;
        }
        if ((s32) temp_r0 >= 0x265) {
        goto block_91;
        }
        if ((s32) temp_r0 == 0x263) {
        goto block_369;
        }
        if ((s32) temp_r0 >= 0x263) {
        goto block_374;
        }
        goto block_364;
        block_91:
        if ((s32) temp_r0 == 0x267) {
        goto block_418;
        }
        if ((s32) temp_r0 >= 0x267) {
        goto block_376;
        }
        goto block_737;
        block_94:
        if ((s32) temp_r0 == 0x26D) {
        goto block_420;
        }
        if ((s32) temp_r0 >= 0x26D) {
        goto block_99;
        }
        if ((s32) temp_r0 == 0x26B) {
        goto block_404;
        }
        if ((s32) temp_r0 >= 0x26B) {
        goto block_406;
        }
        goto block_399;
        block_99:
        if ((s32) temp_r0 == 0x26F) {
        goto block_395;
        }
        if ((s32) temp_r0 >= 0x26F) {
        goto block_424;
        }
        goto block_390;
        block_102:
        if ((s32) temp_r0 == 0x2B0) {
        goto block_655;
        }
        if ((s32) temp_r0 >= 0x2B0) {
        goto block_139;
        }
        if ((s32) temp_r0 == 0x2A0) {
        goto block_538;
        }
        if ((s32) temp_r0 >= 0x2A0) {
        goto block_121;
        }
        if ((s32) temp_r0 == 0x28D) {
        goto block_486;
        }
        if ((s32) temp_r0 >= 0x28D) {
        goto block_114;
        }
        if ((s32) temp_r0 == 0x27E) {
        goto block_446;
        }
        if ((s32) temp_r0 >= 0x27E) {
        goto block_112;
        }
        if ((s32) temp_r0 == 0x273) {
        goto block_438;
        }
        goto block_737;
        block_112:
        if ((s32) temp_r0 == 0x287) {
        goto block_467;
        }
        goto block_737;
        block_114:
        if ((s32) temp_r0 == 0x29C) {
        goto block_547;
        }
        if ((s32) temp_r0 >= 0x29C) {
        goto block_118;
        }
        if ((s32) temp_r0 == 0x299) {
        goto block_465;
        }
        goto block_737;
        block_118:
        if ((s32) temp_r0 == 0x29E) {
        goto block_616;
        }
        if ((s32) temp_r0 >= 0x29E) {
        goto block_531;
        }
        goto block_602;
        block_121:
        if ((s32) temp_r0 == 0x2A8) {
        goto block_594;
        }
        if ((s32) temp_r0 >= 0x2A8) {
        goto block_131;
        }
        if ((s32) temp_r0 == 0x2A4) {
        goto block_509;
        }
        if ((s32) temp_r0 >= 0x2A4) {
        goto block_128;
        }
        if ((s32) temp_r0 == 0x2A2) {
        goto block_667;
        }
        if ((s32) temp_r0 >= 0x2A2) {
        goto block_504;
        }
        goto block_554;
        block_128:
        if ((s32) temp_r0 == 0x2A6) {
        goto block_568;
        }
        if ((s32) temp_r0 >= 0x2A6) {
        goto block_579;
        }
        goto block_607;
        block_131:
        if ((s32) temp_r0 == 0x2AC) {
        goto block_600;
        }
        if ((s32) temp_r0 >= 0x2AC) {
        goto block_136;
        }
        if ((s32) temp_r0 == 0x2AA) {
        goto block_550;
        }
        if ((s32) temp_r0 >= 0x2AA) {
        goto block_552;
        }
        goto block_586;
        block_136:
        if ((s32) temp_r0 == 0x2AE) {
        goto block_683;
        }
        if ((s32) temp_r0 >= 0x2AE) {
        goto block_737;
        }
        goto block_511;
        block_139:
        if ((s32) temp_r0 == 0x2C0) {
        goto block_584;
        }
        if ((s32) temp_r0 >= 0x2C0) {
        goto block_159;
        }
        if ((s32) temp_r0 == 0x2B8) {
        goto block_609;
        }
        if ((s32) temp_r0 >= 0x2B8) {
        goto block_151;
        }
        if ((s32) temp_r0 == 0x2B4) {
        goto block_628;
        }
        if ((s32) temp_r0 >= 0x2B4) {
        goto block_148;
        }
        if ((s32) temp_r0 == 0x2B2) {
        goto block_574;
        }
        if ((s32) temp_r0 >= 0x2B2) {
        goto block_653;
        }
        goto block_737;
        block_148:
        if ((s32) temp_r0 == 0x2B6) {
        goto block_515;
        }
        if ((s32) temp_r0 >= 0x2B6) {
        goto block_605;
        }
        goto block_513;
        block_151:
        if ((s32) temp_r0 == 0x2BC) {
        goto block_519;
        }
        if ((s32) temp_r0 >= 0x2BC) {
        goto block_156;
        }
        if ((s32) temp_r0 == 0x2BA) {
        goto block_657;
        }
        if ((s32) temp_r0 >= 0x2BA) {
        goto block_737;
        }
        goto block_619;
        block_156:
        if ((s32) temp_r0 == 0x2BE) {
        goto block_665;
        }
        if ((s32) temp_r0 >= 0x2BE) {
        goto block_651;
        }
        goto block_622;
        block_159:
        if ((s32) temp_r0 == 0x2C8) {
        goto block_721;
        }
        if ((s32) temp_r0 >= 0x2C8) {
        goto block_169;
        }
        if ((s32) temp_r0 == 0x2C4) {
        goto block_614;
        }
        if ((s32) temp_r0 >= 0x2C4) {
        goto block_166;
        }
        if ((s32) temp_r0 == 0x2C2) {
        goto block_719;
        }
        if ((s32) temp_r0 >= 0x2C2) {
        goto block_687;
        }
        goto block_612;
        block_166:
        if ((s32) temp_r0 == 0x2C6) {
        goto block_589;
        }
        if ((s32) temp_r0 >= 0x2C6) {
        goto block_717;
        }
        goto block_737;
        block_169:
        if ((s32) temp_r0 == 0x2CB) {
        goto block_576;
        }
        if ((s32) temp_r0 >= 0x2CB) {
        goto block_173;
        }
        if ((s32) temp_r0 >= 0x2CA) {
        goto block_737;
        }
        goto block_625;
        block_173:
        if ((s32) temp_r0 == 0x63A) {
        goto block_443;
        }
        goto block_737;
        block_175:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_178;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_178:
        if (!(var_f1 > lbl_80388FF0)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x244);
        goto block_737;
        block_180:
        temp_ret_2 = (void *) (fn_800C2D64(0x244));
        var_f1 = (*( f32 *)(void *)&(temp_ret_2));
        if ((u8) M2C_FIELD(temp_ret_2, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x245);
        goto block_737;
        block_182:
        temp_ret_3 = (void *) (fn_800C2D64(0x245));
        var_f1 = (*( f32 *)(void *)&(temp_ret_3));
        if ((u8) M2C_FIELD(temp_ret_3, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x232);
        goto block_737;
        block_184:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        temp_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(temp_f1 < lbl_80388FE8)) {
        goto block_187;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        block_187:
        temp_ret_4 = fn_80126B18(0U, 0xC8U, temp_f1, ((s32)0), ((s32)0));
        if (temp_ret_4 != 0) {
        goto block_190;
        }
        temp_ret_5 = fn_80126B18(0U, 0x190U, (*( f32 *)(void *)&(temp_ret_4)), ((s32)0), ((s32)0));
        if (temp_ret_5 != 0) {
        goto block_190;
        }
        if (fn_80126B18(0U, 0x258U, (*( f32 *)(void *)&(temp_ret_5)), ((s32)0), ((s32)0)) == 0) {
        goto block_191;
        }
        block_190:
        temp_ret_6 = (void *) (fn_800C2D64(0x246));
        var_f1 = (*( f32 *)(void *)&(temp_ret_6));
        M2C_FIELD(temp_ret_6, s8 *, 0xD) = 5;
        goto block_737;
        block_191:
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 > lbl_80389078)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x246);
        goto block_737;
        block_193:
        if ((u8) M2C_FIELD(fn_800C2D64(0x246), u8 *, 0xD) != 4) {
        goto block_195;
        }
        fn_800C25B8(0x25E);
        block_195:
        temp_ret_7 = (void *) (fn_800C2D64(0x25D));
        var_f1 = (*( f32 *)(void *)&(temp_ret_7));
        if ((u8) M2C_FIELD(temp_ret_7, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x25E);
        goto block_737;
        block_197:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        if (temp_r29 <= 0) {
        goto block_737;
        }
        var_f1_2 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1_2 < lbl_80388FE8)) {
        goto block_201;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_203;
        block_201:
        if (!(var_f1_2 > lbl_80389074)) {
        goto block_203;
        }
        var_f1_2 = fn_800C25B8(0x25D);
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
        block_203:
        temp_ret_8 = fn_80126B18(0U, 0xC8U, var_f1_2, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_8));
        if (temp_ret_8 != 0) {
        goto block_206;
        }
        temp_ret_9 = fn_80126B18(0U, 0x190U, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_9));
        if (temp_ret_9 != 0) {
        goto block_206;
        }
        temp_ret_10 = fn_80126B18(0U, 0x258U, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_10));
        if (temp_ret_10 == 0) {
        goto block_737;
        }
        block_206:
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
        goto block_737;
        block_207:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        temp_ret_11 = fn_80126B18(0U, 0xC8U, var_f1, ((s32)0), ((s32)0));
        if (temp_ret_11 != 0) {
        goto block_211;
        }
        temp_ret_12 = fn_80126B18(0U, 0x190U, (*( f32 *)(void *)&(temp_ret_11)), ((s32)0), ((s32)0));
        if (temp_ret_12 != 0) {
        goto block_211;
        }
        temp_ret_13 = fn_80126B18(0U, 0x258U, (*( f32 *)(void *)&(temp_ret_12)), ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_13));
        if (temp_ret_13 == 0) {
        goto block_737;
        }
        block_211:
        var_f1 = fn_800C25B8(0x23D);
        goto block_737;
        block_212:
        temp_ret_14 = (void *) (fn_800C2D64(0x23D));
        var_f1 = (*( f32 *)(void *)&(temp_ret_14));
        if ((u8) M2C_FIELD(temp_ret_14, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x23E);
        goto block_737;
        block_214:
        temp_ret_15 = (void *) (fn_800C2D64(0x23E));
        var_f1 = (*( f32 *)(void *)&(temp_ret_15));
        if ((u8) M2C_FIELD(temp_ret_15, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x23F);
        goto block_737;
        block_216:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        if (temp_r29 != 3) {
        goto block_227;
        }
        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) != 0) {
        goto block_223;
        }
        temp_ret_16 = fn_80126B18(0U, 0xC8U, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_16));
        if (temp_ret_16 != 0) {
        goto block_222;
        }
        temp_ret_17 = fn_80126B18(0U, 0x190U, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_17));
        if (temp_ret_17 != 0) {
        goto block_222;
        }
        temp_ret_18 = fn_80126B18(0U, 0x258U, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_18));
        if (temp_ret_18 == 0) {
        goto block_737;
        }
        block_222:
        M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
        goto block_737;
        block_223:
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_225;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_225:
        if (!(var_f1 > lbl_80389078)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x24B);
        goto block_737;
        block_227:
        temp_ret_19 = (void *) (fn_800C2D64(0x24B));
        var_f1 = (*( f32 *)(void *)&(temp_ret_19));
        M2C_FIELD(temp_ret_19, s8 *, 0xD) = 5;
        goto block_737;
        block_228:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        if ((void *) lbl_80385F8C == NULL) {
        goto block_231;
        }
        var_r0_3 = (s8) M2C_FIELD(lbl_80385F8C, u8 *, 0x148);
        goto block_737;
        block_231:
        var_r0_3 = 0;
        block_232:
        if (var_r0_3 == 0) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x24C);
        goto block_737;
        block_234:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        temp_r0_2 = M2C_FIELD(var_r25, u8 *, 0xF);
        if (temp_r0_2 == 0) {
        goto block_240;
        }
        if ((s32) temp_r0_2 == temp_r29) {
        goto block_239;
        }
        if (temp_r29 != 2) {
        goto block_239;
        }
        var_f1 = fn_800C25B8(0x240);
        block_239:
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
        goto block_737;
        block_240:
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
        goto block_737;
        block_241:
        temp_ret_20 = (void *) (fn_800C2D64(0x240));
        var_f1 = (*( f32 *)(void *)&(temp_ret_20));
        if ((u8) M2C_FIELD(temp_ret_20, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x241);
        goto block_737;
        block_243:
        if ((u8) M2C_FIELD(fn_800C2D64(0x241), u8 *, 0xD) != 4) {
        goto block_246;
        }
        if (!(M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
        goto block_246;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        block_246:
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 > lbl_80389014)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x24E);
        goto block_737;
        block_248:
        temp_ret_21 = (void *) (fn_800C2D64(0x24E));
        var_f1 = (*( f32 *)(void *)&(temp_ret_21));
        if ((u8) M2C_FIELD(temp_ret_21, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x238);
        goto block_737;
        block_250:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        var_r24 = 0;
        if (M2C_FIELD(var_r25, u16 *, 0x10) & 1) {
        goto block_254;
        }
        temp_ret_22 = fn_80126B18(0U, 0x4B0U, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_22));
        if (temp_ret_22 == 0) {
        goto block_254;
        }
        var_r24 = 1;
        block_254:
        if (M2C_FIELD(var_r25, u16 *, 0x10) & 2) {
        goto block_257;
        }
        temp_ret_23 = fn_80126B18(0U, 0x578U, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_23));
        if (temp_ret_23 == 0) {
        goto block_257;
        }
        var_r24 |= 2;
        block_257:
        if (M2C_FIELD(var_r25, u16 *, 0x10) & 4) {
        goto block_260;
        }
        temp_ret_24 = fn_80126B18(0U, 0x640U, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_24));
        if (temp_ret_24 == 0) {
        goto block_260;
        }
        var_r24 |= 4;
        block_260:
        temp_r0_3 = M2C_FIELD(var_r25, u16 *, 0x10);
        if (temp_r0_3 != 0) {
        goto block_262;
        }
        M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (temp_r0_3 | var_r24);
        goto block_737;
        block_262:
        if (var_r24 == 0) {
        goto block_737;
        }
        if ((s32) M2C_FIELD(var_r25, u8 *, 0xF) == temp_r29) {
        goto block_737;
        }
        if (temp_r29 != 2) {
        goto block_267;
        }
        temp_ret_25 = (void *) (fn_800C2D64(0x238));
        var_f1 = (*( f32 *)(void *)&(temp_ret_25));
        if ((u8) M2C_FIELD(temp_ret_25, u8 *, 0xD) != 5) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x231);
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
        M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) | var_r24);
        goto block_737;
        block_267:
        if (temp_r29 != 1) {
        goto block_737;
        }
        temp_ret_26 = (void *) (fn_800C2D64(0x253));
        var_f1 = (*( f32 *)(void *)&(temp_ret_26));
        if ((u8) M2C_FIELD(temp_ret_26, u8 *, 0xD) != 5) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x231);
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
        M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) | var_r24);
        goto block_737;
        block_270:
        temp_ret_27 = (void *) (fn_800C2D64(0x231));
        var_f1 = (*( f32 *)(void *)&(temp_ret_27));
        if ((u8) M2C_FIELD(temp_ret_27, u8 *, 0xD) != 4) {
        goto block_737;
        }
        if (temp_r29 != 2) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x247);
        goto block_737;
        block_273:
        temp_ret_28 = (void *) (fn_800C2D64(0x247));
        var_f1 = (*( f32 *)(void *)&(temp_ret_28));
        if ((u8) M2C_FIELD(temp_ret_28, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x248);
        goto block_737;
        block_275:
        temp_ret_29 = (void *) (fn_800C2D64(0x248));
        var_f1 = (*( f32 *)(void *)&(temp_ret_29));
        if ((u8) M2C_FIELD(temp_ret_29, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x249);
        goto block_737;
        block_277:
        temp_ret_30 = (void *) (fn_800C2D64(0x249));
        var_f1 = (*( f32 *)(void *)&(temp_ret_30));
        if ((u8) M2C_FIELD(temp_ret_30, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x24A);
        goto block_737;
        block_279:
        temp_ret_31 = (void *) (fn_800C2D64(0x231));
        var_f1 = (*( f32 *)(void *)&(temp_ret_31));
        if ((u8) M2C_FIELD(temp_ret_31, u8 *, 0xD) != 4) {
        goto block_737;
        }
        if (temp_r29 != 1) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x254);
        goto block_737;
        block_282:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        temp_r0_4 = M2C_FIELD(var_r25, u8 *, 0xF);
        if (temp_r0_4 == 0) {
        goto block_288;
        }
        if ((s32) temp_r0_4 == temp_r29) {
        goto block_287;
        }
        if (temp_r29 != 1) {
        goto block_287;
        }
        var_f1 = fn_800C25B8(0x250);
        block_287:
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
        goto block_737;
        block_288:
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
        goto block_737;
        block_289:
        temp_ret_32 = (void *) (fn_800C2D64(0x250));
        var_f1 = (*( f32 *)(void *)&(temp_ret_32));
        if ((u8) M2C_FIELD(temp_ret_32, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x242);
        goto block_737;
        block_291:
        if ((u8) M2C_FIELD(fn_800C2D64(0x242), u8 *, 0xD) != 4) {
        goto block_294;
        }
        if (!(M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
        goto block_294;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        block_294:
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 > lbl_80389068)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x251);
        goto block_737;
        block_296:
        temp_ret_33 = (void *) (fn_800C2D64(0x251));
        var_f1 = (*( f32 *)(void *)&(temp_ret_33));
        if ((u8) M2C_FIELD(temp_ret_33, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x253);
        goto block_737;
        block_298:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_301;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_301:
        if (!(var_f1 > lbl_803890D8)) {
        goto block_737;
        }
        if (temp_r29 < 1) {
        goto block_304;
        }
        var_f1 = fn_800C25B8(0x239);
        goto block_737;
        block_304:
        temp_ret_34 = (void *) (fn_800C2D64(0x239));
        var_f1 = (*( f32 *)(void *)&(temp_ret_34));
        M2C_FIELD(temp_ret_34, s8 *, 0xD) = 5;
        goto block_737;
        block_305:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        temp_ret_35 = (void *) (fn_800C2D64(0x239));
        var_f1 = (*( f32 *)(void *)&(temp_ret_35));
        if ((u8) M2C_FIELD(temp_ret_35, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x23A);
        goto block_737;
        block_308:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        temp_ret_36 = (void *) (fn_800C2D64(0x23A));
        var_f1 = (*( f32 *)(void *)&(temp_ret_36));
        if ((u8) M2C_FIELD(temp_ret_36, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x23B);
        goto block_737;
        block_311:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        temp_r0_5 = M2C_FIELD(var_r25, u8 *, 0xF);
        if (temp_r0_5 == 0) {
        goto block_317;
        }
        if ((s32) temp_r0_5 == temp_r29) {
        goto block_316;
        }
        if (temp_r29 != 0) {
        goto block_316;
        }
        var_f1 = fn_800C25B8(0x258);
        block_316:
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
        goto block_737;
        block_317:
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
        goto block_737;
        block_318:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        temp_ret_37 = (void *) (fn_800C2D64(0x258));
        var_f1 = (*( f32 *)(void *)&(temp_ret_37));
        if ((u8) M2C_FIELD(temp_ret_37, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x259);
        goto block_737;
        block_321:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) != 0) {
        goto block_325;
        }
        temp_ret_38 = (void *) (fn_800C2D64(0x259));
        var_f1 = (*( f32 *)(void *)&(temp_ret_38));
        if ((u8) M2C_FIELD(temp_ret_38, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x25A);
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
        goto block_737;
        block_325:
        temp_ret_39 = fn_80126B18(0U, 0x3E8U, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_39));
        if (temp_ret_39 != 0) {
        goto block_328;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 > lbl_80389074)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x25A);
        goto block_737;
        block_328:
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_329:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_332;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_332:
        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) != 0) {
        goto block_337;
        }
        if (!(var_f1 < lbl_803890B8)) {
        goto block_336;
        }
        temp_ret_40 = (void *) (fn_800C2D64(0x25A));
        var_f1 = (*( f32 *)(void *)&(temp_ret_40));
        if ((u8) M2C_FIELD(temp_ret_40, u8 *, 0xD) != 4) {
        goto block_737;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
        goto block_737;
        block_336:
        temp_ret_41 = (void *) (fn_800C2D64(0x23C));
        var_f1 = (*( f32 *)(void *)&(temp_ret_41));
        M2C_FIELD(temp_ret_41, s8 *, 0xD) = 5;
        goto block_737;
        block_337:
        if (!(var_f1 > lbl_80389068)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x23C);
        goto block_737;
        block_339:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        temp_ret_42 = (void *) (fn_800C2D64(0x23C));
        var_f1 = (*( f32 *)(void *)&(temp_ret_42));
        if ((u8) M2C_FIELD(temp_ret_42, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x25F);
        goto block_737;
        block_342:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        temp_ret_43 = (void *) (fn_800C2D64(0x25F));
        var_f1 = (*( f32 *)(void *)&(temp_ret_43));
        if ((u8) M2C_FIELD(temp_ret_43, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x260);
        goto block_737;
        block_345:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        if (temp_r29 != 0) {
        goto block_737;
        }
        temp_ret_44 = fn_80126B18(0U, 0x3E8U, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_44));
        if (temp_ret_44 == 0) {
        goto block_737;
        }
        temp_ret_45 = fn_80126B18(0U, 0x3EDU, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_45));
        if (temp_ret_45 != 0) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x243);
        goto block_737;
        block_350:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x100);
        if (temp_r3_2 == NULL) {
        goto block_737;
        }
        if ((u8) M2C_FIELD(temp_r3_2, u8 *, 4) != 7) {
        goto block_737;
        }
        temp_ret_46 = fn_80126B18(0U, 0x3E9U, var_f1, ((s32)0), ((s32)0));
        if (temp_ret_46 != 0) {
        goto block_355;
        }
        temp_ret_47 = fn_80126B18(0U, 0x3EAU, (*( f32 *)(void *)&(temp_ret_46)), ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_47));
        if (temp_ret_47 == 0) {
        goto block_737;
        }
        block_355:
        var_f1 = fn_800C25B8(0x25B);
        goto block_737;
        block_356:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 1) {
        goto block_737;
        }
        if (temp_r29 <= 0) {
        goto block_737;
        }
        temp_ret_48 = fn_80126B18(0U, 0x3E8U, var_f1, ((s32)0), ((s32)0));
        var_f1 = (*( f32 *)(void *)&(temp_ret_48));
        if (temp_ret_48 == 0) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x233);
        goto block_737;
        block_360:
        temp_ret_49 = (void *) (fn_800C2D64(0x233));
        var_f1 = (*( f32 *)(void *)&(temp_ret_49));
        if ((u8) M2C_FIELD(temp_ret_49, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x234);
        goto block_737;
        block_362:
        temp_ret_50 = (void *) (fn_800C2D64(0x234));
        var_f1 = (*( f32 *)(void *)&(temp_ret_50));
        if ((u8) M2C_FIELD(temp_ret_50, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x25C);
        goto block_737;
        block_364:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 2) {
        goto block_737;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_367;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_367:
        if (!(var_f1 > lbl_80388FF0)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x262);
        goto block_737;
        block_369:
        if ((u8) M2C_FIELD(fn_800C2D64(0x262), u8 *, 0xD) != 4) {
        goto block_372;
        }
        if (!(M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
        goto block_372;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        block_372:
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 > lbl_80388FEC)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x263);
        goto block_737;
        block_374:
        temp_ret_51 = (void *) (fn_800C2D64(0x263));
        var_f1 = (*( f32 *)(void *)&(temp_ret_51));
        if ((u8) M2C_FIELD(temp_ret_51, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x264);
        goto block_737;
        block_376:
        if ((u8) M2C_FIELD(fn_800C2D64(0x264), u8 *, 0xD) != 4) {
        goto block_379;
        }
        if (!(M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
        goto block_379;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        block_379:
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 > lbl_80388FF0)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x268);
        goto block_737;
        block_381:
        temp_ret_52 = (void *) (fn_800C2D64(0x268));
        var_f1 = (*( f32 *)(void *)&(temp_ret_52));
        if ((u8) M2C_FIELD(temp_ret_52, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x269);
        goto block_737;
        block_383:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 2) {
        goto block_737;
        }
        temp_ret_53 = fn_80126D64();
        var_f1 = (*( f32 *)(void *)&(temp_ret_53));
        if (temp_ret_53 > 0x22U) {
        goto block_737;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_388;
        }
        temp_ret_54 = fn_80126E1C(0x33);
        var_f1 = (*( f32 *)(void *)&(temp_ret_54));
        if ((temp_ret_54 % 20) != 0) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x261);
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_388:
        if (!(var_f1 > lbl_803890C4)) {
        goto block_737;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
        goto block_737;
        block_390:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 2) {
        goto block_737;
        }
        temp_ret_55 = fn_80126D64();
        var_f1 = (*( f32 *)(void *)&(temp_ret_55));
        temp_r3_3 = temp_ret_55;
        if (temp_r3_3 == 0) {
        goto block_737;
        }
        if ((u32) (temp_r3_3 & 0xF) != 1) {
        goto block_737;
        }
        temp_r24 = fn_80126758(0x33);
        temp_ret_56 = fn_80126778(0x33);
        var_f1 = (*( f32 *)(void *)&(temp_ret_56));
        if ((s32) ((s32) (temp_ret_56 * 0x64) / temp_r24) <= 0x32) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x26E);
        goto block_737;
        block_395:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 2) {
        goto block_737;
        }
        temp_ret_57 = fn_80126D64();
        var_f1 = (*( f32 *)(void *)&(temp_ret_57));
        temp_r3_4 = temp_ret_57;
        if (temp_r3_4 == 0) {
        goto block_737;
        }
        if ((u32) (temp_r3_4 & 0xF) != 2) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x26F);
        goto block_737;
        block_399:
        if ((u8) M2C_FIELD(fn_800C2D64(0x26F), u8 *, 0xD) != 4) {
        goto block_402;
        }
        if (!(M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
        goto block_402;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        block_402:
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 > lbl_80388FF0)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x26A);
        goto block_737;
        block_404:
        temp_ret_58 = (void *) (fn_800C2D64(0x26A));
        var_f1 = (*( f32 *)(void *)&(temp_ret_58));
        if ((u8) M2C_FIELD(temp_ret_58, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x26B);
        goto block_737;
        block_406:
        temp_ret_59 = (void *) (fn_800C2D64(0x26B));
        var_f1 = (*( f32 *)(void *)&(temp_ret_59));
        if ((u8) M2C_FIELD(temp_ret_59, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x26C);
        goto block_737;
        block_408:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 2) {
        goto block_737;
        }
        temp_ret_60 = fn_80126D64();
        var_f1 = (*( f32 *)(void *)&(temp_ret_60));
        temp_r3_5 = temp_ret_60;
        if (temp_r3_5 == 0) {
        goto block_737;
        }
        if ((u32) (temp_r3_5 & 0xF) != 2) {
        goto block_737;
        }
        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) != 0) {
        goto block_413;
        }
        M2C_FIELD(var_r25, u8 *, 0xF) = fn_80126778(0x33);
        block_413:
        temp_r24_2 = fn_80126758(0x33) - M2C_FIELD(var_r25, u8 *, 0xF);
        temp_ret_61 = fn_80126778(0x33);
        var_f1 = (*( f32 *)(void *)&(temp_ret_61));
        temp_r0_6 = (s32) ((temp_ret_61 - M2C_FIELD(var_r25, u8 *, 0xF)) * 0x64) / temp_r24_2;
        if ((u16) M2C_FIELD(var_r25, u16 *, 0x10) != 0) {
        goto block_416;
        }
        if (temp_r0_6 < 0x32) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x266);
        M2C_FIELD(var_r25, u16 *, 0x10) = 1U;
        goto block_737;
        block_416:
        if (temp_r0_6 < 0x50) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x265);
        goto block_737;
        block_418:
        temp_ret_62 = (void *) (fn_800C2D64(0x266));
        var_f1 = (*( f32 *)(void *)&(temp_ret_62));
        if ((u8) M2C_FIELD(temp_ret_62, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x267);
        goto block_737;
        block_420:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 2) {
        goto block_737;
        }
        temp_ret_63 = fn_80126D64();
        var_f1 = (*( f32 *)(void *)&(temp_ret_63));
        temp_r3_6 = temp_ret_63;
        if (temp_r3_6 == 0) {
        goto block_737;
        }
        if ((u32) (temp_r3_6 & 0xF) != 3) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x26D);
        goto block_737;
        block_424:
        if ((u8) M2C_FIELD(fn_800C2D64(0x26D), u8 *, 0xD) != 4) {
        goto block_427;
        }
        if (!(M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
        goto block_427;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        block_427:
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 > lbl_80389014)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x270);
        goto block_737;
        block_429:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 2) {
        goto block_737;
        }
        temp_r4 = M2C_FIELD(var_r25, u8 *, 0xF);
        temp_r24_3 = (s32) (M2C_FIELD(temp_r3, s16 *, 0xDE) * 0x64) / (s16) M2C_FIELD(temp_r3, s16 *, 0xE0);
        if (temp_r4 == 0) {
        goto block_437;
        }
        if (temp_r24_3 >= 0x32) {
        goto block_434;
        }
        if (temp_r4 < 0x32U) {
        goto block_434;
        }
        var_f1 = fn_800C25B8(0x271);
        block_434:
        if (temp_r24_3 >= 0x19) {
        goto block_437;
        }
        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) < 0x19U) {
        goto block_437;
        }
        var_f1 = fn_800C25B8(0x272);
        block_437:
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r24_3;
        goto block_737;
        block_438:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 3) {
        goto block_737;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_441;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_441:
        if (!(var_f1 > lbl_80388FEC)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x273);
        goto block_737;
        block_443:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 3) {
        goto block_737;
        }
        temp_ret_64 = (void *) (fn_800C2D64(0x278));
        var_f1 = (*( f32 *)(void *)&(temp_ret_64));
        if ((u8) M2C_FIELD(temp_ret_64, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x63A);
        goto block_737;
        block_446:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 3) {
        goto block_737;
        }
        temp_r6 = M2C_FIELD(temp_r3, void **, 0x100);
        temp_r24_4 = (s32) (M2C_FIELD(temp_r6, u16 *, 0xEA) * 0x64) / (s32) M2C_FIELD(temp_r6, u16 *, 0xEC);
        fn_80106DBC(&spC, &sp8);
        var_f1 = lbl_80389098;
        temp_r0_7 = M2C_FIELD(var_r25, u8 *, 0xF);
        temp_r3_7 = (s32) (var_f1 * sp8) + (spC * 0x64);
        spC = temp_r3_7;
        if ((s32) temp_r0_7 == 1) {
        goto block_455;
        }
        if ((s32) temp_r0_7 >= 1) {
        goto block_451;
        }
        if ((s32) temp_r0_7 >= 0) {
        goto block_453;
        }
        goto block_737;
        block_451:
        if ((s32) temp_r0_7 >= 3) {
        goto block_737;
        }
        goto block_464;
        block_453:
        if (temp_r3_7 <= 0x92E) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x29A);
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
        goto block_737;
        block_455:
        if (temp_r3_7 <= 0xBEA) {
        goto block_737;
        }
        if (temp_r24_4 >= 0x1E) {
        goto block_458;
        }
        var_f1 = fn_800C25B8(0x27B);
        goto block_463;
        block_458:
        if (temp_r24_4 >= 0x3C) {
        goto block_460;
        }
        var_f1 = fn_800C25B8(0x27C);
        goto block_463;
        block_460:
        if (temp_r24_4 >= 0x5A) {
        goto block_462;
        }
        var_f1 = fn_800C25B8(0x27D);
        goto block_463;
        block_462:
        var_f1 = fn_800C25B8(0x27E);
        block_463:
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
        goto block_737;
        block_464:
        temp_ret_65 = (void *) (fn_800C2D64(0x27E));
        var_f1 = (*( f32 *)(void *)&(temp_ret_65));
        M2C_FIELD(temp_ret_65, s8 *, 0xD) = 5;
        goto block_737;
        block_465:
        temp_ret_66 = (void *) (fn_800C2D64(0x29A));
        var_f1 = (*( f32 *)(void *)&(temp_ret_66));
        if ((u8) M2C_FIELD(temp_ret_66, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x299);
        goto block_737;
        block_467:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 3) {
        goto block_737;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_484;
        }
        if (!(((u8) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), u8 *, 0x10D) >> 7U) & 1)) {
        goto block_737;
        }
        temp_r0_8 = M2C_FIELD(var_r25, u16 *, 0x10);
        if ((s32) temp_r0_8 == 2) {
        goto block_480;
        }
        if ((s32) temp_r0_8 >= 2) {
        goto block_475;
        }
        if ((s32) temp_r0_8 == 0) {
        goto block_478;
        }
        if ((s32) temp_r0_8 >= 0) {
        goto block_479;
        }
        goto block_478;
        block_475:
        if ((s32) temp_r0_8 == 4) {
        goto block_482;
        }
        if ((s32) temp_r0_8 >= 4) {
        goto block_478;
        }
        goto block_481;
        block_478:
        var_f1 = fn_800C25B8(0x287);
        goto block_483;
        block_479:
        var_f1 = fn_800C25B8(0x2CC);
        goto block_483;
        block_480:
        var_f1 = fn_800C25B8(0x288);
        goto block_483;
        block_481:
        var_f1 = fn_800C25B8(0x289);
        goto block_483;
        block_482:
        var_f1 = fn_800C25B8(0x28A);
        block_483:
        M2C_FIELD(var_r25, u16 *, 0x10) = (u16) ((M2C_FIELD(var_r25, u16 *, 0x10) + 1) % 5);
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_484:
        if (!(var_f1 > lbl_80389014)) {
        goto block_737;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
        goto block_737;
        block_486:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 3) {
        goto block_737;
        }
        temp_r3_8 = M2C_FIELD(temp_r3, void **, 0x100);
        if (temp_r3_8 == NULL) {
        goto block_737;
        }
        temp_r24_5 = M2C_FIELD(temp_r3_8, u16 *, 0xEA);
        temp_r23 = (s32) (temp_r24_5 * 0x64) / (s32) M2C_FIELD(temp_r3_8, u16 *, 0xEC);
        if ((s32) M2C_FIELD(var_r25, u8 *, 0xF) == temp_r23) {
        goto block_503;
        }
        if ((s32) (M2C_FIELD(var_r25, u16 *, 0x10) - temp_r24_5) <= 0x64) {
        goto block_493;
        }
        if ((s32) (fn_80015AB8(0) & 1) == 1) {
        goto block_492;
        }
        var_f1 = fn_800C25B8(0x27F);
        goto block_493;
        block_492:
        var_f1 = fn_800C25B8(0x280);
        block_493:
        if (temp_r23 >= 0x32) {
        goto block_498;
        }
        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) < 0x32U) {
        goto block_498;
        }
        if ((s32) (fn_80015AB8(0) & 1) == 1) {
        goto block_497;
        }
        var_f1 = fn_800C25B8(0x281);
        goto block_498;
        block_497:
        var_f1 = fn_800C25B8(0x282);
        block_498:
        if (temp_r23 >= 0x14) {
        goto block_503;
        }
        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) < 0x14U) {
        goto block_503;
        }
        if ((s32) (fn_80015AB8(0) & 1) == 1) {
        goto block_502;
        }
        var_f1 = fn_800C25B8(0x283);
        goto block_503;
        block_502:
        var_f1 = fn_800C25B8(0x286);
        block_503:
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r23;
        M2C_FIELD(var_r25, u16 *, 0x10) = temp_r24_5;
        goto block_737;
        block_504:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_507;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_507:
        if (!(var_f1 > lbl_80388FF0)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2A3);
        goto block_737;
        block_509:
        temp_ret_67 = (void *) (fn_800C2D64(0x2A3));
        var_f1 = (*( f32 *)(void *)&(temp_ret_67));
        if ((u8) M2C_FIELD(temp_ret_67, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2A4);
        goto block_737;
        block_511:
        temp_ret_68 = (void *) (fn_800C2D64(0x2A4));
        var_f1 = (*( f32 *)(void *)&(temp_ret_68));
        if ((u8) M2C_FIELD(temp_ret_68, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2AD);
        goto block_737;
        block_513:
        temp_ret_69 = (void *) (fn_800C2D64(0x2AD));
        var_f1 = (*( f32 *)(void *)&(temp_ret_69));
        if ((u8) M2C_FIELD(temp_ret_69, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2B5);
        goto block_737;
        block_515:
        temp_ret_70 = (void *) (fn_800C2D64(0x2B5));
        var_f1 = (*( f32 *)(void *)&(temp_ret_70));
        if ((u8) M2C_FIELD(temp_ret_70, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2B6);
        goto block_737;
        block_517:
        temp_ret_71 = (void *) (fn_800C2D64(0x2B6));
        var_f1 = (*( f32 *)(void *)&(temp_ret_71));
        if ((u8) M2C_FIELD(temp_ret_71, u8 *, 0xD) != 4) {
        goto block_737;
        }
        fn_800FCD0C(1);
        var_f1 = fn_800C25B8(0x14);
        goto block_737;
        block_519:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) != 0) {
        goto block_526;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_523;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_523:
        if (!(var_f1 > lbl_80388FEC)) {
        goto block_737;
        }
        temp_ret_72 = fn_801266A4(1);
        var_f1 = (*( f32 *)(void *)&(temp_ret_72));
        if (temp_ret_72 != 0) {
        goto block_737;
        }
        M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
        goto block_737;
        block_526:
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_528;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_528:
        if (!(var_f1 > lbl_80388FEC)) {
        goto block_737;
        }
        temp_ret_73 = fn_801266A4(1);
        var_f1 = (*( f32 *)(void *)&(temp_ret_73));
        if (temp_ret_73 <= 0) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2BC);
        M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
        goto block_737;
        block_531:
        temp_ret_74 = (void *) (fn_800C2D64(0x2BC));
        var_f1 = (*( f32 *)(void *)&(temp_ret_74));
        if ((u8) M2C_FIELD(temp_ret_74, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_534;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_534:
        if (!(var_f1 > lbl_80388FF0)) {
        goto block_737;
        }
        temp_r3_9 = M2C_FIELD(temp_r3, void **, 0x100);
        if (temp_r3_9 == NULL) {
        goto block_537;
        }
        if ((u8) M2C_FIELD(temp_r3_9, u8 *, 4) == 6) {
        goto block_737;
        }
        block_537:
        var_f1 = fn_800C25B8(0x29F);
        goto block_737;
        block_538:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_542;
        }
        if ((void *) M2C_FIELD(temp_r3, void **, 0x100) != NULL) {
        goto block_737;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_542:
        temp_r3_10 = M2C_FIELD(temp_r3, void **, 0x100);
        if (temp_r3_10 == NULL) {
        goto block_545;
        }
        if ((u8) M2C_FIELD(temp_r3_10, u8 *, 4) != 6) {
        goto block_545;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
        goto block_737;
        block_545:
        if (!(var_f1 > lbl_80389078)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2A0);
        goto block_737;
        block_547:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        ((s32)0);
        if (var_f31 != lbl_803890C8) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x29C);
        goto block_737;
        block_550:
        temp_ret_75 = (void *) (fn_800C2D64(0x29C));
        var_f1 = (*( f32 *)(void *)&(temp_ret_75));
        if ((u8) M2C_FIELD(temp_ret_75, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2AA);
        goto block_737;
        block_552:
        temp_ret_76 = (void *) (fn_800C2D64(0x2AA));
        var_f1 = (*( f32 *)(void *)&(temp_ret_76));
        if ((u8) M2C_FIELD(temp_ret_76, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2AB);
        goto block_737;
        block_554:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        temp_r0_9 = M2C_FIELD(var_r25, u8 *, 0xF);
        if ((s32) temp_r0_9 == 1) {
        goto block_563;
        }
        if ((s32) temp_r0_9 >= 1) {
        goto block_737;
        }
        if ((s32) temp_r0_9 >= 0) {
        goto block_559;
        }
        goto block_737;
        block_559:
        ((s32)0);
        if (var_f31 != lbl_80389010) {
        goto block_737;
        }
        temp_r3_11 = M2C_FIELD(temp_r3, void **, 0x100);
        if (temp_r3_11 == NULL) {
        goto block_737;
        }
        if ((u8) M2C_FIELD(temp_r3_11, u8 *, 4) != 6) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2A1);
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
        goto block_737;
        block_563:
        temp_ret_77 = (void *) (fn_800C2D64(0x2C6));
        var_f1 = (*( f32 *)(void *)&(temp_ret_77));
        if ((u8) M2C_FIELD(temp_ret_77, u8 *, 0xD) != 5) {
        goto block_737;
        }
        temp_r3_12 = M2C_FIELD(temp_r3, void **, 0x100);
        if (temp_r3_12 == NULL) {
        goto block_567;
        }
        if ((u8) M2C_FIELD(temp_r3_12, u8 *, 4) != 6) {
        goto block_567;
        }
        var_f1 = fn_800C25B8(0x2A1);
        block_567:
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
        goto block_737;
        block_568:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        ((s32)0);
        if (var_f31 != lbl_803890E0) {
        goto block_737;
        }
        if ((void *) M2C_FIELD(temp_r3, void **, 0x100) == NULL) {
        goto block_573;
        }
        if ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xB) > 3) {
        goto block_573;
        }
        var_f1 = fn_800C25B8(0x2A6);
        goto block_737;
        block_573:
        M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
        goto block_737;
        block_574:
        temp_ret_78 = (void *) (fn_800C2D64(0x2A6));
        var_f1 = (*( f32 *)(void *)&(temp_ret_78));
        if ((u8) M2C_FIELD(temp_ret_78, u8 *, 0xD) != 5) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2B2);
        goto block_737;
        block_576:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        ((s32)0);
        if (var_f31 != lbl_80389074) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2CB);
        goto block_737;
        block_579:
        temp_ret_79 = (void *) (fn_800C2D64(0x2CB));
        var_f1 = (*( f32 *)(void *)&(temp_ret_79));
        if ((u8) M2C_FIELD(temp_ret_79, u8 *, 0xD) != 4) {
        goto block_737;
        }
        if ((void *) M2C_FIELD(temp_r3, void **, 0x100) == NULL) {
        goto block_583;
        }
        if ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xB) > 3) {
        goto block_583;
        }
        var_f1 = fn_800C25B8(0x2A7);
        goto block_737;
        block_583:
        M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
        goto block_737;
        block_584:
        temp_ret_80 = (void *) (fn_800C2D64(0x2A7));
        var_f1 = (*( f32 *)(void *)&(temp_ret_80));
        if ((u8) M2C_FIELD(temp_ret_80, u8 *, 0xD) != 5) {
        goto block_232;
        }
        var_f1 = fn_800C25B8(0x2C0);
        goto block_737;
        block_586:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        ((s32)0);
        if (var_f31 != lbl_803890CC) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2A9);
        goto block_737;
        block_589:
        temp_ret_81 = (void *) (fn_800C2D64(0x2A9));
        var_f1 = (*( f32 *)(void *)&(temp_ret_81));
        if ((u8) M2C_FIELD(temp_ret_81, u8 *, 0xD) != 4) {
        goto block_737;
        }
        if ((void *) M2C_FIELD(temp_r3, void **, 0x100) == NULL) {
        goto block_593;
        }
        if ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xB) > 3) {
        goto block_593;
        }
        var_f1 = fn_800C25B8(0x2C6);
        goto block_737;
        block_593:
        M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
        goto block_737;
        block_594:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        ((s32)0);
        if (var_f31 != lbl_80389080) {
        goto block_737;
        }
        if ((void *) M2C_FIELD(temp_r3, void **, 0x100) == NULL) {
        goto block_599;
        }
        if ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xB) > 3) {
        goto block_599;
        }
        var_f1 = fn_800C25B8(0x2A8);
        goto block_737;
        block_599:
        M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
        goto block_737;
        block_600:
        temp_ret_82 = (void *) (fn_800C2D64(0x2A8));
        var_f1 = (*( f32 *)(void *)&(temp_ret_82));
        if ((u8) M2C_FIELD(temp_ret_82, u8 *, 0xD) != 5) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2AC);
        goto block_737;
        block_602:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        ((s32)0);
        if (var_f31 != lbl_80389078) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x29D);
        goto block_737;
        block_605:
        temp_ret_83 = (void *) (fn_800C2D64(0x29D));
        var_f1 = (*( f32 *)(void *)&(temp_ret_83));
        if ((u8) M2C_FIELD(temp_ret_83, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2B7);
        goto block_737;
        block_607:
        temp_ret_84 = (void *) (fn_800C2D64(0x2B7));
        var_f1 = (*( f32 *)(void *)&(temp_ret_84));
        if ((u8) M2C_FIELD(temp_ret_84, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2A5);
        goto block_737;
        block_609:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        ((s32)0);
        if (var_f31 != lbl_803890C4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2B8);
        goto block_737;
        block_612:
        temp_ret_85 = (void *) (fn_800C2D64(0x2B8));
        var_f1 = (*( f32 *)(void *)&(temp_ret_85));
        if ((u8) M2C_FIELD(temp_ret_85, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2C1);
        goto block_737;
        block_614:
        temp_ret_86 = (void *) (fn_800C2D64(0x2C1));
        var_f1 = (*( f32 *)(void *)&(temp_ret_86));
        if ((u8) M2C_FIELD(temp_ret_86, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2C4);
        goto block_737;
        block_616:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        ((s32)0);
        if (var_f31 != lbl_80389014) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x29E);
        goto block_737;
        block_619:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        if ((s32) (var_r5 - var_r6) >= 0x16800) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2B9);
        goto block_737;
        block_622:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        ((s32)0);
        if (var_f31 != lbl_803890E4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2BD);
        goto block_737;
        block_625:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        temp_ret_87 = (void *) (fn_800C2D64(0x2BD));
        var_f1 = (*( f32 *)(void *)&(temp_ret_87));
        if ((u8) M2C_FIELD(temp_ret_87, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2C9);
        goto block_737;
        block_628:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        if (!(var_f31 > lbl_80389078)) {
        goto block_737;
        }
        if ((u16) M2C_FIELD(var_r25, u16 *, 0x10) != 0) {
        goto block_646;
        }
        if ((void *) lbl_80385F88 == NULL) {
        goto block_633;
        }
        var_r0_4 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AC);
        goto block_634;
        block_633:
        var_r0_4 = 0;
        block_634:
        if (var_r0_4 == 0) {
        goto block_737;
        }
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
        temp_r4_2 = M2C_FIELD(var_r25, u8 *, 0xF);
        if (temp_r4_2 == 0) {
        goto block_645;
        }
        if (temp_r4_2 == 1) {
        goto block_645;
        }
        if (temp_r4_2 != 2) {
        goto block_639;
        }
        var_f1 = fn_800C25B8(0x2CA);
        goto block_645;
        block_639:
        temp_r0_10 = M2C_FIELD(var_r25, u8 *, 0xF) % 6;
        if (temp_r0_10 != 0) {
        goto block_641;
        }
        var_f1 = fn_800C25B8(0x2B4);
        goto block_645;
        block_641:
        if (temp_r0_10 != 2) {
        goto block_643;
        }
        var_f1 = fn_800C25B8(0x2B1);
        goto block_645;
        block_643:
        if (temp_r0_10 != 4) {
        goto block_645;
        }
        var_f1 = fn_800C25B8(0x2AF);
        block_645:
        M2C_FIELD(var_r25, u16 *, 0x10) = 1U;
        goto block_737;
        block_646:
        if ((void *) lbl_80385F88 == NULL) {
        goto block_648;
        }
        var_r0_5 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AC);
        goto block_649;
        block_648:
        var_r0_5 = 0;
        block_649:
        if (var_r0_5 != 0) {
        goto block_737;
        }
        M2C_FIELD(var_r25, u16 *, 0x10) = 0U;
        goto block_737;
        block_651:
        temp_ret_88 = (void *) (fn_800C2D64(0x2CA));
        var_f1 = (*( f32 *)(void *)&(temp_ret_88));
        if ((u8) M2C_FIELD(temp_ret_88, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2BF);
        goto block_737;
        block_653:
        temp_ret_89 = (void *) (fn_800C2D64(0x2B4));
        var_f1 = (*( f32 *)(void *)&(temp_ret_89));
        if ((u8) M2C_FIELD(temp_ret_89, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2B3);
        goto block_737;
        block_655:
        temp_ret_90 = (void *) (fn_800C2D64(0x2B1));
        var_f1 = (*( f32 *)(void *)&(temp_ret_90));
        if ((u8) M2C_FIELD(temp_ret_90, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2B0);
        goto block_737;
        block_657:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        if (temp_r27 == NULL) {
        goto block_660;
        }
        var_f1 = (lbl_80389098 * (f32) M2C_FIELD(temp_r27, s16 *, 0xDE)) / (f32) M2C_FIELD(temp_r27, s16 *, 0xE0);
        goto block_661;
        block_660:
        var_f1 = lbl_80388FE8;
        block_661:
        if (!(var_f1 < lbl_80389080)) {
        goto block_663;
        }
        var_f1 = fn_800C25B8(0x2BA);
        goto block_737;
        block_663:
        if (!(var_f1 < lbl_803890E0)) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2BB);
        goto block_737;
        block_665:
        temp_ret_91 = (void *) (fn_800C2D64(0x2BA));
        var_f1 = (*( f32 *)(void *)&(temp_ret_91));
        if ((u8) M2C_FIELD(temp_ret_91, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2BE);
        goto block_737;
        block_667:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        if (!(var_f31 > lbl_80389078)) {
        goto block_737;
        }
        if ((void *) lbl_80385F88 == NULL) {
        goto block_671;
        }
        var_r4 = M2C_FIELD(lbl_80385F88, s16 *, 0x3A0);
        goto block_672;
        block_671:
        var_r4 = 0;
        block_672:
        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) != 0) {
        goto block_674;
        }
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (var_r4 & 0x7F);
        M2C_FIELD(var_r25, u16 *, 0x10) = 0U;
        block_674:
        temp_r3_13 = var_r4 & 0x7F;
        if (temp_r3_13 == (s32) M2C_FIELD(var_r25, u8 *, 0xF)) {
        goto block_676;
        }
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r3_13;
        M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) + 1);
        block_676:
        temp_r0_11 = M2C_FIELD(var_r25, u16 *, 0x10);
        if (temp_r0_11 == 0) {
        goto block_737;
        }
        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
        if (!(var_f1 < lbl_80388FE8)) {
        goto block_679;
        }
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
        goto block_737;
        block_679:
        if (!(var_f1 < lbl_80389014)) {
        goto block_682;
        }
        if (temp_r0_11 <= 0xFU) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2A2);
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
        M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
        goto block_737;
        block_682:
        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
        M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
        goto block_737;
        block_683:
        temp_ret_92 = (void *) (fn_800C2D64(0x2A2));
        var_f1 = (*( f32 *)(void *)&(temp_ret_92));
        if ((u8) M2C_FIELD(temp_ret_92, u8 *, 0xD) != 4) {
        goto block_737;
        }
        temp_r3_14 = M2C_FIELD(var_r25, u8 *, 0xF);
        if ((s32) (temp_r3_14 & 1) == 1) {
        goto block_686;
        }
        var_f1 = fn_800C25B8(0x2AE);
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
        goto block_737;
        block_686:
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (temp_r3_14 + 1);
        goto block_737;
        block_687:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        if (!(var_f31 > lbl_80389078)) {
        goto block_737;
        }
        temp_r0_12 = M2C_FIELD(var_r25, u8 *, 0xF);
        if ((s32) temp_r0_12 == 2) {
        goto block_706;
        }
        if ((s32) temp_r0_12 >= 2) {
        goto block_694;
        }
        if ((s32) temp_r0_12 == 0) {
        goto block_696;
        }
        if ((s32) temp_r0_12 >= 0) {
        goto block_701;
        }
        goto block_737;
        block_694:
        if ((s32) temp_r0_12 >= 4) {
        goto block_737;
        }
        goto block_711;
        block_696:
        if ((void *) lbl_80385F88 == NULL) {
        goto block_698;
        }
        var_r0_6 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AE);
        goto block_699;
        block_698:
        var_r0_6 = 0;
        block_699:
        if (var_r0_6 == 0) {
        goto block_737;
        }
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
        goto block_737;
        block_701:
        if ((void *) lbl_80385F88 == NULL) {
        goto block_703;
        }
        var_r0_7 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AE);
        goto block_704;
        block_703:
        var_r0_7 = 0;
        block_704:
        if (var_r0_7 != 0) {
        goto block_737;
        }
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
        goto block_737;
        block_706:
        if ((void *) lbl_80385F88 == NULL) {
        goto block_708;
        }
        var_r0_8 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AE);
        goto block_709;
        block_708:
        var_r0_8 = 0;
        block_709:
        if (var_r0_8 == 0) {
        goto block_737;
        }
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
        M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) + 1);
        goto block_737;
        block_711:
        temp_r3_15 = M2C_FIELD(temp_r3, void **, 0x100);
        if (temp_r3_15 == NULL) {
        goto block_716;
        }
        if ((u8) M2C_FIELD(temp_r3_15, u8 *, 4) != 6) {
        goto block_716;
        }
        if (!(M2C_FIELD(var_r25, u16 *, 0x10) & 1)) {
        goto block_715;
        }
        var_f1 = fn_800C25B8(0x2C3);
        goto block_716;
        block_715:
        var_f1 = fn_800C25B8(0x2C5);
        block_716:
        M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
        goto block_737;
        block_717:
        temp_ret_93 = (void *) (fn_800C2D64(0x2C3));
        var_f1 = (*( f32 *)(void *)&(temp_ret_93));
        if ((u8) M2C_FIELD(temp_ret_93, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2C7);
        goto block_737;
        block_719:
        temp_ret_94 = (void *) (fn_800C2D64(0x2C5));
        var_f1 = (*( f32 *)(void *)&(temp_ret_94));
        if ((u8) M2C_FIELD(temp_ret_94, u8 *, 0xD) != 4) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2C2);
        goto block_737;
        block_721:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) != 4) {
        goto block_737;
        }
        temp_r0_13 = M2C_FIELD(var_r25, u8 *, 0xF);
        if ((s32) temp_r0_13 == 1) {
        goto block_731;
        }
        if ((s32) temp_r0_13 >= 1) {
        goto block_737;
        }
        if ((s32) temp_r0_13 >= 0) {
        goto block_726;
        }
        goto block_737;
        block_726:
        if ((void *) lbl_80385F88 == NULL) {
        goto block_728;
        }
        var_r0_9 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AF);
        goto block_729;
        block_728:
        var_r0_9 = 0;
        block_729:
        if (var_r0_9 == 0) {
        goto block_737;
        }
        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
        goto block_737;
        block_731:
        if ((void *) lbl_80385F88 == NULL) {
        goto block_733;
        }
        var_r0_10 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AF);
        goto block_734;
        block_733:
        var_r0_10 = 0;
        block_734:
        if (var_r0_10 != 0) {
        goto block_737;
        }
        M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
        M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) + 1);
        if ((u16) M2C_FIELD(var_r25, u16 *, 0x10) < 2U) {
        goto block_737;
        }
        var_f1 = fn_800C25B8(0x2C8);
        block_737:
        var_r26 += 1;
        var_r25 += 0x20;
        loop_738:
        if (var_r26 < (s32) lbl_803854BC) {
        goto block_17;
}
