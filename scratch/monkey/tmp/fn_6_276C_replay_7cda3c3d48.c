#include "types.h"

extern M2C_UNK fn_6_B0B0();                   /* extern */
extern void *lbl_6_bss_260;
__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
__declspec(section ".data") extern f32 lbl_6_rodata_588;
__declspec(section ".data") extern f32 lbl_6_rodata_58C;
__declspec(section ".data") extern f32 lbl_6_rodata_590;
__declspec(section ".data") extern f32 lbl_6_rodata_59C;
__declspec(section ".data") extern f32 lbl_6_rodata_5AC;
__declspec(section ".data") extern f32 lbl_6_rodata_5B0;
__declspec(section ".data") extern f32 lbl_6_rodata_5B4;
__declspec(section ".data") extern f32 lbl_6_rodata_5B8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_648;
extern M2C_UNK lbl_8021D06C;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_802A2D0C;

void fn_6_276C(void *arg0, f32 farg3, f32 farg4) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0;
    s32 temp_r31;
    s32 temp_r4;
    s32 temp_r6_2;
    s32 var_ctr;
    s32 var_r26;
    s32 var_r29;
    s32 var_r30;
    u32 temp_r6;
    u32 temp_r6_3;
    u32 temp_ret;
    u32 var_r3;
    u32 var_r6;
    u32 var_r7;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r3_2;
    u8 temp_r5;
    void *temp_r28;
    void *temp_r3;

    temp_r28 = &lbl_8021D06C + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 4) * 7);
    fn_80180218(0x2000U, lbl_6_rodata_588, lbl_6_rodata_58C, lbl_6_rodata_590, farg3, farg4);
    if ((s32) M2C_FIELD(arg0, u8 *, 0x50) == 0xB) {
        goto block_2;
    }
    goto block_5;
block_2:
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x5C) / lbl_6_rodata_59C;
    M2C_FIELD(arg0, f32 *, 0x128) = temp_f1;
    if (!(temp_f1 > lbl_6_rodata_510)) {
        goto block_4;
    }
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_6_rodata_510;
block_4:
    fn_6_B0B0(arg0);
block_5:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
        goto block_7;
    }
    fn_8018079C(lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0, lbl_6_rodata_514, lbl_6_rodata_5B4, lbl_6_rodata_5B8);
    return;
block_7:
    temp_r4 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10);
    temp_r3 = (void *) (temp_r4 + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10));
    M2C_FIELD(temp_r3, s8 *, 8) = 1;
    fn_800A7134((s32) temp_r3, temp_r4, 1, ((s32)0));
    fn_800A8E6C(0, 9);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_9;
    }
    goto block_10;
block_9:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_11;
block_10:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_11:
    temp_ret = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_648, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0x280U, temp_ret, 3U, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0));
    fn_800A8DA8(0);
    fn_800A7134((s32) &lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0));
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x50);
    if ((s32) temp_r0 == 0x13) {
        goto block_21;
    }
    if ((s32) temp_r0 >= 0x13) {
        goto block_16;
    }
    if ((s32) temp_r0 >= 0x10) {
        goto block_22;
    }
    if ((s32) temp_r0 >= 0xC) {
        goto block_21;
    }
    goto block_22;
block_16:
    if ((s32) temp_r0 >= 0x15) {
        goto block_22;
    }
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x5C);
    ((s32)0);
    if (temp_f1_2 != lbl_6_rodata_59C) {
        goto block_19;
    }
    var_f0 = lbl_6_rodata_514;
    goto block_20;
block_19:
    var_f0 = lbl_6_rodata_510 - (temp_f1_2 / lbl_6_rodata_59C);
block_20:
    M2C_FIELD(arg0, f32 *, 0x128) = var_f0;
    fn_6_B0B0(arg0);
    goto block_22;
block_21:
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_6_rodata_510;
    fn_6_B0B0(arg0, &lbl_6_rodata_510);
block_22:
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x50);
    if ((s32) temp_r0_2 >= 0x10) {
        goto block_48;
    }
    if ((s32) temp_r0_2 >= 0xE) {
        goto block_25;
    }
    goto block_48;
block_25:
    temp_r6 = (0x15C / (s8) M2C_FIELD(arg0, u8 *, 0x139)) - 0x49;
    temp_r6_2 = (s32) ((temp_r6 >> 0x1FU) + temp_r6) >> 1;
    temp_r31 = temp_r6_2 + 0x19;
    fn_800A1160(0x10020016U, 0x79U, 0xEBU, (u32) temp_r6_2, ((s32)0), lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r29 = 0;
    var_r26 = 0;
    var_r30 = 0;
    goto loop_37;
block_26:
    goto loop_28;
block_27:
    var_r29 += 1;
    var_r26 += 2;
loop_28:
    temp_r6_3 = 1 << var_r29;
    if (!(M2C_FIELD(temp_r28, u8 *, 2) & temp_r6_3)) {
        goto block_27;
    }
    if (!(M2C_FIELD(temp_r28, u8 *, 4) & temp_r6_3)) {
        goto block_33;
    }
    var_r3 = 0x10020022;
    if (var_r29 != 0) {
        goto block_32;
    }
    var_r3 = 0x10020021;
block_32:
    fn_800A1160(var_r3, temp_r31 + (var_r30 * (0x15C / (s8) temp_r0_3)) + 0x79, 0x120U, temp_r6_3, ((s32)0), lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_36;
block_33:
    if (!(M2C_FIELD(temp_r28, u8 *, 1) & temp_r6_3)) {
        goto block_35;
    }
    fn_800A1160(var_r26 + 0x10020018, temp_r31 + (var_r30 * (0x15C / (s8) temp_r0_3)) + 0x79, 0x120U, temp_r6_3, ((s32)0), lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_36;
block_35:
    fn_800A1160(var_r26 + 0x10020017, temp_r31 + (var_r30 * (0x15C / (s8) temp_r0_3)) + 0x79, 0x120U, temp_r6_3, ((s32)0), lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_36:
    var_r30 += 1;
    var_r29 += 1;
    var_r26 += 2;
loop_37:
    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x139);
    if (var_r30 < (s8) temp_r0_3) {
        goto block_26;
    }
    temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x50);
    if ((s32) temp_r3_2 == 0xF) {
        goto block_47;
    }
    if ((s32) temp_r3_2 >= 0xF) {
        goto block_48;
    }
    if ((s32) temp_r3_2 >= 0xE) {
        goto block_42;
    }
    goto block_48;
block_42:
    temp_r5 = M2C_FIELD(arg0, u8 *, 0x138);
    var_r7 = 0;
    var_r6 = 0;
    var_ctr = (s8) temp_r5 + 1;
    if ((s8) temp_r5 < 0) {
        goto block_46;
    }
loop_43:
    if (!(M2C_FIELD(temp_r28, u8 *, 2) & (1 << var_r7))) {
        goto block_45;
    }
    var_r6 += 1;
block_45:
    var_r7 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_43;
    }
block_46:
    fn_800A1160(0x10020020U, temp_r31 + ((var_r6 - 1) * (0x15C / (s8) temp_r0_3)) + 0x75, 0x11DU, var_r6, var_r7, M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_48;
block_47:
    fn_800A1160(0x1002003CU, 0x101U, 0x165U, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_48:
    fn_8018079C(lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0, lbl_6_rodata_514, lbl_6_rodata_5B4, lbl_6_rodata_5B8);
    return;
}
