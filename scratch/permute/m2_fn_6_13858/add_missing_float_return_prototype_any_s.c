#include "types.h"

M2C_UNK fn_6_C108(M2C_UNK, M2C_UNK, M2C_UNK *);     /* extern */
u64 fn_6_C1B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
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
    M2C_UNK sp40;
    M2C_UNK sp20;
    M2C_UNK sp10;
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

    u32 saved_reg_r31;
    var_r31 = saved_reg_r31;
    fn_800A8E04((s32) arg0, (s32) &lbl_6_rodata_A00, arg2, arg3);
    fn_800A8E04((s32) &lbl_6_rodata_A00, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_C20), ((s32)0), ((s32)0));
    fn_6_C108(0x3C, 0x36, &lbl_6_rodata_C28);
    if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x76) {
        return;
    }
    temp_r23 = (s8) *(&lbl_80223318 + ((s8) M2C_FIELD(arg0, u8 *, 0x156) * 0x16));
    fn_801F7320((u32) &sp10, (u32) &lbl_6_rodata_C30, M2C_BITWISE(f32, fn_800A8E6C(0xE0, 0x36)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_ret = fn_800A8E98(M2C_FIELD(arg0, u32 *, 0x4C), (u32) &sp10, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0x146U, temp_ret, 2U, M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0));
    fn_800A1160(0x10020010U, 0xC8U, 0x37U, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A1160(0x10020011U, 0x226U, 0x37U, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_6_C108(0x28, 0x6A, &lbl_6_rodata_C38);
    fn_6_C108(0xC8, 0x6A, &lbl_6_rodata_C40);
    fn_6_C108(0x1E0, 0x6A, &lbl_6_rodata_C48);
    fn_800A1160(0x10020084U, 0x136U, 0x80U, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A1160(0x10020085U, 0x136U, 0x184U, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_f31 = lbl_6_rodata_C50;
    var_r26 = 0x7FFFFFFF;
    temp_r29 = temp_r23 * 4;
    var_r25 = 0;
    var_r28 = 0;
    do {
        temp_r3 = M2C_FIELD((&lbl_80223318 + ((s8) M2C_FIELD(arg0, u8 *, 0x156) * 0x16) + var_r28), u8 *, 2);
        if ((s8) temp_r3 < 0) {
            var_r25 = 1;
        } else {
            /* add `extern f32 fn_8001CAB4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r31 = fn_8001CAB4((s32) (s8) temp_r3);
            temp_r0 = M2C_FIELD((&lbl_80223318 + ((s8) M2C_FIELD(arg0, u8 *, 0x156) * 0x16)), u8 *, 1);
            if ((s8) temp_r0 != 3) {
                if ((s8) temp_r0 < 3) {
                    if ((s8) temp_r0 < 2) {
                            }
                    temp_f0 = M2C_FIELD(var_r31 + (temp_r29 + 0xF0), M2C_UNK *, 0);
                    if (temp_f0 < var_f31) {
                        var_f31 = temp_f0;
                    }
                } else {
block_16:
                    temp_r0_2 = M2C_FIELD(temp_r29 + (var_r31 + 0xF0), M2C_UNK *, 0);
                    if (temp_r0_2 < var_r26) {
                        var_r26 = temp_r0_2;
                    }
                }
            } else {
                temp_r3_2 = M2C_FIELD(var_r31, s32 *, 0xF4);
                if (temp_r3_2 != 0) {
                    var_r0 = (s32) (M2C_FIELD(temp_r29 + (var_r31 + 0xF0), M2C_UNK *, 0) * 0x64) / temp_r3_2;
                } else {
                    var_r0 = 0;
                }
                if (var_r0 < var_r26) {
                    var_r26 = var_r0;
                }
            }
        }
        temp_r24 = M2C_FIELD(arg0, u8 *, 0x155);
        if ((var_r28 >= (s8) temp_r24) && ((s32) ((s8) temp_r24 + 7) > var_r28)) {
            fn_801F7320((u32) &sp10, (u32) &lbl_6_rodata_C54, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_r24_2 = (s32) ((lbl_6_rodata_C5C * (f32) (var_r28 - (s8) temp_r24)) + lbl_6_rodata_C58);
            fn_800A719C(0x28, temp_r24_2);
            fn_800A6CF4(0x32U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_800A719C(0x64, temp_r24_2);
            if (var_r25 != 0) {

            }
            temp_f1 = M2C_BITWISE(f32, fn_800A6CF4(0x154U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            if (var_r25 != 0) {
                fn_800A7134((s32) &lbl_6_rodata_A00, (s32) (u32) (u64) fn_801FA8E4((u32) &sp10, lbl_6_data_D18, ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
                fn_800A719C((s32) (lbl_6_rodata_C60 - (f32) fn_800A6FE8(&sp10)), temp_r24_2);
                fn_800A7134((s32) &lbl_6_rodata_A00, (s32) (u32) (u64) fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
            } else {
                temp_r3_3 = M2C_FIELD((&lbl_80223318 + ((s8) M2C_FIELD(arg0, u8 *, 0x156) * 0x16)), u8 *, 1);
                if ((s32) temp_r3_3 != 3) {
                    sp8 = M2C_FIELD(temp_r29 + (var_r31 + 0xF0), M2C_UNK *, 0);
                    if ((s8) temp_r3_3 != 0) {
                        if ((s8) temp_r3_3 != 3) {
                            if ((s8) temp_r3_3 < 3) {
                                if ((s8) temp_r3_3 != 1) {
                                    if ((s8) temp_r3_3 < 1) {

                                    } else {
                                        fn_801F7320((u32) &sp20, (u32) &lbl_6_rodata_C64, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                    }
                                } else {
                                    fn_801F7320((u32) &sp20, (u32) &lbl_6_rodata_BB4, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                }
                            } else if ((s8) temp_r3_3 < 5) {
                                fn_801F7320((u32) &sp20, (u32) &lbl_6_rodata_C74, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                            }
                        } else {
                            fn_801F7320((u32) &sp20, (u32) &lbl_6_rodata_C70, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        }
                        fn_800A719C(0x244 - fn_800A6FE8(&sp20), temp_r24_2);
                        fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                } else {
                    temp_r3_4 = M2C_FIELD(var_r31, s32 *, 0xF4);
                    if (temp_r3_4 != 0) {
                        var_r6 = (s32) (M2C_FIELD(temp_r29 + (var_r31 + 0xF0), M2C_UNK *, 0) * 0x64) / temp_r3_4;
                    } else {
                        var_r6 = 0;
                    }
                    spC = M2C_BITWISE(f32, var_r6);
                    temp_r0_3 = M2C_FIELD((&lbl_80223318 + ((s8) M2C_FIELD(arg0, u8 *, 0x156) * 0x16)), u8 *, 1);
                    if ((s8) temp_r0_3 != 0) {
                        if ((s8) temp_r0_3 != 3) {
                            if ((s8) temp_r0_3 < 3) {
                                if ((s8) temp_r0_3 != 1) {
                                    if ((s8) temp_r0_3 < 1) {

                                    } else {
                                        fn_801F7320((u32) &sp40, (u32) &lbl_6_rodata_C64, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                    }
                                } else {
                                    fn_801F7320((u32) &sp40, (u32) &lbl_6_rodata_BB4, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                }
                            } else if ((s8) temp_r0_3 < 5) {
                                fn_801F7320((u32) &sp40, (u32) &lbl_6_rodata_C74, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                            }
                        } else {
                            fn_801F7320((u32) &sp40, (u32) &lbl_6_rodata_C70, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        }
                        fn_800A719C(0x244 - fn_800A6FE8(&sp40), temp_r24_2);
                        fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                }
            }
        }
        var_r28 += 1;
    } while (var_r28 < 0x14);
}
