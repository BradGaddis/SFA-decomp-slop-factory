#include "types.h"

extern void *lbl_6_bss_260;
__declspec(section ".data") extern M2C_UNK lbl_6_data_55C;
__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
__declspec(section ".data") extern f32 lbl_6_rodata_738;
__declspec(section ".data") extern f32 lbl_6_rodata_770;
extern f32 lbl_8021D06C;

void fn_6_BBDC(s32 arg0, s32 arg1, f32 farg0) {
    f32 *var_r4;
    f32 var_f27;
    f32 var_f27_2;
    f32 var_f27_3;
    f32 var_f27_4;
    f32 var_f27_5;
    f32 var_f31;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r30;
    s32 var_ctr;
    s32 var_r18;
    s32 var_r18_2;
    s32 var_r18_3;
    s32 var_r18_4;
    s32 var_r19;
    s32 var_r19_2;
    s32 var_r19_3;
    s32 var_r19_4;
    s32 var_r19_5;
    s32 var_r21;
    s32 var_r22;
    s32 var_r23;
    s32 var_r24;
    s32 var_r28;
    s32 var_r5;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r20;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r6;
    u32 temp_r6_2;
    u32 temp_r7;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r29;
    u32 var_r3;
    u8 temp_r3;
    u8 temp_r5_3;
    u8 var_r0;
    void *temp_r18;

    u32 saved_reg_f27;
    u32 saved_reg_r22;
    var_r22 = saved_reg_r22;
    var_f27 = saved_reg_f27;
    temp_r20 = arg1 - 0x9C;
    var_r0 = 0;
    temp_r3 = M2C_FIELD(lbl_6_bss_260, u8 *, 0x50);
    if (temp_r3 == 0xE) {
        goto block_3;
    }
    if (temp_r3 == 0xF) {
        goto block_3;
    }
    if (temp_r3 != 0x13) {
        goto block_4;
    }
block_3:
    var_r0 = 1;
block_4:
    if (var_r0 == 0) {
        goto block_6;
    }
    var_f31 = lbl_6_rodata_770;
    goto block_7;
block_6:
    var_f31 = lbl_6_rodata_510;
block_7:
    temp_r6 = arg0 + 0xF;
    var_r4 = &lbl_8021D06C;
    temp_r7 = temp_r6 >> 0x1FU;
    temp_r5 = arg0 + 0x11;
    temp_r0 = (temp_r6 << 0x1C) - temp_r7;
    temp_r5_2 = temp_r5 >> 0x1FU;
    temp_r0_2 = (temp_r5 << 0x1C) - temp_r5_2;
    var_r29 = temp_r20;
    temp_r27 = ((temp_r0 << 4) | (temp_r0 >> 0x1CU)) + temp_r7;
    temp_r26 = ((temp_r0_2 << 4) | (temp_r0_2 >> 0x1CU)) + temp_r5_2;
    var_r23 = 0;
    var_r28 = 0;
loop_8:
    if (var_r23 == 2) {
        goto block_32;
    }
    if (var_r23 >= 2) {
        goto block_13;
    }
    if (var_r23 == 0) {
        goto block_16;
    }
    if (var_r23 >= 0) {
        goto block_24;
    }
    goto block_49;
block_13:
    if (var_r23 == 4) {
        goto block_41;
    }
    if (var_r23 >= 4) {
        goto block_49;
    }
    goto block_33;
block_16:
    if (arg1 <= 0) {
        goto block_18;
    }
    var_f27_2 = (farg0 * (f32) arg1) / lbl_6_rodata_738;
    goto block_19;
block_18:
    var_f27_2 = lbl_6_rodata_514;
block_19:
    var_f27 = var_f27_2 * var_f31;
    var_r18 = temp_r27;
    var_r19 = 0;
    goto loop_21;
block_20:
    temp_r3_2 = var_r18 + 0xF;
    temp_r3_3 = temp_r3_2 >> 0x1FU;
    temp_r0_3 = (temp_r3_2 << 0x1C) - temp_r3_3;
    var_r18 = ((temp_r0_3 << 4) | (temp_r0_3 >> 0x1CU)) + temp_r3_3;
loop_21:
    if ((u8) M2C_FIELD((&lbl_8021D06C + (var_r18 * 7)), u8 *, 6) == 0) {
        goto block_20;
    }
    temp_ret = fn_801F6038(-2, (s32) var_r4);
    temp_r3_4 = temp_ret;
    var_r4 = (f32 *) (u32) (u64) temp_ret;
    var_r19 += 1;
    if (var_r19 < (s32) temp_r3_4) {
        goto block_20;
    }
    var_r22 = var_r18;
    goto block_49;
block_24:
    if (arg1 >= 0) {
        goto block_26;
    }
    var_r4 = &lbl_6_rodata_510;
    var_f27_3 = farg0 * (lbl_6_rodata_510 + ((f32) arg1 / lbl_6_rodata_738));
    goto block_27;
block_26:
    var_f27_3 = farg0;
block_27:
    var_f27 = var_f27_3 * var_f31;
    var_r18_2 = temp_r27;
    var_r19_2 = 0;
    goto loop_29;
block_28:
    temp_r3_5 = var_r18_2 + 0xF;
    temp_r3_6 = temp_r3_5 >> 0x1FU;
    temp_r0_4 = (temp_r3_5 << 0x1C) - temp_r3_6;
    var_r18_2 = ((temp_r0_4 << 4) | (temp_r0_4 >> 0x1CU)) + temp_r3_6;
loop_29:
    if ((u8) M2C_FIELD((&lbl_8021D06C + (var_r18_2 * 7)), u8 *, 6) == 0) {
        goto block_28;
    }
    temp_ret_2 = fn_801F6038(-1, (s32) var_r4);
    temp_r3_7 = temp_ret_2;
    var_r4 = (f32 *) (u32) (u64) temp_ret_2;
    var_r19_2 += 1;
    if (var_r19_2 < (s32) temp_r3_7) {
        goto block_28;
    }
    var_r22 = var_r18_2;
    goto block_49;
block_32:
    var_f27 = farg0;
    var_r22 = arg0;
    goto block_49;
block_33:
    if (arg1 <= 0) {
        goto block_35;
    }
    var_r4 = &lbl_6_rodata_510;
    var_f27_4 = farg0 * (lbl_6_rodata_510 - ((f32) arg1 / lbl_6_rodata_738));
    goto block_36;
block_35:
    var_f27_4 = farg0;
block_36:
    var_f27 = var_f27_4 * var_f31;
    var_r18_3 = temp_r26;
    var_r19_3 = 0;
    goto loop_38;
block_37:
    temp_r3_8 = var_r18_3 + 0x11;
    temp_r3_9 = temp_r3_8 >> 0x1FU;
    temp_r0_5 = (temp_r3_8 << 0x1C) - temp_r3_9;
    var_r18_3 = ((temp_r0_5 << 4) | (temp_r0_5 >> 0x1CU)) + temp_r3_9;
loop_38:
    if ((u8) M2C_FIELD((&lbl_8021D06C + (var_r18_3 * 7)), u8 *, 6) == 0) {
        goto block_37;
    }
    temp_ret_3 = fn_801F6038(1, (s32) var_r4);
    temp_r3_10 = temp_ret_3;
    var_r4 = (f32 *) (u32) (u64) temp_ret_3;
    var_r19_3 += 1;
    if (var_r19_3 < (s32) temp_r3_10) {
        goto block_37;
    }
    var_r22 = var_r18_3;
    goto block_49;
block_41:
    if (arg1 >= 0) {
        goto block_43;
    }
    var_f27_5 = farg0 * (-(f32) arg1 / lbl_6_rodata_738);
    goto block_44;
block_43:
    var_f27_5 = lbl_6_rodata_514;
block_44:
    var_f27 = var_f27_5 * var_f31;
    var_r18_4 = temp_r26;
    var_r19_4 = 0;
    goto loop_46;
block_45:
    temp_r3_11 = var_r18_4 + 0x11;
    temp_r3_12 = temp_r3_11 >> 0x1FU;
    temp_r0_6 = (temp_r3_11 << 0x1C) - temp_r3_12;
    var_r18_4 = ((temp_r0_6 << 4) | (temp_r0_6 >> 0x1CU)) + temp_r3_12;
loop_46:
    if ((u8) M2C_FIELD((&lbl_8021D06C + (var_r18_4 * 7)), u8 *, 6) == 0) {
        goto block_45;
    }
    temp_ret_4 = fn_801F6038(2, (s32) var_r4);
    temp_r3_13 = temp_ret_4;
    var_r4 = (f32 *) (u32) (u64) temp_ret_4;
    var_r19_4 += 1;
    if (var_r19_4 < (s32) temp_r3_13) {
        goto block_45;
    }
    var_r22 = var_r18_4;
block_49:
    temp_r18 = &lbl_8021D06C + (var_r22 * 7);
    fn_800A1160(M2C_FIELD(((u8 *)&lbl_6_data_55C + (var_r22 * 8)), u32 *, 4), var_r29, 0x60U, ((s32)0), ((s32)0), var_f27, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r5 = 0;
    var_r19_5 = 0;
    var_ctr = 3 - 0;
    if (0 >= 3) {
        goto block_53;
    }
loop_50:
    if (!(M2C_FIELD(temp_r18, u8 *, 2) & (1 << var_r5))) {
        goto block_52;
    }
    var_r19_5 += 1;
block_52:
    var_r5 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_50;
    }
block_53:
    temp_r25 = 0xAD / var_r19_5;
    temp_r6_2 = temp_r25 - 0x30;
    var_r4 = (f32 *) (u32) (u64) fn_800A1160(0x10020012U, var_r29 + 4, 0xEEU, temp_r6_2, ((s32)0), var_f27, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r30 = temp_r20 + ((s32) ((temp_r6_2 >> 0x1FU) + temp_r6_2) >> 1);
    var_r21 = 0;
    var_r24 = 0;
    goto loop_64;
block_54:
    temp_r5_3 = M2C_FIELD(temp_r18, u8 *, 2);
    goto loop_56;
block_55:
    var_r21 += 1;
loop_56:
    var_r4 = (f32 *) (1 << var_r21);
    if (!(temp_r5_3 & (s32) var_r4)) {
        goto block_55;
    }
    if (!(temp_r5_3 & (s32) var_r4)) {
        goto block_63;
    }
    if (!(M2C_FIELD(temp_r18, u8 *, 4) & (s32) var_r4)) {
        goto block_62;
    }
    var_r3 = 0x10020024;
    if (var_r21 != 0) {
        goto block_61;
    }
    var_r3 = 0x10020023;
block_61:
    var_r4 = (f32 *) (u32) (u64) fn_800A1160(var_r3, temp_r30 + ((var_r24 * temp_r25) + var_r28 + 3), 0xF3U, ((s32)0), ((s32)0), var_f27, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_63;
block_62:
    var_r4 = (f32 *) (u32) (u64) fn_800A1160(var_r21 + 0x10020013, temp_r30 + ((var_r24 * temp_r25) + var_r28 + 3), 0xF3U, ((s32)0), ((s32)0), var_f27, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_63:
    var_r24 += 1;
    var_r21 += 1;
loop_64:
    if (var_r24 < var_r19_5) {
        goto block_54;
    }
    var_r23 += 1;
    var_r28 += 0xC2;
    var_r29 += 0xC2;
    if (var_r23 < 5) {
        goto loop_8;
    }
    return;
}
