#include "types.h"

typedef struct S_fn_7_4F30_0 {
    f64 f_000;
    u8 f_008;
    u8 pad_009[0x7];
    s32 f_010;
    u8 pad_014[0x9];
    u8 f_01D;
    u8 pad_01E[0x16];
    s32 f_034;
    u8 pad_038[0x28];
    s32 f_060;
    u8 pad_064[0x8];
    s32 f_06C;
    u8 pad_070[0x4];
    f32 f_074;
    u8 pad_078[0x2D];
    u8 f_0A5;
    u8 pad_0A6[0x6];
    s32 f_0AC;
    u8 pad_0B0[0x5C];
    u8 * f_10C;
    u8 pad_110[0x100];
    s32 f_210;
    u8 pad_214[0x4];
    f32 f_218;
    f32 f_21C;
    f32 f_220;
    u8 pad_224[0x10];
    s32 f_234;
    u8 pad_238[0x4];
    f32 f_23C;
    u8 pad_240[0x4];
    s32 f_244;
    u8 pad_248[0x8];
    s32 f_250;
    u8 pad_254[0x8];
    s32 f_25C;
    u8 pad_260[0x4];
    s32 f_264;
    u8 f_268;
    u8 f_269;
    u8 pad_26A[0x1];
    u8 f_26B;
    u8 pad_26C[0x60];
    u8 * f_2CC;
    u8 _pad8[0x8];
} S_fn_7_4F30_0;
extern f32 fn_801FFD40();
extern s32 fn_800A6FE8();
extern s32 fn_800A8E98();
extern void fn_800A0FF0();
extern void fn_800A1160();
extern void fn_800A70F4();
extern void fn_800A7134();
extern void fn_800A719C();
extern void fn_800A8D94();
extern void fn_800A8DA8();
extern void fn_800A8DF0();
extern void fn_800A8E6C();
extern void fn_8017703C();
extern void fn_801775E4();
extern void fn_80177604();
extern void fn_801803D0();
extern void fn_801F7320();
extern const f32 lbl_7_rodata_1B4;
extern const f32 lbl_7_rodata_1BC;
extern const f32 lbl_7_rodata_1C0;
extern const f32 lbl_7_rodata_1C4;
extern const f32 lbl_7_rodata_1C8;
extern const f32 lbl_7_rodata_1CC;
extern const f32 lbl_7_rodata_1D0;
extern const f32 lbl_7_rodata_1F4;
extern const f32 lbl_7_rodata_1F8;
extern const f32 lbl_7_rodata_20C;
extern const f32 lbl_7_rodata_240;
extern const f32 lbl_7_rodata_270;
extern const f64 lbl_7_rodata_220;
extern u8 jumptable_7_data_C3C[];
extern u8 lbl_7_bss_10[];
extern u8 lbl_7_data_BC4[];
extern u8 lbl_7_data_BD8[];
extern u8 lbl_7_rodata_1B8[];
extern u8 lbl_7_rodata_1D4[];
extern u8 lbl_7_rodata_1EC[];
extern u8 lbl_7_rodata_1FC[];
extern u8 lbl_7_rodata_204[];
extern u8 lbl_7_rodata_210[];
extern u8 lbl_7_rodata_214[];
extern u8 lbl_7_rodata_228[];
extern u8 lbl_7_rodata_22C[];
extern u8 lbl_7_rodata_230[];
extern u8 lbl_7_rodata_234[];
extern u8 lbl_7_rodata_238[];
extern u8 lbl_7_rodata_244[];
extern u8 lbl_7_rodata_250[];
extern u8 lbl_7_rodata_260[];
extern u8 lbl_7_rodata_268[];
extern u8 lbl_7_rodata_278[];
extern u8 lbl_802995E0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D0C[];

s32 fn_7_4F30(S_fn_7_4F30_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    u8 sp60;
    u8 sp4C;
    u8 sp38;
    u8 sp24;
    u8 sp10;
    s32 sp8;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    s32 temp_cr0_eq;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r17;
    s32 temp_r18;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 temp_ret_3;
    s32 temp_ret_4;
    s32 temp_ret_5;
    s32 temp_ret_6;
    s32 temp_ret_7;
    s32 temp_ret_8;
    s32 var_r17_2;
    s32 var_r17_3;
    s32 var_r19;
    s32 var_r19_3;
    s32 var_r20_2;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r6;
    s8 var_r3_3;
    u8 *var_r17;
    u8 *var_r18;
    u8 *var_r19_2;
    u8 *var_r20;
    u8 temp_r3_2;
    u8 var_r6_2;
    u8 var_r7;
    u8 var_r8;
    void *temp_r3;
    u8 *var_r18_2;

    f32 __m2c_bw1;
    temp_r3 = (void *)(M2C_FIELD(arg0->f_2CC, s32 *, 0x10) + (arg0->f_0AC * 0x10));
    var_r18 = lbl_7_data_BC4;
    M2C_FIELD(temp_r3, s8 *, 8) = 1;
    fn_801775E4((s32) temp_r3, 1);
    fn_8017703C(lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1C0, lbl_7_rodata_1C4, lbl_7_rodata_1BC, lbl_7_rodata_1B4);
    fn_801803D0(0x1555, lbl_7_rodata_1C8, lbl_7_rodata_1CC, lbl_7_rodata_1D0);
    fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, arg0->f_074);
    fn_800A8E6C(0, 0xA);
    if ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6) != 1) {
        fn_800A8DA8(0x18);
        fn_800A8D94();
    } else {
        fn_800A8DA8(0x25);
        fn_800A8D94(0U, 0U);
    }
    temp_ret = fn_800A8E98(M2C_FIELD(*lbl_7_bss_10, s32 *, 0x210), (s32) lbl_7_rodata_1D4, (s32) ((u32) ((1 - M2C_FIELD(lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU), (s32) *lbl_7_bss_10);
    fn_800A8278(0x280U, temp_ret, 3U, (*( f32 *)(void *)&(temp_ret)));
    fn_800A8DF0(lbl_7_rodata_1B4, lbl_7_rodata_1B4);
    fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, arg0->f_074);
    fn_801F7320(&sp60, (s8 *) lbl_7_rodata_1FC, M2C_FIELD(lbl_802A2B60, u8 *, 0x140) + 1);
    fn_800A8E6C(0xC2, 0x36);
    if ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6) != 1) {
        fn_800A8DA8(0x18);
        fn_800A8D94(0U, 0U);
    } else {
        fn_800A8DA8(0x25);
        fn_800A8D94(0U, 0U);
    }
    /* add `extern f32 fn_800A8E98(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_800A8E98(M2C_FIELD(*lbl_7_bss_10, s32 *, 0x210), (s32) &sp60, (s32) ((u32) ((1 - M2C_FIELD(lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU), (s32) *lbl_7_bss_10);
    fn_800A8278(0x1AAU, temp_ret_2, 3U, (*( f32 *)(void *)&(temp_ret_2)));
    fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
    var_r17 = lbl_7_data_BD8;
    var_r19 = 0;
    do {
        if ((var_r19 < 4) || ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x140) < 9U)) {
            if (var_r19 == 4) {
                fn_800A0FF0(var_r19 + 0x10100020, *var_r18 + 0x40, *var_r17, arg0->f_074, *lbl_7_rodata_1B8, lbl_7_rodata_1B4);
            } else {
                if (var_r19 == 2) {
                    var_r3 = 3;
                } else {
                    var_r3 = 2;
                    if (var_r19 != 3) {
                        var_r3 = var_r19;
                    }
                }
                fn_800A1160(var_r3 + 0x10100020, *var_r18, *var_r17, arg0->f_074);
            }
        }
        var_r19 += 1;
        var_r18 += 4;
        var_r17 += 4;
    } while (var_r19 < 5);
    var_r18_2 = (unsigned char *)(arg0 + 4);
    var_r17_2 = 1;
    var_r19_2 = lbl_7_data_BD8 + 4;
    var_r20 = lbl_7_data_BC4 + 4;
    do {
        temp_r3_2 = arg0->pad_26C[var_r17_2];
        if ((s8) temp_r3_2 != 0) {
            var_r3_2 = 0x10020007;
            if ((s8) temp_r3_2 == 1) {
                var_r3_2 = 0x10020006;
            }
            temp_f2 = M2C_FIELD(var_r18_2, f32 *, 0x94);
            fn_800A0FF0(var_r3_2, *var_r20 + 0x46, *var_r19_2 + 8, lbl_7_rodata_1B4, temp_f2, temp_f2);
        }
        var_r17_2 += 1;
        var_r19_2 += 4;
        var_r20 += 4;
        var_r18_2 += 4;
    } while (var_r17_2 < 4);
    temp_r0 = arg0->f_034;
    switch (temp_r0) {                              /* switch 1; irregular */
    case 5:                                         /* switch 1 */
        break;
    case 0:
    default:                                        /* switch 1 */
    case 15:                                        /* switch 1 */
        temp_r0_2 = arg0->f_06C;
        switch (temp_r0_2) {                        /* switch 2 */
        case 0:
    default:                                    /* switch 2 */
            if ((s32) M2C_FIELD(lbl_802995E0, u8 *, 0x1D) != 1) {
                fn_800A70F4(lbl_7_rodata_1B4, lbl_7_rodata_1B4);
                fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
                fn_801F7320(&sp4C, (s8 *) lbl_7_rodata_1EC, arg0->f_25C);
                fn_800A719C((0x26C - fn_800A6FE8((s8 *) &sp4C)) - 0x30, 0x13D);
                fn_800A6738();
                fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
                fn_800A8DF0(lbl_7_rodata_1B4, lbl_7_rodata_1B4);
                fn_800A8E6C(0xC2, 0x13D);
                if ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6) != 1) {
                    fn_800A8DA8(0x18);
                    fn_800A8D94(0U, 0U);
                } else {
                    fn_800A8DA8(0x25);
                    fn_800A8D94(0U, 0U);
                }
                temp_ret_3 = fn_800A8E98(M2C_FIELD(*lbl_7_bss_10, s32 *, 0x210), (s32) lbl_7_rodata_204, (s32) ((u32) ((1 - M2C_FIELD(lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU), (s32) *lbl_7_bss_10);
                fn_800A8774(temp_ret_3, 3U, (*( f32 *)(void *)&(temp_ret_3)));
                fn_800A1160(0x10020008U, 0x244, 0x143, lbl_7_rodata_1B4);
            }
            /* fallthrough */
        case 5:                                     /* switch 2 */
            if ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x140) != 4) {
                if ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x140) < 4) {
                    if ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x140) < 1) {

                    } else {
                        goto block_44;
                    }
                } else if ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x140) < 9) {
block_44:
                    fn_800A70F4(lbl_7_rodata_20C, lbl_7_rodata_20C);
                    fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
                    fn_801F7320(&sp38, (s8 *) lbl_7_rodata_1EC, arg0->f_264);
                    fn_800A719C((0x26C - fn_800A6FE8((s8 *) &sp38)) - 0x42, 0x113);
                    fn_800A6738();
                    fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
                    fn_800A8DF0(lbl_7_rodata_1B4, lbl_7_rodata_1B4);
                    fn_800A1160(0x10020009U, 0x231, 0x115, lbl_7_rodata_1B4);
                    fn_800A1160(0x1002000AU, 0x180, 0x113, lbl_7_rodata_1B4);
                    fn_800A70F4(lbl_7_rodata_1B4, lbl_7_rodata_1B4);
                }
            }
            /* fallthrough */
        case 4:                                     /* switch 2 */
        case 10:                                    /* switch 2 */
            fn_800A1160(0x10020005U, 0x158, 0xF3, lbl_7_rodata_1B4);
            fn_800A70F4(lbl_7_rodata_20C, lbl_7_rodata_20C);
            fn_800A719C(0x1F2, 0xF4);
            fn_800A6738();
            fn_800A70F4(lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            /* fallthrough */
        case 3:                                     /* switch 2 */
            fn_800A8DF0(lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            fn_800A8E6C(0xC2, 0xD3);
            if ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6) != 1) {
                fn_800A8DA8(0x18);
                fn_800A8D94(0U, 0U);
            } else {
                fn_800A8DA8(0x25);
                fn_800A8D94(0U, 0U);
            }
            temp_ret_4 = fn_800A8E98(M2C_FIELD(*lbl_7_bss_10, s32 *, 0x210), (s32) lbl_7_rodata_214, (s32) ((u32) ((1 - M2C_FIELD(lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU), (s32) *lbl_7_bss_10);
            fn_800A8774(temp_ret_4, 3U, (*( f32 *)(void *)&(temp_ret_4)));
            temp_r17 = arg0->f_250;
            var_r19_3 = 1;
            var_r6 = temp_r17;
            temp_r18 = M2C_FIELD(arg0->f_10C, s32 *, 8) <= temp_r17;
loop_52:
            var_r6 = (s32) (var_r6 / 10);
            if (var_r6 != 0) {
                var_r19_3 += 1;
                goto loop_52;
            }
            var_r20_2 = (s32) fn_801FFD40((u32) lbl_7_rodata_278, (u32) &lbl_7_rodata_220, (f32) lbl_7_rodata_220, (f32) (f64) (var_r19_3 - 1));
loop_61:
            temp_cr0_eq = var_r19_3 == 0;
            var_r19_3 -= 1;
            if (temp_cr0_eq == 0) {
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
                fn_800A1460(0x1002000BU, 0x23C - ((var_r19_3 + 1) * 0x18), 0xCFU, (u32) var_r6_2, (u32) var_r7, (u32) var_r8, 0U, 0U, *lbl_7_rodata_228, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, (f32) (((temp_r17 / var_r20_2) % 10) * 0x18), lbl_7_rodata_1BC, *lbl_7_rodata_22C, *lbl_7_rodata_1B8);
                var_r20_2 = (s32) (var_r20_2 / 10);
                goto loop_61;
            }
            fn_800A1160(0x10020008U, 0x244, 0xDD, lbl_7_rodata_1B4);
            /* fallthrough */
        case 2:                                     /* switch 2 */
            if ((s8) arg0->f_0A5 >= 1) {
                fn_800A719C(0x22A, 0xA9);
                fn_800A6738();
            }
            sp8 = 0x01000714;
            fn_800A1460(0x1002000CU, 0x23AU, 0xAEU, 0xFFU, 0U, 0U, 0U, 0U, *lbl_7_rodata_228, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, (f32) ((s8) arg0->f_0A5 * 0x10), lbl_7_rodata_1BC, *lbl_7_rodata_234, *lbl_7_rodata_1B8);
            fn_800A8DF0(lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            fn_800A8E6C(0xC2, 0xA9);
            if ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6) != 1) {
                fn_800A8DA8(0x18);
                fn_800A8D94(0U, 0U);
            } else {
                fn_800A8DA8(0x25);
                fn_800A8D94(0U, 0U);
            }
            temp_ret_5 = fn_800A8E98(M2C_FIELD(*lbl_7_bss_10, s32 *, 0x210), (s32) lbl_7_rodata_238, (s32) ((u32) ((1 - M2C_FIELD(lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU), (s32) *lbl_7_bss_10);
            fn_800A8774(temp_ret_5, 3U, (*( f32 *)(void *)&(temp_ret_5)));
            fn_800A8DF0(lbl_7_rodata_20C, lbl_7_rodata_20C);
            fn_800A7134(lbl_7_rodata_240, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            fn_801F7320(&sp60, (s8 *) lbl_7_rodata_244, (s8) arg0->f_0A5 + 1);
            fn_800A8E6C(0x18A, 0xAE);
            if ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6) != 1) {
                fn_800A8DA8(0x18);
                fn_800A8D94(0U, 0U);
            } else {
                fn_800A8DA8(0x25);
                fn_800A8D94(0U, 0U);
            }
            temp_ret_6 = fn_800A8E98(M2C_FIELD(*lbl_7_bss_10, s32 *, 0x210), (s32) &sp60, (s32) ((u32) ((1 - M2C_FIELD(lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU), (s32) *lbl_7_bss_10);
            fn_800A8774(temp_ret_6, 3U, (*( f32 *)(void *)&(temp_ret_6)));
            fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            fn_800A8DF0(lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            /* fallthrough */
        case 1:                                     /* switch 2 */
            fn_800A70F4(lbl_7_rodata_20C, lbl_7_rodata_20C);
            fn_800A719C(0x18A, 0x8E);
            fn_800A7134(lbl_7_rodata_240, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            __m2c_bw1 = (fn_801EFB1C(arg0->f_23C));
            fn_800A6738((*( f32 *)(void *)&__m2c_bw1));
            fn_800A70F4(lbl_7_rodata_20C, lbl_7_rodata_1B4);
            if ((s32) arg0->f_244 < 0) {
                fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1B4);
            } else {
                fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            }
            fn_801F7320(&sp24, (s8 *) lbl_7_rodata_1EC, arg0->f_244);
            fn_800A719C((0x26C - fn_800A6FE8((s8 *) &sp24)) - 0x30, 0x89);
            fn_800A6738();
            fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            fn_800A8DF0(lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            fn_800A8E6C(0xC2, 0x89);
            if ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6) != 1) {
                fn_800A8DA8(0x18);
                fn_800A8D94(0U, 0U);
            } else {
                fn_800A8DA8(0x25);
                fn_800A8D94(0U, 0U);
            }
            temp_ret_7 = fn_800A8E98(M2C_FIELD(*lbl_7_bss_10, s32 *, 0x210), (s32) lbl_7_rodata_260, (s32) ((u32) ((1 - M2C_FIELD(lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU), (s32) *lbl_7_bss_10);
            fn_800A8774(temp_ret_7, 3U, (*( f32 *)(void *)&(temp_ret_7)));
            fn_800A1160(0x10020008U, 0x244, 0x8F, lbl_7_rodata_1B4);
            fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
            break;
        }
        fn_800A70F4(lbl_7_rodata_20C, lbl_7_rodata_1B4);
        fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
        fn_801F7320(&sp10, (s8 *) lbl_7_rodata_1EC, arg0->f_234);
        fn_800A719C((0x26C - fn_800A6FE8((s8 *) &sp10)) - 0x30, 0x69);
        fn_800A6738();
        fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4);
        fn_800A8DF0(lbl_7_rodata_1B4, lbl_7_rodata_1B4);
        fn_800A8E6C(0xC2, 0x69);
        if ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6) != 1) {
            fn_800A8DA8(0x18);
            fn_800A8D94(0U, 0U);
        } else {
            fn_800A8DA8(0x25);
            fn_800A8D94(0U, 0U);
        }
        temp_ret_8 = fn_800A8E98(M2C_FIELD(*lbl_7_bss_10, s32 *, 0x210), (s32) lbl_7_rodata_268, (s32) ((u32) ((1 - M2C_FIELD(lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU), (s32) *lbl_7_bss_10);
        fn_800A8774(temp_ret_8, 3U, (*( f32 *)(void *)&(temp_ret_8)));
        fn_800A1160(0x10020008U, 0x244, 0x6F, lbl_7_rodata_1B4);
        break;
    }
    if ((s8) arg0->f_268 != 0) {
        temp_f2_2 = arg0->f_218;
        fn_800A0FF0(0x10020000, 0xD2, 0x172, lbl_7_rodata_1B4, temp_f2_2, temp_f2_2);
    }
    if ((s8) arg0->f_269 != 0) {
        temp_f2_3 = arg0->f_21C;
        fn_800A0FF0((s8) arg0->f_0A5 + 0x10020001, 0xFA, 0x172, lbl_7_rodata_1B4, temp_f2_3, temp_f2_3);
    }
    var_r17_3 = 0;
loop_96:
    var_r3_3 = (s8) arg0->f_26B;
    if (var_r17_3 < var_r3_3) {
        if (var_r17_3 < (s32) (var_r3_3 - 1)) {
            fn_800A1160(0x10020004U, ((var_r17_3 + 2) * 0x28) + 0xD2, 0x172, lbl_7_rodata_1B4);
        } else {
            temp_f2_4 = arg0->f_220;
            fn_800A0FF0(0x10020004, ((var_r17_3 + 2) * 0x28) + 0xD2, 0x172, lbl_7_rodata_1B4, temp_f2_4, temp_f2_4);
        }
        var_r17_3 += 1;
        goto loop_96;
    }
    temp_r0_3 = arg0->f_034;
    if (temp_r0_3 < 0xF) {
        if (temp_r0_3 != 0xA) {

        } else {
            goto block_101;
        }
    } else if (temp_r0_3 < 0x11) {
block_101:
        var_r3_3 = fn_800A0EEC(0U, 0U, 0x280U, 0x1C0U, lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_270);
    }
    if ((s32) arg0->f_034 == 0xA) {
        var_r3_3 = fn_800A0170((u32) arg0->f_210, (u32) arg0->f_060);
    }
    fn_80177604((s32) var_r3_3);
    return fn_8018079C(lbl_7_rodata_1BC, lbl_7_rodata_1C0, lbl_7_rodata_1C4, lbl_7_rodata_1BC, lbl_7_rodata_1F4, lbl_7_rodata_1F8);
}
