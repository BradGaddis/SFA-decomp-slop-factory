#include "types.h"

extern M2C_UNK fn_6_C108();     /* extern */
extern u64 fn_6_C1B8(); /* extern */
__declspec(section ".data") extern u32 lbl_6_data_D18;
__declspec(section ".data") extern f32 lbl_6_rodata_A00;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_BB4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C20;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C28;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C30;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C38;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C40;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C48;
__declspec(section ".data") extern f32 lbl_6_rodata_C50;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C54;
__declspec(section ".data") extern f32 lbl_6_rodata_C58;
__declspec(section ".data") extern f32 lbl_6_rodata_C5C;
__declspec(section ".data") extern f32 lbl_6_rodata_C60;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C64;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C70;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C74;
extern M2C_UNK lbl_80223318;
extern M2C_UNK lbl_802A2D0C;

void fn_6_13858(void *arg0, s32 arg2, s32 arg3) {
    M2C_UNK __attribute__((aligned(16))) sp40;
    M2C_UNK sp20;
    M2C_UNK __attribute__((aligned(16))) sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f31;
    s32 temp_r0_2;
    s32 temp_r24_2;
    s32 temp_r29;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 var_r0;
    s32 var_r26;
    s32 var_r28;
    s32 var_r31;
    s32 var_r6;
    s8 temp_r23;
    s8 var_r25;
    u32 temp_ret;
    u8 temp_r0;
    u8 temp_r0_3;
    u8 temp_r24;
    u8 temp_r3;
    u8 temp_r3_3;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u32 saved_reg_r31;
    var_r31 = saved_reg_r31;
    fn_800A8E04((s32) arg0, (s32) &lbl_6_rodata_A00, arg2, arg3);
    fn_800A8E04((s32) &lbl_6_rodata_A00, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_C20));
    fn_6_C108(0x3C, 0x36, &lbl_6_rodata_C28);
    if ((s32) M2C_FIELD(arg0, u8 *, 0x50) == 0x76) {
        goto block_2;
    }
    return;
block_2:
    temp_r23 = (s8) *(&lbl_80223318 + ((s8) M2C_FIELD(arg0, u8 *, 0x156) * 0x16));
    __m2c_bw1 = (fn_800A8E6C(0xE0, 0x36));
    fn_801F7320((u32) &sp10, (u32) &lbl_6_rodata_C30, (*( f32 *)(void *)&__m2c_bw1));
    temp_ret = fn_800A8E98(M2C_FIELD(arg0, u32 *, 0x4C), (u32) &sp10, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0x146U, temp_ret, 2U, (*( f32 *)(void *)&(temp_ret)));
    fn_800A1160(0x10020010U, 0xC8U, 0x37U, M2C_FIELD(arg0, f32 *, 0xB4));
    fn_800A1160(0x10020011U, 0x226U, 0x37U, M2C_FIELD(arg0, f32 *, 0xB4));
    fn_6_C108(0x28, 0x6A, &lbl_6_rodata_C38);
    fn_6_C108(0xC8, 0x6A, &lbl_6_rodata_C40);
    fn_6_C108(0x1E0, 0x6A, &lbl_6_rodata_C48);
    fn_800A1160(0x10020084U, 0x136U, 0x80U, M2C_FIELD(arg0, f32 *, 0xB4));
    fn_800A1160(0x10020085U, 0x136U, 0x184U, M2C_FIELD(arg0, f32 *, 0xB4));
    var_f31 = lbl_6_rodata_C50;
    var_r26 = 0x7FFFFFFF;
    temp_r29 = temp_r23 * 4;
    var_r25 = 0;
    var_r28 = 0;
loop_3:
    temp_r3 = M2C_FIELD((&lbl_80223318 + ((s8) M2C_FIELD(arg0, u8 *, 0x156) * 0x16) + var_r28), u8 *, 2);
    if ((s8) temp_r3 >= 0) {
        goto block_5;
    }
    var_r25 = 1;
    goto block_18;
block_5:
    var_r31 = fn_8001CAB4((s32) (s8) temp_r3);
    temp_r0 = M2C_FIELD((&lbl_80223318 + ((s8) M2C_FIELD(arg0, u8 *, 0x156) * 0x16)), u8 *, 1);
    if ((s8) temp_r0 == 3) {
        goto block_9;
    }
    if ((s8) temp_r0 >= 3) {
        goto block_16;
    }
    if ((s8) temp_r0 >= 2) {
        goto block_14;
    }
    goto block_16;
block_9:
    temp_r3_2 = M2C_FIELD(var_r31, s32 *, 0xF4);
    if (!temp_r3_2) {
        goto block_11;
    }
    var_r0 = (s32) (M2C_FIELD(temp_r29 + (var_r31 + 0xF0), M2C_UNK *, 0) * 0x64) / temp_r3_2;
    goto block_12;
block_11:
    var_r0 = 0;
block_12:
    if (var_r0 >= var_r26) {
        goto block_18;
    }
    var_r26 = var_r0;
    goto block_18;
block_14:
    temp_f0 = M2C_FIELD(var_r31 + (temp_r29 + 0xF0), M2C_UNK *, 0);
    if (!(temp_f0 < var_f31)) {
        goto block_18;
    }
    var_f31 = temp_f0;
    goto block_18;
block_16:
    temp_r0_2 = M2C_FIELD(temp_r29 + (var_r31 + 0xF0), M2C_UNK *, 0);
    if (temp_r0_2 >= var_r26) {
        goto block_18;
    }
    var_r26 = temp_r0_2;
block_18:
    temp_r24 = M2C_FIELD(arg0, u8 *, 0x155);
    if (var_r28 < (s8) temp_r24) {
        goto block_56;
    }
    if ((s32) ((s8) temp_r24 + 7) <= var_r28) {
        goto block_56;
    }
    fn_801F7320((u32) &sp10, (u32) &lbl_6_rodata_C54);
    temp_r24_2 = (s32) ((lbl_6_rodata_C5C * (f32) (var_r28 - (s8) temp_r24)) + lbl_6_rodata_C58);
    fn_800A719C(0x28, temp_r24_2);
    fn_800A6CF4(0x32U);
    fn_800A719C(0x64, temp_r24_2);
    if (var_r25 == 0) {
        goto block_22;
    }
    goto block_23;
block_22:
block_23:
    __m2c_bw2 = (fn_800A6CF4(0x154U));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw2);
    if (var_r25 == 0) {
        goto block_25;
    }
    fn_800A7134((s32) &lbl_6_rodata_A00, (s32) (u32) (u64) fn_801FA8E4((u32) &sp10, lbl_6_data_D18));
    fn_800A719C((s32) (lbl_6_rodata_C60 - (f32) fn_800A6FE8(&sp10)), temp_r24_2);
    fn_800A7134((s32) &lbl_6_rodata_A00, (s32) (u32) (u64) fn_800A6738());
    goto block_56;
block_25:
    temp_r3_3 = M2C_FIELD((&lbl_80223318 + ((s8) M2C_FIELD(arg0, u8 *, 0x156) * 0x16)), u8 *, 1);
    if ((s32) temp_r3_3 == 3) {
        goto block_27;
    }
    goto block_43;
block_27:
    temp_r3_4 = M2C_FIELD(var_r31, s32 *, 0xF4);
    if (!temp_r3_4) {
        goto block_29;
    }
    var_r6 = (s32) (M2C_FIELD(temp_r29 + (var_r31 + 0xF0), M2C_UNK *, 0) * 0x64) / temp_r3_4;
    goto block_30;
block_29:
    var_r6 = 0;
block_30:
    spC = (*( f32 *)(void *)&(var_r6));
    temp_r0_3 = M2C_FIELD((&lbl_80223318 + ((s8) M2C_FIELD(arg0, u8 *, 0x156) * 0x16)), u8 *, 1);
    if ((s8) temp_r0_3 == 0) {
        goto block_56;
    }
    if ((s8) temp_r0_3 == 3) {
        goto block_40;
    }
    if ((s8) temp_r0_3 >= 3) {
        goto block_36;
    }
    if ((s8) temp_r0_3 == 1) {
        goto block_38;
    }
    if ((s8) temp_r0_3 >= 1) {
        goto block_39;
    }
    goto block_42;
block_36:
    if ((s8) temp_r0_3 >= 5) {
        goto block_42;
    }
    goto block_41;
block_38:
    fn_801F7320((u32) &sp40, (u32) &lbl_6_rodata_BB4, temp_f1);
    goto block_42;
block_39:
    fn_801F7320((u32) &sp40, (u32) &lbl_6_rodata_C64, temp_f1);
    goto block_42;
block_40:
    fn_801F7320((u32) &sp40, (u32) &lbl_6_rodata_C70, temp_f1);
    goto block_42;
block_41:
    fn_801F7320((u32) &sp40, (u32) &lbl_6_rodata_C74, temp_f1);
block_42:
    fn_800A719C(0x244 - fn_800A6FE8(&sp40), temp_r24_2);
    fn_800A6738();
    goto block_56;
block_43:
    sp8 = M2C_FIELD(temp_r29 + (var_r31 + 0xF0), M2C_UNK *, 0);
    if ((s8) temp_r3_3 == 0) {
        goto block_56;
    }
    if ((s8) temp_r3_3 == 3) {
        goto block_53;
    }
    if ((s8) temp_r3_3 >= 3) {
        goto block_49;
    }
    if ((s8) temp_r3_3 == 1) {
        goto block_51;
    }
    if ((s8) temp_r3_3 >= 1) {
        goto block_52;
    }
    goto block_55;
block_49:
    if ((s8) temp_r3_3 >= 5) {
        goto block_55;
    }
    goto block_54;
block_51:
    fn_801F7320((u32) &sp20, (u32) &lbl_6_rodata_BB4, temp_f1);
    goto block_55;
block_52:
    fn_801F7320((u32) &sp20, (u32) &lbl_6_rodata_C64, temp_f1);
    goto block_55;
block_53:
    fn_801F7320((u32) &sp20, (u32) &lbl_6_rodata_C70, temp_f1);
    goto block_55;
block_54:
    fn_801F7320((u32) &sp20, (u32) &lbl_6_rodata_C74, temp_f1);
block_55:
    fn_800A719C(0x244 - fn_800A6FE8(&sp20), temp_r24_2);
    fn_800A6738();
block_56:
    var_r28 += 1;
    if (var_r28 < 0x14) {
        goto loop_3;
    }
    return;
}
