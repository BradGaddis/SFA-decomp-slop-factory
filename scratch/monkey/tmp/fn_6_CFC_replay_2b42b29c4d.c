#include "types.h"

extern s32 fn_6_9F14();                  /* extern */
extern M2C_UNK fn_6_A540();                         /* extern */
extern M2C_UNK fn_6_AD04();                /* extern */
extern void *lbl_6_bss_260;
__declspec(section ".data") extern M2C_UNK lbl_6_data_0;
__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
__declspec(section ".data") extern f32 lbl_6_rodata_588;
__declspec(section ".data") extern f32 lbl_6_rodata_58C;
__declspec(section ".data") extern f32 lbl_6_rodata_590;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_594;
__declspec(section ".data") extern f32 lbl_6_rodata_59C;
__declspec(section ".data") extern f32 lbl_6_rodata_5A4;
__declspec(section ".data") extern f32 lbl_6_rodata_5A8;
__declspec(section ".data") extern f32 lbl_6_rodata_5AC;
__declspec(section ".data") extern f32 lbl_6_rodata_5B0;
__declspec(section ".data") extern f32 lbl_6_rodata_5B4;
__declspec(section ".data") extern f32 lbl_6_rodata_5B8;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_802A2D0C;

void fn_6_CFC(void *arg0, f32 farg3, f32 farg4) {
    M2C_UNK *var_r26;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0;
    s32 var_r25;
    s32 var_r27;
    u32 temp_r23;
    u32 temp_r23_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u8 temp_r0;

    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s8 *, 8) = 1;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
        fn_800A7134((s32) &lbl_6_rodata_510, (s32) (u32) (u64) fn_80180218(0x2000U, lbl_6_rodata_588, lbl_6_rodata_58C, lbl_6_rodata_590, farg3, farg4));
        fn_800A7134((s32) &lbl_6_rodata_510);
        fn_800A8E6C(0, 9);
        if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
            fn_800A8D94(-2, 0);
            fn_800A8DA8(0x18);
        } else {
            fn_800A8D94(0, 0);
            fn_800A8DA8(0x27);
        }
        temp_ret = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_594, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
        fn_800A8278(0x280U, temp_ret, 3U, (*( f32 *)(void *)&(temp_ret)));
        fn_800A8DA8(0);
        fn_800A7134((s32) &lbl_6_rodata_510);
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x50);
        if ((s32) temp_r0 != 0x3F) {
            if ((s32) temp_r0 < 0x3F) {
                if ((s32) temp_r0 < 0x3E) {

                } else {
                    temp_f1 = M2C_FIELD(arg0, f32 *, 0x5C);
                    M2C_FIELD(arg0, f32 *, 0x128) = (f32) (temp_f1 / lbl_6_rodata_59C);
                    if (fn_6_9F14(arg0, &lbl_6_rodata_59C, temp_f1) == 0) {
                        fn_6_A540((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6), M2C_FIELD(arg0, f32 *, 0x128));
                        fn_6_AD04((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6), 0, M2C_FIELD(arg0, f32 *, 0x128));
                        if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x3F) {

                        } else {
                            fn_800A1160(0x1002001FU, 0xE0U, 0x58U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
                            fn_800A1160(0x10020010U, 4U, 0x95U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
                            fn_800A1160(0x10020011U, 0x267U, 0x95U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
                        }
                    }
                }
            } else if ((s32) temp_r0 != 0x42) {
                if ((s32) temp_r0 < 0x42) {
                    if (fn_6_9F14(arg0) == 0) {
                        fn_6_A540((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6), M2C_FIELD(arg0, f32 *, 0x128));
                        fn_6_AD04((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6), 0, M2C_FIELD(arg0, f32 *, 0x128));
                        if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x3F) {

                        } else {
                            fn_800A1160(0x1002001FU, 0xE0U, 0x58U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
                            fn_800A1160(0x10020010U, 4U, 0x95U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
                            fn_800A1160(0x10020011U, 0x267U, 0x95U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
                        }
                    }
                    fn_800A1160(0x10020071U, 0xA4U, 0x32U, lbl_6_rodata_510);
                    var_r25 = 0;
                    var_r26 = &lbl_802995E0;
                    var_r27 = 0x5E;
                    do {
                        fn_800A719C(0x143, var_r27);
                        temp_ret_2 = fn_800A8E6C(0x143, var_r27);
                        fn_800A70F4(temp_ret_2, (s32) (u32) (u64) temp_ret_2);
                        fn_800A8DF0();
                        if (var_r25 != 1) {
                            if (var_r25 < 1) {
                                if (var_r25 < 0) {

                                } else {
                                    if ((s32) M2C_FIELD(var_r26, u8 *, 8) != 1) {
                                        fn_800A8DF0((s32) &lbl_6_rodata_510);
                                    }
                                    temp_r23 = *((u8 *)&lbl_6_data_0 + 0x9A4 + ((s8) M2C_FIELD(var_r26, u8 *, 8) * 4));
                                    fn_800A8E6C(0x143, var_r27);
                                    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
                                        fn_800A8D94(-2, 0);
                                        fn_800A8DA8(0x18);
                                    } else {
                                        fn_800A8D94(0, 0);
                                        fn_800A8DA8(0x27);
                                    }
                                    temp_ret_3 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), temp_r23, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
                                    fn_800A8278(0x86U, temp_ret_3, 3U, (*( f32 *)(void *)&(temp_ret_3)));
                                    fn_800A8DA8(0);
                                }
                            } else if (var_r25 < 5) {
                                temp_r23_2 = *((u8 *)&lbl_6_data_0 + 0x9BC + ((s8) M2C_FIELD(var_r26, u8 *, 8) * 4));
                                fn_800A8E6C(0x143, var_r27);
                                if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
                                    fn_800A8D94(-2, 0);
                                    fn_800A8DA8(0x18);
                                } else {
                                    fn_800A8D94(0, 0);
                                    fn_800A8DA8(0x27);
                                }
                                temp_ret_4 = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), temp_r23_2, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
                                fn_800A8278(0x86U, temp_ret_4, 3U, (*( f32 *)(void *)&(temp_ret_4)));
                                fn_800A8DA8(0);
                            }
                        } else if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 8) != 1) {
                            if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 8) < 1) {
                                if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 8) < 0) {

                                } else {
                                    fn_800A6CF4(0x86U);
                                }
                            } else if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 8) < 3) {
                                fn_800A6CF4(0x86U);
                            }
                        } else {
                            fn_800A6CF4(0x86U);
                        }
                        if (((u8) M2C_FIELD(arg0, u8 *, 0x50) == 0x40) && (var_r25 == (s8) M2C_FIELD(arg0, u8 *, 0xFF))) {
                            fn_800A1160(0x10020010U, 0x146U, var_r27 - 1, M2C_FIELD(arg0, f32 *, 0xB4));
                            fn_800A1160(0x10020011U, 0x1AFU, var_r27 - 1, M2C_FIELD(arg0, f32 *, 0xB4));
                        }
                        var_r25 += 1;
                        var_r26 += 1;
                        var_r27 += 0x1F;
                    } while (var_r25 < 5);
                    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x20) == 0) {
                        fn_800A0FF0(0x10020077U, 0xB0U, 0xD8U, (u32) &lbl_6_rodata_510, 0x10020000U, lbl_6_rodata_510, lbl_6_rodata_5A4, lbl_6_rodata_5A8);
                    }
                    if ((u32) (M2C_FIELD(((u8 *)&lbl_6_data_0 + 0x5DC + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6) * 0xC)), s32 *, 4) + 0xEFFE0000) == 0x5AU) {
                        fn_800A0FF0(0x10020077U, 0xB0U, 0x5CU, (u32) &lbl_6_rodata_510, 0x10020000U, lbl_6_rodata_510, lbl_6_rodata_5A4, lbl_6_rodata_5A8);
                        fn_800A0FF0(0x10020077U, 0xB0U, 0x7BU, (u32) &lbl_6_rodata_510, 0x10020000U, lbl_6_rodata_510, lbl_6_rodata_5A4, lbl_6_rodata_5A8);
                        fn_800A0FF0(0x10020077U, 0xB0U, 0xB9U, (u32) &lbl_6_rodata_510, 0x10020000U, lbl_6_rodata_510, lbl_6_rodata_5A4, lbl_6_rodata_5A8);
                    }
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x50) == 0x41) {
                        fn_800A1160(0x1002003CU, 0xFCU, 0x100U, M2C_FIELD(arg0, f32 *, 0xB4));
                    }
                }
            } else {
                temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x5C);
                if (temp_f1_2 >= lbl_6_rodata_59C) {
                    var_f0 = lbl_6_rodata_514;
                } else {
                    var_f0 = lbl_6_rodata_510 - (temp_f1_2 / lbl_6_rodata_59C);
                }
                M2C_FIELD(arg0, f32 *, 0x128) = var_f0;
                if (fn_6_9F14(arg0) == 0) {
                    fn_6_A540((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6), M2C_FIELD(arg0, f32 *, 0x128));
                    fn_6_AD04((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6), 0, M2C_FIELD(arg0, f32 *, 0x128));
                    if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x3F) {

                    } else {
                        fn_800A1160(0x1002001FU, 0xE0U, 0x58U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
                        fn_800A1160(0x10020010U, 4U, 0x95U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
                        fn_800A1160(0x10020011U, 0x267U, 0x95U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
                    }
                }
            }
        } else if (fn_6_9F14(arg0) == 0) {
            fn_6_A540((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6), M2C_FIELD(arg0, f32 *, 0x128));
            fn_6_AD04((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6), 0, M2C_FIELD(arg0, f32 *, 0x128));
            if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x3F) {

            } else {
                fn_800A1160(0x1002001FU, 0xE0U, 0x58U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
                fn_800A1160(0x10020010U, 4U, 0x95U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
                fn_800A1160(0x10020011U, 0x267U, 0x95U, M2C_FIELD(arg0, f32 *, 0x128) * M2C_FIELD(arg0, f32 *, 0xB4));
            }
        }
        fn_8018079C(lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0, lbl_6_rodata_514, lbl_6_rodata_5B4, lbl_6_rodata_5B8);
    }
}