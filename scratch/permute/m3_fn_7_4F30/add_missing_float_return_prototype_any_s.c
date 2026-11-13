#include "types.h"

extern void *lbl_7_bss_10;
__declspec(section ".data") extern u32 lbl_7_data_BC4;
__declspec(section ".data") extern u32 lbl_7_data_BD8;
__declspec(section ".data") extern const f32 lbl_7_rodata_1B4;
__declspec(section ".data") extern const f32 lbl_7_rodata_1B8;
__declspec(section ".data") extern f32 lbl_7_rodata_1BC;
__declspec(section ".data") extern f32 lbl_7_rodata_1C0;
__declspec(section ".data") extern f32 lbl_7_rodata_1C4;
__declspec(section ".data") extern f32 lbl_7_rodata_1C8;
__declspec(section ".data") extern f32 lbl_7_rodata_1CC;
__declspec(section ".data") extern f32 lbl_7_rodata_1D0;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_1D4;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_1EC;
__declspec(section ".data") extern f32 lbl_7_rodata_1F4;
__declspec(section ".data") extern f32 lbl_7_rodata_1F8;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_1FC;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_204;
__declspec(section ".data") extern f32 lbl_7_rodata_20C;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_214;
__declspec(section ".data") extern f64 lbl_7_rodata_220;
__declspec(section ".data") extern f32 lbl_7_rodata_228;
__declspec(section ".data") extern f32 lbl_7_rodata_22C;
__declspec(section ".data") extern f32 lbl_7_rodata_234;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_238;
__declspec(section ".data") extern f32 lbl_7_rodata_240;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_244;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_260;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_268;
__declspec(section ".data") extern f32 lbl_7_rodata_270;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_278;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2D0C;

void fn_7_4F30(u8 *arg0) {
    M2C_UNK sp60;
    M2C_UNK sp4C;
    M2C_UNK sp38;
    M2C_UNK sp24;
    M2C_UNK sp10;
    s32 sp8;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    s32 temp_cr0_eq;
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r17;
    s32 temp_r18;
    s32 var_r17_2;
    s32 var_r17_3;
    s32 var_r19;
    s32 var_r19_3;
    s32 var_r20_2;
    s32 var_r3;
    s32 var_r6;
    u32 *var_r17;
    u32 *var_r18;
    u32 *var_r19_2;
    u32 *var_r20;
    u32 *var_r4;
    u32 temp_r0_2;
    u32 temp_r6;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 var_r3_2;
    u8 temp_r3;
    u8 temp_r3_2;
    u8 var_r6_2;
    u8 var_r7;
    u8 var_r8;
    u8 *var_r18_2;

    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x2CC), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0xAC) * 0x10)), s8 *, 8) = 1;
    fn_801775E4();
    fn_8017703C(lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1C0, lbl_7_rodata_1C4, lbl_7_rodata_1BC, lbl_7_rodata_1B4);
    fn_800A7134((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_801803D0(0x1555U, lbl_7_rodata_1C8, lbl_7_rodata_1CC, lbl_7_rodata_1D0), ((s32)0), ((s32)0));
    fn_800A8E6C(0, 0xA);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        fn_800A8DA8(0x18);
        fn_800A8D94(0, 0);
    } else {
        fn_800A8DA8(0x25);
        fn_800A8D94(0, 0);
    }
    temp_ret = fn_800A8E98(M2C_FIELD(lbl_7_bss_10, u32 *, 0x210), (u32) &lbl_7_rodata_1D4, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8DF0((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_800A8278(0x280U, temp_ret, 3U, M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0)));
    fn_800A7134((s32) &lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0));
    fn_801F7320((u32) &sp60, (u32) &lbl_7_rodata_1FC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A8E6C(0xC2, 0x36);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        fn_800A8DA8(0x18);
        fn_800A8D94(0, 0);
    } else {
        fn_800A8DA8(0x25);
        fn_800A8D94(0, 0);
    }
    temp_ret_2 = fn_800A8E98(M2C_FIELD(lbl_7_bss_10, u32 *, 0x210), (u32) &sp60, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A7134((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_800A8278(0x1AAU, temp_ret_2, 3U, M2C_BITWISE(f32, temp_ret_2), ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
    var_r17 = &lbl_7_data_BD8;
    var_r19 = 0;
    var_r18 = &lbl_7_data_BC4;
    do {
        if ((var_r19 < 4) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) < 9U)) {
            if (var_r19 == 4) {
                fn_800A0FF0(var_r19 + 0x10100020, *var_r18 + 0x40, var_r17[0], (u32) &lbl_7_rodata_1B4, (u32) &lbl_7_rodata_1B8, M2C_FIELD(arg0, f32 *, 0x74), lbl_7_rodata_1B8, lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            } else {
                if (var_r19 == 2) {
                    var_r3 = 3;
                } else {
                    var_r3 = 2;
                    if (var_r19 != 3) {
                        var_r3 = var_r19;
                    }
                }
                fn_800A1160(var_r3 + 0x10100020, *var_r18, *var_r17, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0x74), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
        }
        var_r19 += 1;
        var_r18 += 4;
        var_r17 += 4;
    } while (var_r19 < 5);
    var_r4 = &lbl_7_data_BD8;
    var_r18_2 = arg0 + 4;
    var_r17_2 = 1;
    var_r19_2 = (unsigned int *) ((u8 *)&lbl_7_data_BD8 + 4);
    var_r20 = (unsigned int *) ((u8 *)&lbl_7_data_BC4 + 4);
    do {
        temp_r3 = *(arg0 + (var_r17_2 + 0x26C));
        if ((s8) temp_r3 != 0) {
            var_r3_2 = 0x10020007;
            if ((s8) temp_r3 == 1) {
                var_r3_2 = 0x10020006;
            }
            temp_f2 = M2C_FIELD(var_r18_2, f32 *, 0x94);
            temp_r6 = *var_r20;
            var_r4 = (u32 *) (u32) (u64) fn_800A0FF0(var_r3_2, temp_r6 + 0x46, *var_r19_2 + 8, temp_r6, ((s32)0), lbl_7_rodata_1B4, temp_f2, temp_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        var_r17_2 += 1;
        var_r19_2 += 4;
        var_r20 += 4;
        var_r18_2 += 4;
    } while (var_r17_2 < 4);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    switch (temp_r0) {                              /* switch 1; irregular */
    case 5:                                         /* switch 1 */
        break;
    default:                                        /* switch 1 */
    case 15:                                        /* switch 1 */
        temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x6C);
        switch (temp_r0_2) {                        /* switch 2 */
        default:                                    /* switch 2 */
            if ((s32) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) != 1) {
                fn_800A70F4((s32) &lbl_7_rodata_1B4, (s32) var_r4);
                fn_800A7134((s32) &lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0));
                fn_801F7320((u32) &sp4C, (u32) &lbl_7_rodata_1EC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_800A719C((0x26C - fn_800A6FE8(&sp4C)) - 0x30, 0x13D);
                fn_800A7134((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
                fn_800A8DF0((s32) &lbl_7_rodata_1B4, ((s32)0));
                fn_800A8E6C(0xC2, 0x13D);
                if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
                    fn_800A8DA8(0x18);
                    fn_800A8D94(0, 0);
                } else {
                    fn_800A8DA8(0x25);
                    fn_800A8D94(0, 0);
                }
                temp_ret_3 = fn_800A8E98(M2C_FIELD(lbl_7_bss_10, u32 *, 0x210), (u32) &lbl_7_rodata_204, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
                fn_800A8774(temp_ret_3, 3U, ((s32)0), ((s32)0), M2C_BITWISE(f32, temp_ret_3), ((s32)0));
                var_r4 = (u32 *) (u32) (u64) fn_800A1160(0x10020008U, 0x244U, 0x143U, ((s32)0), ((s32)0), lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
            /* fallthrough */
        case 5:                                     /* switch 2 */
            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) != 4) {
                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) < 4) {
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) < 1) {

                    } else {
                        goto block_44;
                    }
                } else if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) < 9) {
block_44:
                    fn_800A70F4((s32) &lbl_7_rodata_20C, (s32) var_r4);
                    fn_800A7134((s32) &lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0));
                    fn_801F7320((u32) &sp38, (u32) &lbl_7_rodata_1EC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_800A719C((0x26C - fn_800A6FE8(&sp38)) - 0x42, 0x113);
                    fn_800A7134((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
                    fn_800A8DF0((s32) &lbl_7_rodata_1B4, ((s32)0));
                    fn_800A1160(0x10020009U, 0x231U, 0x115U, ((s32)0), ((s32)0), lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_800A70F4((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_800A1160(0x1002000AU, 0x180U, 0x113U, ((s32)0), ((s32)0), lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                }
            }
            /* fallthrough */
        case 4:                                     /* switch 2 */
        case 10:                                    /* switch 2 */
            fn_800A70F4((s32) &lbl_7_rodata_20C, (s32) (u32) (u64) fn_800A1160(0x10020005U, 0x158U, 0xF3U, ((s32)0), ((s32)0), lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            fn_800A719C(0x1F2, 0xF4);
            fn_800A70F4((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            /* fallthrough */
        case 3:                                     /* switch 2 */
            fn_800A8DF0((s32) &lbl_7_rodata_1B4, ((s32)0));
            fn_800A7134((s32) &lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0));
            fn_800A8E6C(0xC2, 0xD3);
            if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
                fn_800A8DA8(0x18);
                fn_800A8D94(0, 0);
            } else {
                fn_800A8DA8(0x25);
                fn_800A8D94(0, 0);
            }
            temp_ret_4 = fn_800A8E98(M2C_FIELD(lbl_7_bss_10, u32 *, 0x210), (u32) &lbl_7_rodata_214, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
            fn_800A8774(temp_ret_4, 3U, ((s32)0), ((s32)0), M2C_BITWISE(f32, temp_ret_4), ((s32)0));
            temp_r17 = M2C_FIELD(arg0, s32 *, 0x250);
            var_r19_3 = 1;
            var_r6 = temp_r17;
            temp_r18 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x10C), s32 *, 8) <= temp_r17;
loop_52:
            var_r6 = (s32) (var_r6 / 10);
            if (var_r6 != 0) {
                var_r19_3 += 1;
                goto loop_52;
            }
            fn_801FFD40((s32) &lbl_7_rodata_278, (s32) &lbl_7_rodata_220, temp_r17 >> 0x1F, var_r6, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_r20_2 = (s32) ((s32)0);
loop_61:
            temp_cr0_eq = var_r19_3 == 0;
            var_r19_3 -= 1;
            if (!temp_cr0_eq) {
                var_r8 = 0xFF;
                if (temp_r18 != 0) {
                    var_r8 = 8;
                }
                var_r7 = 0xFF;
                if (temp_r18 != 0) {
                    var_r7 = 0xE8;
                }
                sp8 = 0x01000714;
                var_r6_2 = 0xFF;
                if (temp_r18 != 0) {
                    var_r6_2 = 0xF8;
                }
                fn_800A1460(0x1002000BU, 0x23C - ((var_r19_3 + 1) * 0x18), 0xCFU, (u32) var_r6_2, (u32) var_r7, (u32) var_r8, 0U, 0U, lbl_7_rodata_228, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, (f32) (((temp_r17 / var_r20_2) % 10) * 0x18), lbl_7_rodata_1BC, lbl_7_rodata_22C, lbl_7_rodata_1B8);
                var_r20_2 = (s32) (var_r20_2 / 10);
                goto loop_61;
            }
            fn_800A1160(0x10020008U, 0x244U, 0xDDU, ((s32)0), ((s32)0), lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            /* fallthrough */
        case 2:                                     /* switch 2 */
            if ((s8) M2C_FIELD(arg0, u8 *, 0xA5) >= 1) {
                fn_800A719C(0x22A, 0xA9);
                fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
            sp8 = 0x01000714;
            fn_800A8DF0((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_800A1460(0x1002000CU, 0x23AU, 0xAEU, 0xFFU, 0U, 0U, 0U, 0U, lbl_7_rodata_228, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, (f32) ((s8) M2C_FIELD(arg0, u8 *, 0xA5) * 0x10), lbl_7_rodata_1BC, lbl_7_rodata_234, lbl_7_rodata_1B8));
            fn_800A7134((s32) &lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0));
            fn_800A8E6C(0xC2, 0xA9);
            if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
                fn_800A8DA8(0x18);
                fn_800A8D94(0, 0);
            } else {
                fn_800A8DA8(0x25);
                fn_800A8D94(0, 0);
            }
            temp_ret_5 = fn_800A8E98(M2C_FIELD(lbl_7_bss_10, u32 *, 0x210), (u32) &lbl_7_rodata_238, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
            fn_800A8DF0((s32) &lbl_7_rodata_20C, (s32) (u32) (u64) fn_800A8774(temp_ret_5, 3U, ((s32)0), ((s32)0), M2C_BITWISE(f32, temp_ret_5), ((s32)0)));
            fn_800A7134((s32) &lbl_7_rodata_1B4, (s32) &lbl_7_rodata_240, ((s32)0), ((s32)0));
            fn_801F7320((u32) &sp60, (u32) &lbl_7_rodata_244, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_800A8E6C(0x18A, 0xAE);
            if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
                fn_800A8DA8(0x18);
                fn_800A8D94(0, 0);
            } else {
                fn_800A8DA8(0x25);
                fn_800A8D94(0, 0);
            }
            temp_ret_6 = fn_800A8E98(M2C_FIELD(lbl_7_bss_10, u32 *, 0x210), (u32) &sp60, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
            fn_800A7134((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_800A8774(temp_ret_6, 3U, ((s32)0), ((s32)0), M2C_BITWISE(f32, temp_ret_6), ((s32)0)), ((s32)0), ((s32)0));
            fn_800A8DF0((s32) &lbl_7_rodata_1B4, ((s32)0));
            /* fallthrough */
        case 1:                                     /* switch 2 */
            fn_800A70F4((s32) &lbl_7_rodata_20C, ((s32)0));
            fn_800A719C(0x18A, 0x8E);
            fn_800A7134((s32) &lbl_7_rodata_1B4, (s32) &lbl_7_rodata_240, ((s32)0), ((s32)0));
            fn_800A6738(M2C_BITWISE(f32, fn_801EFB1C(M2C_FIELD(arg0, f32 *, 0x23C), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_800A70F4((s32) &lbl_7_rodata_1B4, (s32) &lbl_7_rodata_20C);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x244) < 0) {
                fn_800A7134((s32) &lbl_7_rodata_1BC, (s32) &lbl_7_rodata_1B4, ((s32)0), ((s32)0));
            } else {
                fn_800A7134((s32) &lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0));
            }
            fn_801F7320((u32) &sp24, (u32) &lbl_7_rodata_1EC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_800A719C((0x26C - fn_800A6FE8(&sp24)) - 0x30, 0x89);
            fn_800A7134((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
            fn_800A8DF0((s32) &lbl_7_rodata_1B4, ((s32)0));
            fn_800A8E6C(0xC2, 0x89);
            if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
                fn_800A8DA8(0x18);
                fn_800A8D94(0, 0);
            } else {
                fn_800A8DA8(0x25);
                fn_800A8D94(0, 0);
            }
            temp_ret_7 = fn_800A8E98(M2C_FIELD(lbl_7_bss_10, u32 *, 0x210), (u32) &lbl_7_rodata_260, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
            fn_800A8774(temp_ret_7, 3U, ((s32)0), ((s32)0), M2C_BITWISE(f32, temp_ret_7), ((s32)0));
            fn_800A7134((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_800A1160(0x10020008U, 0x244U, 0x8FU, ((s32)0), ((s32)0), lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
            break;
        }
        fn_800A70F4((s32) &lbl_7_rodata_1B4, (s32) &lbl_7_rodata_20C);
        fn_800A7134((s32) &lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0));
        fn_801F7320((u32) &sp10, (u32) &lbl_7_rodata_1EC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_800A719C((0x26C - fn_800A6FE8(&sp10)) - 0x30, 0x69);
        fn_800A7134((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
        fn_800A8DF0((s32) &lbl_7_rodata_1B4, ((s32)0));
        fn_800A8E6C(0xC2, 0x69);
        if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
            fn_800A8DA8(0x18);
            fn_800A8D94(0, 0);
        } else {
            fn_800A8DA8(0x25);
            fn_800A8D94(0, 0);
        }
        /* add `extern f32 fn_800A8E98(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_8 = fn_800A8E98(M2C_FIELD(lbl_7_bss_10, u32 *, 0x210), (u32) &lbl_7_rodata_268, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
        fn_800A8774(temp_ret_8, 3U, ((s32)0), ((s32)0), M2C_BITWISE(f32, temp_ret_8), ((s32)0));
        fn_800A1160(0x10020008U, 0x244U, 0x6FU, ((s32)0), ((s32)0), lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        break;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x268) != 0) {
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x218);
        fn_800A0FF0(0x10020000U, 0xD2U, 0x172U, ((s32)0), ((s32)0), lbl_7_rodata_1B4, temp_f2_2, temp_f2_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x269) != 0) {
        temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x21C);
        fn_800A0FF0((s8) M2C_FIELD(arg0, u8 *, 0xA5) + 0x10020001, 0xFAU, 0x172U, ((s32)0), ((s32)0), lbl_7_rodata_1B4, temp_f2_3, temp_f2_3, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    var_r17_3 = 0;
loop_96:
    temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x26B);
    if (var_r17_3 < (s8) temp_r3_2) {
        if (var_r17_3 < (s32) ((s8) temp_r3_2 - 1)) {
            fn_800A1160(0x10020004U, ((var_r17_3 + 2) * 0x28) + 0xD2, 0x172U, ((s32)0), ((s32)0), lbl_7_rodata_1B4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        } else {
            temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x220);
            fn_800A0FF0(0x10020004U, ((var_r17_3 + 2) * 0x28) + 0xD2, 0x172U, ((s32)0), ((s32)0), lbl_7_rodata_1B4, temp_f2_4, temp_f2_4, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        var_r17_3 += 1;
        goto loop_96;
    }
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0_3 < 0xF) {
        if (temp_r0_3 != 0xA) {

        } else {
            goto block_101;
        }
    } else if (temp_r0_3 < 0x11) {
block_101:
        fn_800A0EEC(0U, 0U, 0x280U, 0x1C0U, ((s32)0), ((s32)0), lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_270, ((s32)0));
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 0xA) {
        fn_800A0170(M2C_FIELD(arg0, u32 *, 0x210), M2C_FIELD(arg0, u32 *, 0x60));
    }
    fn_80177604();
    fn_8018079C(lbl_7_rodata_1BC, lbl_7_rodata_1C0, lbl_7_rodata_1C4, lbl_7_rodata_1BC, lbl_7_rodata_1F4, lbl_7_rodata_1F8);
}
