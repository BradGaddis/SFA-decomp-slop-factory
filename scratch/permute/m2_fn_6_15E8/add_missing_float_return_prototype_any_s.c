#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void *lbl_6_bss_260;
__declspec(section ".data") extern M2C_UNK lbl_6_bss_264;
__declspec(section ".data") extern M2C_UNK lbl_6_data_0;
__declspec(section ".data") extern const f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
__declspec(section ".data") extern f32 lbl_6_rodata_588;
__declspec(section ".data") extern f32 lbl_6_rodata_58C;
__declspec(section ".data") extern f32 lbl_6_rodata_590;
__declspec(section ".data") extern f32 lbl_6_rodata_5AC;
__declspec(section ".data") extern f32 lbl_6_rodata_5B0;
__declspec(section ".data") extern f32 lbl_6_rodata_5B4;
__declspec(section ".data") extern f32 lbl_6_rodata_5B8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_5BC;
__declspec(section ".data") extern f32 lbl_6_rodata_5C4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_5CC;
__declspec(section ".data") extern f32 lbl_6_rodata_5E8;
__declspec(section ".data") extern f32 lbl_6_rodata_61C;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_620;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_628;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_630;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_638;
extern M2C_UNK lbl_802A2D0C;

void fn_6_15E8(void *arg0, f32 farg3, f32 farg4) {
    u16 s0;
    s32 temp_r22_3;
    s32 var_r21;
    s32 var_r21_2;
    s32 var_r23;
    s32 var_r24_2;
    s32 var_r24_3;
    s32 var_r26;
    u32 temp_r22;
    u32 temp_r22_4;
    u32 temp_r22_5;
    u32 temp_r4;
    u32 temp_r6;
    u32 temp_ret;
    u32 temp_ret_10;
    u32 temp_ret_11;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 temp_ret_9;
    u32 var_r22;
    u32 var_r24;
    u32 var_r4;
    u8 *temp_r21;
    u8 *temp_r22_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r7;
    u8 *var_r25;
    u8 temp_r7_2;
    u32 b0;

    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s8 *, 8) = 1;
    fn_800A7134((s32) &lbl_6_rodata_510, (s32) (u32) (u64) fn_80180218(0x2000U, lbl_6_rodata_588, lbl_6_rodata_58C, lbl_6_rodata_590, farg3, farg4), ((s32)0), ((s32)0));
    fn_800A8E6C(0, 9);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_2;
    }
    goto block_3;
block_2:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_4;
block_3:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_4:
    temp_ret = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_5BC, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0x280U, temp_ret, 3U, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0));
    fn_800A8DA8(0);
    fn_800A7134((s32) &lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0));
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x13C);
    if ((s8) temp_r0 == 0x38) {
        goto block_19;
    }
    if ((s8) temp_r0 >= 0x38) {
        goto block_8;
    }
    if ((s8) temp_r0 >= 0x37) {
        goto block_10;
    }
    goto block_103;
block_8:
    if ((s8) temp_r0 >= 0x3A) {
        goto block_103;
    }
    goto block_83;
block_10:
    var_r21 = 0;
    var_r24 = 0x15;
loop_11:
    if (var_r21 == (s8) M2C_FIELD(&lbl_6_bss_264, u8 *, 0x10)) {
        goto block_13;
    }
    fn_800A0EEC(var_r24, 0x4EU, 0xC3U, 0xF0U, ((s32)0), ((s32)0), lbl_6_rodata_514, lbl_6_rodata_514, lbl_6_rodata_514, lbl_6_rodata_5C4, ((s32)0));
block_13:
    var_r21 += 1;
    var_r24 += 0xC9;
    if (3 > var_r21) {
        goto loop_11;
    }
    fn_800A1160(0x1002004DU, ((s8) M2C_FIELD(&lbl_6_bss_264, u8 *, 0x10) * 0xC9) + 0x25, 0x11FU, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r22 = *((u8 *)&lbl_6_data_0 + 0x958 + ((s8) M2C_FIELD(&lbl_6_bss_264, u8 *, 0x10) * 4));
    fn_800A8E6C(0x1C, 0x15E);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_16;
    }
    goto block_17;
block_16:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_18;
block_17:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_18:
    temp_ret_2 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), temp_r22, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_2, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    fn_800A8DA8(0);
    goto block_103;
block_19:
    fn_800A1160(0x10020055U, 0U, 0U, ((s32)0), ((s32)0), lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A1160(0x10020046U, 0x220U, 0x1A6U, ((s32)0), ((s32)0), lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A70F4((s32) &lbl_6_rodata_510, (s32) &lbl_6_rodata_5C4);
    fn_800A8DF0((s32) &lbl_6_rodata_510, (s32) &lbl_6_rodata_5C4);
    var_r23 = 0;
    var_r25 = (u8 *)&lbl_6_data_0 + 0x928;
    var_r24_2 = 0;
loop_20:
    var_r4 = 0x176;
    if (var_r23 >= 0xC) {
        goto block_22;
    }
    var_r4 = 0x13D;
block_22:
    if (0xC <= var_r23) {
        goto block_24;
    }
    var_r22 = M2C_FIELD(var_r25, u32 *, 0);
    goto block_25;
block_24:
    var_r22 = M2C_FIELD(var_r25, u32 *, -0x2C);
block_25:
    temp_r0_2 = *((u8 *)&lbl_6_data_0 + 0x6A8 + (((s8) M2C_FIELD(&lbl_6_bss_264, u8 *, 0x10) * 0x2D) + ((s8) M2C_FIELD(arg0, u8 *, 0x146) * 0xF) + var_r23));
    if ((s8) temp_r0_2 == -1) {
        goto block_28;
    }
    fn_800A1160((s8) temp_r0_2 + 0x1002003F, var_r4, var_r22, ((s32)0), ((s32)0), lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if (var_r23 < 0xC) {
        goto block_28;
    }
    fn_800A1160(0x10020048U, 0x166U, var_r22, ((s32)0), ((s32)0), lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_28:
    if (var_r23 >= 0xE) {
        goto block_48;
    }
    if (var_r23 >= 0xC) {
        goto block_31;
    }
    var_r26 = 0x1CC;
    goto block_33;
block_31:
    var_r26 = 0x166;
    if (var_r23 >= 0xD) {
        goto block_33;
    }
    var_r26 = 0x1A1;
block_33:
    if (var_r23 >= 0xC) {
        goto block_41;
    }
    temp_r4 = M2C_FIELD(var_r25, u32 *, 0);
    temp_r22_2 = (unsigned char *) (*((u8 *)&lbl_6_data_0 + 0x730 + (((s8) M2C_FIELD(&lbl_6_bss_264, u8 *, 0x10) * 0xA8) + ((s8) M2C_FIELD(arg0, u8 *, 0x146) * 0x38) + var_r24_2)));
    if ((s32) *temp_r22_2 != 0x63) {
        goto block_40;
    }
    fn_800A8E6C(var_r26, (s32) temp_r4);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_37;
    }
    goto block_38;
block_37:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_39;
block_38:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_39:
    temp_ret_3 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) temp_r22_2, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0x9AU, temp_ret_3, 3U, (*( f32 *)(void *)&(temp_ret_3)), ((s32)0), ((s32)0));
    fn_800A8DA8(0);
    goto block_48;
block_40:
    fn_800A719C(var_r26, (s32) temp_r4);
    fn_800A6CF4(0x9AU, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_48;
block_41:
    temp_r22_3 = M2C_FIELD(var_r25, s32 *, -0x28);
    fn_800A719C(var_r26, temp_r22_3);
    temp_r21 = (unsigned char *) (*((u8 *)&lbl_6_data_0 + 0x730 + (((s8) M2C_FIELD(&lbl_6_bss_264, u8 *, 0x10) * 0xA8) + ((s8) M2C_FIELD(arg0, u8 *, 0x146) * 0x38) + var_r24_2)));
    if ((s8) *temp_r21 == 0) {
        goto block_47;
    }
    fn_800A8E6C(var_r26, temp_r22_3);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_44;
    }
    goto block_45;
block_44:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_46;
block_45:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_46:
    temp_ret_4 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) temp_r21, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_4, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_4)), ((s32)0));
    fn_800A8DA8(0);
    goto block_48;
block_47:
    fn_800A719C(var_r26, temp_r22_3);
    fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_48:
    var_r23 += 1;
    var_r24_2 += 4;
    var_r25 += 4;
    if (var_r23 < 0xF) {
        goto loop_20;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x146) != 0) {
        goto block_55;
    }
    fn_800A8E6C(0x168, M2C_FIELD(((u8 *)&lbl_6_data_0 + 0x928), s32 *, 0x18));
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_52;
    }
    goto block_53;
block_52:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_54;
block_53:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_54:
    temp_ret_5 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_5CC, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_5, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_5)), ((s32)0));
    fn_800A8DA8(0);
block_55:
    fn_800A70F4((s32) &lbl_6_rodata_510, ((s32)0));
    fn_800A719C((0 * 0x87) + 0xD2, 9);
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        goto block_57;
    }
block_57:
    fn_800A6CF4(0x7DU, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A70F4((s32) &lbl_6_rodata_510, (s32) &lbl_6_rodata_5E8);
    fn_800A719C((1 * 0x87) + 0xD2, 9);
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        goto block_59;
    }
block_59:
    fn_800A70F4((s32) &lbl_6_rodata_510, (s32) (u32) (u64) fn_800A6CF4(0x7DU, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    fn_800A719C((2 * 0x87) + 0xD2, 9);
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        goto block_61;
    }
block_61:
    fn_800A6CF4(0x7DU, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A719C(0x28, 0x36);
    fn_800A70F4((s32) &lbl_6_rodata_61C, ((s32)0));
    fn_800A8DF0((s32) &lbl_6_rodata_61C, ((s32)0));
    if ((s8) M2C_FIELD(&lbl_6_bss_264, u8 *, 0x10) == 1) {
        goto block_72;
    }
    if ((s8) M2C_FIELD(&lbl_6_bss_264, u8 *, 0x10) >= 1) {
        goto block_65;
    }
    if ((s8) M2C_FIELD(&lbl_6_bss_264, u8 *, 0x10) >= 0) {
        goto block_67;
    }
    goto block_82;
block_65:
    if ((s8) M2C_FIELD(&lbl_6_bss_264, u8 *, 0x10) >= 3) {
        goto block_82;
    }
    goto block_77;
block_67:
    fn_800A8E6C(0x28, 0x36);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_69;
    }
    goto block_70;
block_69:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_71;
block_70:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_71:
    temp_ret_6 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_620, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0xB2U, temp_ret_6, 3U, (*( f32 *)(void *)&(temp_ret_6)), ((s32)0), ((s32)0));
    fn_800A8DA8(0);
    goto block_82;
block_72:
    fn_800A8E6C(0x28, 0x36);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_74;
    }
    goto block_75;
block_74:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_76;
block_75:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_76:
    temp_ret_7 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_628, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0xB2U, temp_ret_7, 3U, (*( f32 *)(void *)&(temp_ret_7)), ((s32)0), ((s32)0));
    fn_800A8DA8(0);
    goto block_82;
block_77:
    fn_800A8E6C(0x28, 0x36);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_79;
    }
    goto block_80;
block_79:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_81;
block_80:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_81:
    temp_ret_8 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_630, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0xB2U, temp_ret_8, 3U, (*( f32 *)(void *)&(temp_ret_8)), ((s32)0), ((s32)0));
    fn_800A8DA8(0);
block_82:
    fn_800A70F4((s32) &lbl_6_rodata_510, ((s32)0));
    fn_800A8DF0((s32) &lbl_6_rodata_510, ((s32)0));
    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x146);
    temp_r6 = (s8) temp_r0_3 * 0x88;
    fn_800A0FF0(0x1002003CU, (temp_r6 + 0xD1) - ((s8) temp_r0_3 == 2), 9U, temp_r6, 0x10020000U, M2C_FIELD(arg0, f32 *, 0xB4), lbl_6_rodata_510, lbl_6_rodata_61C, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_103;
block_83:
    fn_800A1160(0x1002004EU, 0x6EU, 0x64U, ((s32)0), ((s32)0), lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r21_2 = 0;
    var_r24_3 = 0x7A;
loop_84:
    fn_800A719C(0x180, var_r24_3);
    fn_800A6CF4(0x88U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r21_2 += 1;
    var_r24_3 += 0x2C;
    if (var_r21_2 < 4) {
        goto loop_84;
    }
    temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x147);
    if ((s8) temp_r0_4 == 4) {
        goto block_87;
    }
    goto block_92;
block_87:
    fn_800A1160(0x1002003CU, 0x185U, 0x129U, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A8E6C(0x1C, 0x15E);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_89;
    }
    goto block_90;
block_89:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_91;
block_90:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_91:
    temp_ret_9 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_638, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_9, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_9)), ((s32)0));
    fn_800A8DA8(0);
    goto block_103;
block_92:
    fn_800A1160(0x10020010U, 0x184U, ((s8) temp_r0_4 * 0x2D) + 0x78, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A1160(0x10020011U, 0x1ECU, ((s8) M2C_FIELD(arg0, u8 *, 0x147) * 0x2D) + 0x78, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((s32) M2C_FIELD(&lbl_6_bss_264, u8 *, 0x10) != 1) {
        goto block_98;
    }
    temp_r7 = M2C_FIELD(arg0, u8 *, 0x147);
    temp_r22_4 = *((u8 *)&lbl_6_data_0 + 0x984 + (((s8) temp_r7 * 8) + ((s8) M2C_FIELD(((u8 *)&lbl_6_bss_264 + (s8) temp_r7), u8 *, 0x15) * 4)));
    fn_800A8E6C(0x1C, 0x15E);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_95;
    }
    goto block_96;
block_95:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_97;
block_96:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_97:
    temp_ret_10 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), temp_r22_4, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_10, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_10)), ((s32)0));
    fn_800A8DA8(0);
    goto block_103;
block_98:
    temp_r7_2 = M2C_FIELD(arg0, u8 *, 0x147);
    temp_r22_5 = *((u8 *)&lbl_6_data_0 + 0x964 + (((s8) temp_r7_2 * 8) + ((s8) M2C_FIELD(((u8 *)&lbl_6_bss_264 + (s8) temp_r7_2), u8 *, 0x15) * 4)));
    fn_800A8E6C(0x1C, 0x15E);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_100;
    }
    goto block_101;
block_100:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_102;
block_101:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_102:
    /* add `extern f32 fn_800A8E98(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_11 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), temp_r22_5, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_11, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_11)), ((s32)0));
    fn_800A8DA8(0);
block_103:
    fn_8018079C(lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0, lbl_6_rodata_514, lbl_6_rodata_5B4, lbl_6_rodata_5B8);
    return;
}
