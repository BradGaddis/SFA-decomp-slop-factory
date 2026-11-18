#include "types.h"

extern void *lbl_6_bss_260;
__declspec(section ".data") extern M2C_UNK lbl_6_data_4C;
__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
__declspec(section ".data") extern f32 lbl_6_rodata_588;
__declspec(section ".data") extern f32 lbl_6_rodata_58C;
__declspec(section ".data") extern f32 lbl_6_rodata_590;
__declspec(section ".data") extern f32 lbl_6_rodata_5AC;
__declspec(section ".data") extern f32 lbl_6_rodata_5B0;
__declspec(section ".data") extern f32 lbl_6_rodata_5B4;
__declspec(section ".data") extern f32 lbl_6_rodata_5B8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_5BC;
__declspec(section ".data") extern f32 lbl_6_rodata_640;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_644;
extern M2C_UNK lbl_802A2D0C;

void fn_6_22EC(u8 *arg0, f32 farg3, f32 farg4) {
    s8 sp9;
    u8 sp8;
    s32 temp_r29;
    s32 var_r23;
    s32 var_r23_2;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r25;
    s32 var_r25_2;
    s32 var_r27;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 var_r26;
    u32 var_r28;
    u8 temp_r3;
    u8 temp_r6;

    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s8 *, 8) = 1;
    temp_r29 = (s8) M2C_FIELD(arg0, u8 *, 0x142) * 8;
    fn_800A7134((s32) &lbl_6_rodata_510, (s32) (u32) (u64) fn_80180218(0x2000U, lbl_6_rodata_588, lbl_6_rodata_58C, lbl_6_rodata_590, farg3, farg4));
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
    /* add `extern f32 fn_800A8E98(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_5BC, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0x280U, temp_ret, 3U, (*( f32 *)(void *)&(temp_ret)));
    fn_800A8DA8(0);
    fn_800A7134((s32) &lbl_6_rodata_510);
    fn_800A719C(0x16, 0x104);
    if ((s32) M2C_FIELD(arg0, u8 *, 0x50) == 0x30) {
        goto block_6;
    }
    goto block_27;
block_6:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) != 1) {
        goto block_27;
    }
    fn_800A70F4((s32) &lbl_6_rodata_640);
    var_r23 = 0;
    var_r25 = 0;
    goto loop_10;
block_8:
    temp_r3 = *(arg0 + (var_r25 + 0x1C0));
    if ((s8) temp_r3 == 0) {
        goto block_11;
    }
    sp8 = temp_r3;
    sp9 = 0;
    var_r23 += fn_800A7084(&sp8);
    var_r25 += 1;
loop_10:
    if (var_r25 < (s8) M2C_FIELD(arg0, u8 *, 0x144)) {
        goto block_8;
    }
block_11:
    if (strlen((s32) (arg0 + 0x1C0)) >= (u32) (s8) M2C_FIELD(arg0, u8 *, 0x144)) {
        goto block_13;
    }
    temp_r3_2 = 0x118 - (var_r23 + fn_800A7084(&lbl_6_rodata_644));
    var_r24 = ((s32) ((temp_r3_2 >> 0x1FU) + temp_r3_2) >> 1) + 0x2C;
    fn_800A719C(var_r24 + var_r23, 0x4A);
    fn_800A7134((s32) &lbl_6_rodata_510);
    fn_800A6738();
    goto block_14;
block_13:
    temp_r3_3 = 0x118 - var_r23;
    var_r24 = ((s32) ((temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1) + 0x2C;
block_14:
    fn_800A719C(var_r24, 0x4A);
    fn_800A7134((s32) &lbl_6_rodata_510);
    fn_800A70F4((s32) &lbl_6_rodata_510, (s32) (u32) (u64) fn_800A6738());
    fn_800A7134((s32) &lbl_6_rodata_510);
    var_r23_2 = 0;
    var_r26 = 0U;
    var_r25_2 = 0x86;
loop_15:
    var_r28 = var_r26;
    var_r24_2 = 0;
    var_r27 = 0x2C;
loop_16:
    if (var_r28 >= strlen(*((u8 *)&lbl_6_data_4C + temp_r29))) {
        goto block_18;
    }
    sp8 = M2C_FIELD(var_r26 + (*((u8 *)&lbl_6_data_4C + temp_r29) + var_r24_2), M2C_UNK *, 0);
    sp9 = 0;
    temp_r3_4 = 0x18 - fn_800A7084(&sp8);
    fn_800A719C(((s32) ((temp_r3_4 >> 0x1FU) + temp_r3_4) >> 1) + var_r27, var_r25_2);
    fn_800A6738();
block_18:
    var_r24_2 += 1;
    var_r27 += 0x30;
    var_r28 += 1;
    if (var_r24_2 < 0xC) {
        goto loop_16;
    }
    var_r23_2 += 1;
    var_r25_2 += 0x30;
    var_r26 += 0xC;
    if (var_r23_2 < 5) {
        goto loop_15;
    }
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x141);
    if (temp_r6 >= 0x64U) {
        goto block_22;
    }
    fn_800A1160(0x1002003AU, ((M2C_FIELD(arg0, u8 *, 0x141) % 12) * 0x30) + 0x20, ((M2C_FIELD(arg0, u8 *, 0x141) / 12) * 0x30) + 0x7A, (u32) temp_r6, M2C_FIELD(arg0, f32 *, 0xB4));
    goto block_25;
block_22:
    if (temp_r6 >= 0xC8U) {
        goto block_24;
    }
    fn_800A1160(0x1002003BU, ((temp_r6 - 0x66) * 0x55) + 0x7E, 0x17FU, (u32) temp_r6, M2C_FIELD(arg0, f32 *, 0xB4));
    goto block_25;
block_24:
    fn_800A1160(0x1002003CU, ((temp_r6 - 0xC8) * 0x91) + 0x14C, 0x180U, (u32) temp_r6, M2C_FIELD(arg0, f32 *, 0xB4));
block_25:
    fn_800A1160(0x1002003DU, (((s8) M2C_FIELD(arg0, u8 *, 0x142) - 2) * 0x55) + 0x7E, 0x17FU, lbl_6_rodata_510);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x149) == 0) {
        goto block_27;
    }
    fn_800A1160(0x1002003EU, 0x7CU, 0xC8U, lbl_6_rodata_510);
block_27:
    fn_8018079C(lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0, lbl_6_rodata_514, lbl_6_rodata_5B4, lbl_6_rodata_5B8);
    return;
}
