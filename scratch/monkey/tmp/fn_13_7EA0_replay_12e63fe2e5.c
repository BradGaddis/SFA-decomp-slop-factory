#include "types.h"

extern void fn_13_7070();
extern void fn_13_7154();
__declspec(section ".data") extern M2C_UNK lbl_13_data_140;
__declspec(section ".data") extern const f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern f32 lbl_13_rodata_6A4;
__declspec(section ".data") extern f32 lbl_13_rodata_6BC;
__declspec(section ".data") extern f32 lbl_13_rodata_70C;
__declspec(section ".data") extern f32 lbl_13_rodata_730;
__declspec(section ".data") extern f32 lbl_13_rodata_740;
__declspec(section ".data") extern f32 lbl_13_rodata_744;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_13_7EA0(u8 *arg0) {
    M2C_UNK sp34;
    M2C_UNK sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    M2C_UNK sp8;
    M2C_UNK *var_r5;
    M2C_UNK *var_r6;
    f32 temp_f2;
    f32 temp_f31;
    f32 var_f0;
    f32 var_f30;
    s16 var_r29;
    s32 temp_r0;
    s32 temp_r27;
    s32 temp_r29;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r23_2;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r24_3;
    s32 var_r27_2;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r8;
    u32 *var_r26;
    u32 *var_r7;
    u32 *var_r7_2;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r23;
    u8 temp_r0_2;
    u8 *var_r23_3;
    u8 *var_r23_4;
    u8 *var_r4;
    u8 *var_r27;
    u32 b0;

    var_r26 = M2C_FIELD(arg0, u32 **, 0xC0);
    if ((var_r26 != NULL) && ((u32) *var_r26 == (u32) M2C_FIELD(arg0, u32 *, 0xC4))) {

    } else {
        var_r26 = NULL;
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x180);
    if (temp_f2 > lbl_13_rodata_6A0) {
        M2C_FIELD(arg0, f32 *, 0x180) = (f32) (temp_f2 - lbl_80385B08);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x180) == lbl_13_rodata_6A0) {
            var_r27 = arg0;
            var_r29 = 0;
            do {
                temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
                temp_r3 = temp_ret;
                if (temp_r3 != 0) {
                    fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), ((s32)0));
                    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_13_7154);
                    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_13_7070);
                    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
                    M2C_FIELD(temp_r3, s16 *, 0x168) = 1;
                    M2C_FIELD(temp_r3, s16 *, 0x16A) = var_r29;
                    M2C_FIELD(temp_r3, s16 *, 0xF6) = 0x7E;
                    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
                    M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) M2C_FIELD(&lbl_13_data_140, f32 *, 0x50);
                    M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) M2C_FIELD(&lbl_13_data_140, f32 *, 0x54);
                    fn_8001F4C0((void *) temp_r3, (s32) (u16) *((u8 *)&lbl_13_data_140 + 0x20 + ((M2C_FIELD(temp_r3, s16 *, 0x168) * 0xC) + 8)));
                    M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
                    M2C_FIELD(temp_r3, void **, 0x100) = arg0;
                    if (arg0 != NULL) {
                        M2C_FIELD(temp_r3, s32 *, 0x104) = (s32) M2C_FIELD(arg0, s32 *, 0);
                    }
                    var_r23 = temp_r3;
                    var_r24 = 0;
                    M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(arg0, f32 *, 0x70);
                    M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(arg0, f32 *, 0x74);
                    M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(arg0, f32 *, 0x78);
                    do {
                        var_r24 += 1;
                        M2C_FIELD(var_r23, s16 *, 0x178) = (s16) (fn_800203E4(0x14) + 0x1AE);
                        var_r23 += 2;
                    } while (var_r24 < 3);
                    fn_800D335C((u32) &sp8, temp_r3 + 0x18C, temp_r3, 0x25CU, 0U, 0U, 0U, 1U, lbl_13_rodata_6BC);
                    sp10 = M2C_FIELD(temp_r3, s32 *, 0x18C);
                    sp14 = M2C_FIELD(temp_r3, s32 *, 0x190);
                    fn_800D2EF8(&sp10, temp_r3 + 0x40);
                    sp18 = M2C_FIELD(temp_r3, s32 *, 0x18C);
                    sp1C = M2C_FIELD(temp_r3, s32 *, 0x190);
                    fn_800D18C8((s32) &sp18, 0x1633, 0);
                    sp20 = M2C_FIELD(temp_r3, s32 *, 0x18C);
                    sp24 = M2C_FIELD(temp_r3, s32 *, 0x190);
                    fn_800D1780((u32) &sp20, 0xFFU, 0xFFU, 0xFFU, 0x80U, -1U);
                }
                M2C_FIELD(var_r27, u32 *, 0x184) = temp_r3;
                if (temp_r3 != 0) {
                    M2C_FIELD(var_r27, s32 *, 0x188) = (s32) M2C_FIELD(temp_r3, s32 *, 0);
                }
                var_r29 += 1;
                var_r27 += 8;
            } while (var_r29 < 6);
            M2C_FIELD(arg0, s16 *, 0x178) = 2;
            goto block_18;
        }
    } else {
block_18:
        if ((var_r26 == NULL) || ((u16) M2C_FIELD(arg0, u16 *, 8) == 0)) {
            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            return;
        }
        M2C_FIELD(arg0, f32 *, 0x17C) = (f32) (M2C_FIELD(arg0, f32 *, 0x17C) - lbl_80385B08);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
        switch (temp_r0) {                          /* irregular */
        case 0:
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x17C) == lbl_13_rodata_6A0) {
                var_r4 = arg0;
                var_r5 = &sp34;
                var_r6 = &sp28;
                var_r27_2 = 0;
                var_r8 = 0;
                var_ctr = 3;
                do {
                    var_r7 = M2C_FIELD(var_r4, u32 **, 0x184);
                    if ((var_r7 != NULL) && ((u32) *var_r7 == (u32) M2C_FIELD(var_r4, u32 *, 0x188))) {

                    } else {
                        var_r7 = NULL;
                    }
                    M2C_FIELD(var_r5, s8 *, 0) = 0;
                    M2C_FIELD(var_r6, s8 *, 0) = 0;
                    if (var_r7 != NULL) {
                        M2C_FIELD(var_r6, s8 *, 0) = 1;
                        if ((s32) M2C_FIELD(var_r7, u8 *, 0x19D) == 1) {
                            M2C_FIELD(var_r5, s8 *, 0) = 1;
                            var_r27_2 += 1;
                            *(arg0 + (var_r8 + 0x168)) = 1;
                        }
                    }
                    var_r7_2 = M2C_FIELD(var_r4, u32 **, 0x18C);
                    if ((var_r7_2 != NULL) && ((u32) *var_r7_2 == (u32) M2C_FIELD(var_r4, u32 *, 0x190))) {

                    } else {
                        var_r7_2 = NULL;
                    }
                    M2C_FIELD(var_r5, s8 *, 1) = 0;
                    M2C_FIELD(var_r6, s8 *, 1) = 0;
                    if (var_r7_2 != NULL) {
                        M2C_FIELD(var_r6, s8 *, 1) = 1;
                        if ((s32) M2C_FIELD(var_r7_2, u8 *, 0x19D) == 1) {
                            M2C_FIELD(var_r5, s8 *, 1) = 1;
                            var_r27_2 += 1;
                            *(arg0 + (var_r8 + 0x169)) = 1;
                        }
                    }
                    var_r4 += 0x10;
                    var_r5 += 2;
                    var_r6 += 2;
                    var_r8 += 2;
                    var_ctr -= 1;
                } while (var_ctr);
                var_r23_2 = 0;
                do {
                    temp_r29 = fn_800203E4(8);
                    temp_r3_2 = fn_800203E4(8);
                    if (((s8) *(&sp34 + temp_r29) == 0) && ((s8) *(&sp34 + temp_r3_2) == 0)) {
                        temp_r4 = temp_r29 + 0x16E;
                        temp_r3_3 = temp_r3_2 + 0x16E;
                        *(arg0 + temp_r4) = *(temp_r3_3 + arg0);
                        *(arg0 + temp_r3_3) = (s8) *(arg0 + temp_r4);
                    }
                    var_r23_2 += 1;
                } while (var_r23_2 < 0x14);
                if ((var_r27_2 <= 0) && (M2C_FIELD(arg0, s16 *, 0x1B6) > 0)) {
                    M2C_FIELD(arg0, s16 *, 0x178) = (s16) (M2C_FIELD(arg0, s16 *, 0x178) - 1);
                    if (M2C_FIELD(arg0, s16 *, 0x178) <= 0) {
                        /* add `extern f32 fn_800203E4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        var_r3 = fn_800203E4(5);
                        var_ctr_2 = 2;
loop_52:
                        if (((s8) *(&sp28 + var_r3) == 0) || (var_r27_2 += 1, *(arg0 + (var_r3 + 0x168)) = 2, ((var_r27_2 < (s16) M2C_FIELD(arg0, s16 *, 0x1B6)) != 0))) {
                            var_r3_2 = var_r3 + 1;
                            if (var_r3_2 >= 6) {
                                var_r3_2 = 0;
                            }
                            if (((s8) *(&sp28 + var_r3_2) == 0) || (var_r27_2 += 1, *(arg0 + (var_r3_2 + 0x168)) = 2, ((var_r27_2 < (s16) M2C_FIELD(arg0, s16 *, 0x1B6)) != 0))) {
                                var_r3_3 = var_r3_2 + 1;
                                if (var_r3_3 >= 6) {
                                    var_r3_3 = 0;
                                }
                                if (((s8) *(&sp28 + var_r3_3) == 0) || (var_r27_2 += 1, *(arg0 + (var_r3_3 + 0x168)) = 2, ((var_r27_2 < (s16) M2C_FIELD(arg0, s16 *, 0x1B6)) != 0))) {
                                    var_r3 = var_r3_3 + 1;
                                    if (var_r3 >= 6) {
                                        var_r3 = 0;
                                    }
                                    var_ctr_2 -= 1;
                                    if (var_ctr_2) {
                                        goto loop_52;
                                    }
                                }
                            }
                        }
                        M2C_FIELD(arg0, s16 *, 0x178) = 1;
                    }
                }
                var_r23_3 = arg0;
                temp_f31 = lbl_13_rodata_70C;
                var_r24_2 = 0;
                do {
                    temp_r0_2 = *(arg0 + (var_r24_2 + 0x16E));
                    if ((s8) temp_r0_2 == 8) {
                        var_f30 = lbl_13_rodata_6A0;
                        var_f0 = var_f30;
                    } else {
                        temp_r27 = (s8) temp_r0_2 << 0xD;
                        var_f30 = lbl_13_rodata_740 * fn_8015EFD0(temp_r27);
                        var_f0 = lbl_13_rodata_744 * fn_8015F068(temp_r27);
                    }
                    M2C_FIELD(var_r23_3, f32 *, 0xD0) = var_f30;
                    var_r24_2 += 1;
                    M2C_FIELD(var_r23_3, f32 *, 0xD4) = var_f0;
                    M2C_FIELD(var_r23_3, f32 *, 0xD8) = temp_f31;
                    var_r23_3 += 0xC;
                } while (var_r24_2 < 6);
                M2C_FIELD(arg0, f32 *, 0x17C) = (f32) ((lbl_13_rodata_730 * (f32) fn_800203E4(0x32)) + lbl_13_rodata_6A4);
            }
            if ((s8) M2C_FIELD(var_r26, u8 *, 0x223) != 0) {
                M2C_FIELD(arg0, s32 *, 0x34) = 1;
            }
block_77:
            fn_8015D214((s32) (arg0 + 0x40));
            var_r24_3 = 0;
            var_r23_4 = arg0;
            do {
                fn_8015EA1C(var_r23_4 + 0x120, var_r23_4 + 0xD0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_r24_3 += 1;
                var_r23_4 += 0xC;
            } while (var_r24_3 < 6);
            return;
        case 1:
            M2C_FIELD(arg0, f32 *, 0x17C) = (f32) lbl_13_rodata_6BC;
            M2C_FIELD(arg0, s8 *, 0x168) = 1;
            M2C_FIELD(arg0, f32 *, 0xD0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0xD4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0xD8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            M2C_FIELD(arg0, s8 *, 0x169) = 1;
            M2C_FIELD(arg0, f32 *, 0xDC) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            M2C_FIELD(arg0, s8 *, 0x16A) = 1;
            M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0xF0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            M2C_FIELD(arg0, s8 *, 0x16B) = 1;
            M2C_FIELD(arg0, f32 *, 0xF4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0xF8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0xFC) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            M2C_FIELD(arg0, s8 *, 0x16C) = 1;
            M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x108) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            M2C_FIELD(arg0, s8 *, 0x16D) = 1;
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
            /* fallthrough */
        default:
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x17C) == lbl_13_rodata_6A0) {
                fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
            goto block_77;
        }
    }
}
