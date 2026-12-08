#include "types.h"

M2C_UNK fn_4_1354(u8 *);                          /* extern */
M2C_UNK fn_4_14C0(s32);                             /* extern */
s32 fn_4_16C();                       /* extern */
M2C_UNK fn_4_18E4(s32, s32, M2C_UNK);               /* extern */
M2C_UNK fn_4_1C54();                                /* extern */
M2C_UNK fn_80079580();                              /* extern */
M2C_UNK memset(s32 (*)[], M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_4_bss_0;
__declspec(section ".data") extern u8 lbl_4_data_0;
__declspec(section ".data") extern f32 lbl_4_rodata_74;
__declspec(section ".data") extern f64 lbl_4_rodata_80;
__declspec(section ".data") extern const f32 lbl_4_rodata_88;
__declspec(section ".data") extern const f32 lbl_4_rodata_8C;
__declspec(section ".data") extern f32 lbl_4_rodata_90;
__declspec(section ".data") extern const f32 lbl_4_rodata_94;
__declspec(section ".data") extern f32 lbl_4_rodata_98;
__declspec(section ".data") extern const f32 lbl_4_rodata_9C;
__declspec(section ".data") extern f32 lbl_4_rodata_A0;
__declspec(section ".data") extern f32 lbl_4_rodata_A4;
__declspec(section ".data") extern f32 lbl_4_rodata_A8;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2E54;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

void fn_4_A20(u8 *arg0) {
    volatile u32 sp18[4];
    volatile M2C_UNK *var_bss;
    volatile s32 sp8[4];
    volatile u8 *var_r8;
    M2C_UNK var_r31;
    u8 var_bit_flags;
    f32 *w_r98;
    f32 *w_r88;
    volatile u32 *w_b60;
    u8 var_bit_thresh;
    u8 var_bit_idx;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f1;
    f32 var_f3;
    volatile s32 *var_r7;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r12;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 var_ctr;
    s32 var_r12;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r7_2;
    u32 var_r30;
    s32 temp_r0_4;
    s32 temp_r0_5;
    volatile u8 *temp_r3_2;
    volatile u8 *temp_r4;
    volatile u8 *temp_r4_2;
    volatile u8 *temp_r8;
    var_bss = &lbl_4_bss_0;

    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14C) != 0) {
        fn_8001D398(7);
        return;
    }
    if ((u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) == 0) {
        M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) = (s32) (M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) + 1);
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        if (((u32) M2C_FIELD(var_bss, u32 *, 0x268) != 0U) && (fn_8001AF34() <= 0)) {
            temp_r3 = fn_80059138(0x1000U);
            if (temp_r3 > 0) {
                fn_4_14C0(temp_r3 - 1);
            }
        }
        if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
            temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
            switch (temp_r0) {                      /* switch 1; irregular */
            case 0:                                 /* switch 1 */
                fn_8001D398(4);
                fn_4_1354(arg0);
                fn_8003E878(0xF);
                fn_8003E828(0U);
                var_f1 = lbl_4_rodata_88;
                temp_r0_4 = M2C_FIELD(&lbl_802A2E54, u8 *, 8);
                temp_f0 = M2C_FIELD(&lbl_802A2E54, f32 *, 0xC);
                M2C_FIELD(var_bss, u8 *, 0x264) = (u8) temp_r0_4;
                M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = var_f1;
                M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = temp_f0;
                M2C_FIELD(var_bss, s8 *, 0x265) = 0;
                if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 7) {
                    var_f1 = (f32) lbl_4_rodata_80;
                    M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) lbl_4_data_0;
                }
                M2C_FIELD(&lbl_802A2B60, s8 *, 0x168) = 0;
                fn_4_16C(&lbl_802A2B60, (f64) var_f1);
                M2C_FIELD(arg0, s32 *, 0x34) = 1;
                M2C_FIELD(arg0, s32 *, 0x38) = 0;
                return;
            case 1:                                 /* switch 1 */
                temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x38);
                switch (temp_r0_2) {                /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    fn_80043BBC((u8 *)4, (s32) arg0);
                    temp_r3_2 = (u8 *)(fn_8003E944(4));
                    if (temp_r3_2 != 0) {
                        M2C_FIELD(temp_r3_2, f32 *, 0x6C) = (f32) lbl_4_rodata_88;
                        M2C_FIELD(temp_r3_2, f32 *, 0x70) = (f32) lbl_4_rodata_8C;
                        M2C_FIELD(temp_r3_2, f32 *, 0x74) = (f32) lbl_4_rodata_90;
                        M2C_FIELD(temp_r3_2, f32 *, 0x78) = (f32) lbl_4_rodata_94;
                    }
                    fn_8003E878(0x1F);
                    fn_8003E828(0U);
                    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                    return;
                case 1:                             /* switch 2 */
                    if (fn_800446B0() != 0U) {
                        fn_8003E878(0x10);
                        fn_8003E828(0x10U);
                        return;
                    }
                    M2C_FIELD(arg0, u32 *, 0x44) = fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), -1U, 0U, 1U, lbl_4_rodata_98);
                    M2C_FIELD(arg0, s32 *, 0x34) = 2;
                    M2C_FIELD(arg0, s32 *, 0x38) = 0;
                    return;
                }
                break;
            case 2:                                 /* switch 1 */
                temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x38);
                switch (temp_r0_3) {                /* switch 3; irregular */
                case 0:                             /* switch 3 */
                    fn_8003E878(0xF);
                    fn_8003E828(0xFU);
                    fn_4_1C54();
                    fn_8008FD50(2, 0);
                    fn_80079580();
                    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_4_rodata_98;
                    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                    return;
                case 1:                             /* switch 3 */
                    temp_f2 = M2C_FIELD(arg0, f32 *, 0x3C);
                    if (temp_f2 > lbl_4_rodata_88) {
                        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (temp_f2 - lbl_80385B08);
                        if (M2C_FIELD(arg0, f32 *, 0x3C) <= lbl_4_rodata_88) {
                            M2C_FIELD(var_bss, u32 *, 0x268) = 1U;
                        }
                    }
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 5U) {
                        fn_8003E504(4);
                        fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x44));
                        M2C_FIELD(arg0, u32 *, 0x44) = 0U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 3;
                        M2C_FIELD(arg0, s32 *, 0x38) = 0;
                        return;
                    }
                    break;
                }
                break;
            case 3:                                 /* switch 1 */
                temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x38);
                if (temp_r3_3 == 0) {
                    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (temp_r3_3 + 1);
                }
                temp_f1 = M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) + lbl_80385B08;
                M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = temp_f1;
                if (temp_f1 > lbl_4_rodata_9C) {
                    M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = (f32) lbl_4_rodata_9C;
                }
                var_r30 = 0U;
                if (fn_4_16C() <= 1) {
                    var_r30 = 1U;
                }
                if (M2C_FIELD(&lbl_802A2E54, u8 *, 1) & 1) {
                    var_bit_flags = M2C_FIELD(&lbl_802A2B60, u8 *, 0x152);
                    var_bit_thresh = M2C_FIELD(&lbl_802A2E54, u8 *, 3);
                    temp_r4 = (unsigned char *) &lbl_802A2B60;
                    for (var_r12 = 0; var_r12 < 4; var_r12++) {
                        if ((var_bit_flags & (1 << var_r12)) && ((s32) (s32) var_bit_thresh <= (s16) M2C_FIELD(temp_r4, s16 *, 0x24))) {
                            var_r30 = 1U;
                            break;
                        }
                        temp_r4 += 0x48;
                    }
                }
                if (M2C_FIELD(&lbl_802A2E54, u8 *, 1) & 2) {
                    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 7) {
                        if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 8) < 4U) {
                            if (M2C_FIELD(var_bss, f32 *, 0x260) > lbl_4_rodata_88) {
                                M2C_FIELD(var_bss, f32 *, 0x260) = (f32) (M2C_FIELD(var_bss, f32 *, 0x260) - lbl_80385B08);
                            } else {
                                M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) (M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) - lbl_80385B08);
                            }
                        }
                    } else {
                        M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) (M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) - lbl_80385B08);
                    }
                    if (M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) <= lbl_4_rodata_88) {
                        M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) lbl_4_rodata_88;
                        var_r30 = 1U;
                    }
                }
                if (var_r30 != 0U) {
    volatile M2C_UNK *var_r30_2;
                    M2C_FIELD(&lbl_802A2E54, u8 *, 0xA) = 6U;
                    var_r29 = 0;
                    memset((s32 (*)[]) sp18, 0, 0x10);
                    var_r30_2 = &lbl_802A2E54;
                    var_r7 = sp8;
                    var_r8 = (volatile u8 *)&lbl_802A2E54;
                    var_bit_flags = M2C_FIELD(&lbl_802A2B60, u8 *, 0x152);
                    var_bit_idx = M2C_FIELD(&lbl_802A2E54, u8 *, 9);
                    var_r12 = 0;
                    for (var_ctr = 0; var_ctr < 2; var_ctr++) {
                        M2C_FIELD(var_r7, s32 *, 0) = 0;
                        if (var_bit_flags & (1 << var_r12)) {
                            if ((u8) M2C_FIELD(var_r8, u8 *, 0x10) == 0) {
                                temp_r0_4 = M2C_FIELD(var_r8, u8 *, 0x14);
                                M2C_FIELD(var_r7, s32 *, 0) = 0xA;
                                if ((s32) sp18[temp_r0_4*2] == 0) {
                                    sp18[temp_r0_4] = 1;
                                    var_r29 += 1;
                                }
                            }
                            if (var_r12 == (s32) var_bit_idx) {
                                M2C_FIELD(var_r7, s32 *, 0) += 1;
                            }
                        }
                        temp_r12 = var_r12 + 1;
                        M2C_FIELD(var_r7, s32 *, 4) = 0;
                        temp_r8 = var_r8 + 1;
                        if (var_bit_flags & (1 << temp_r12)) {
                            if ((u8) M2C_FIELD(temp_r8, u8 *, 0x10) == 0) {
                                temp_r0_5 = M2C_FIELD(temp_r8, u8 *, 0x14);
                                M2C_FIELD(var_r7, s32 *, 4) = 0xA;
                                if ((s32) sp18[temp_r0_5] == 0) {
                                    sp18[temp_r0_5] = 1;
                                    var_r29 += 1;
                                }
                            }
                            if (temp_r12 == (s32) var_bit_idx) {
                                M2C_FIELD(var_r7, s32 *, 4) = (s32) (M2C_FIELD(var_r7, s32 *, 4) + 1);
                            }
                        }
                        var_r7 += 8;
                        var_r8 = temp_r8 + 1;
                        var_r12 = temp_r12 + 1;
                    }
                    M2C_FIELD(&lbl_802A2E54, u8 *, 0xA) = 0U;
                    var_bit_flags = M2C_FIELD(&lbl_802A2B60, u8 *, 0x152);
                    var_r7_2 = -1;
                    for (var_r12 = 0; var_r12 < 4; var_r12++) {
                        temp_r0_6 = sp8[var_r12];
                        if ((var_bit_flags & (1 << var_r12)) && (var_r7_2 < temp_r0_6)) {
                            var_r7_2 = temp_r0_6;
                            M2C_FIELD(&lbl_802A2E54, u8 *, 0xA) = (u8) var_r12;
                        }
                    }
                    if (var_r29 == 1) {
                        var_r31 = 0;
                        M2C_FIELD(arg0, s16 *, 0x4C) = 1;
                    } else {
                        var_r31 = 2;
                        M2C_FIELD(arg0, s16 *, 0x4C) = 0;
                    }
                    var_r29_2 = 0;
                    do {
                        if ((u8) M2C_FIELD(var_r30_2, u8 *, 0x10) == 0) {
                            fn_4_18E4(M2C_FIELD(arg0, s32 *, 0x40), var_r29_2, var_r31);
                        } else {
                            fn_4_18E4(M2C_FIELD(arg0, s32 *, 0x40), var_r29_2, 1);
                        }
                        var_r29_2 += 1;
                        var_r30_2 += 1;
                    } while (var_r29_2 < 4);
                    fn_8001D1FC();
                    M2C_FIELD(arg0, s32 *, 0x34) = 4;
                    M2C_FIELD(arg0, s32 *, 0x38) = 0;
                    return;
                }
                break;
            case 4:                                 /* switch 1 */
                temp_r0_7 = M2C_FIELD(arg0, s32 *, 0x38);
                switch (temp_r0_7) {                /* switch 4; irregular */
                case 0:                             /* switch 4 */
                    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_4_rodata_A0;
                    M2C_FIELD(var_bss, u32 *, 0x268) = 0U;
                    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                    /* fallthrough */
                case 1:                             /* switch 4 */
                    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
                    if (M2C_FIELD(arg0, f32 *, 0x3C) < lbl_4_rodata_88) {
                        M2C_FIELD(&lbl_802A2B60, s8 *, 0x168) = 1;
                        if (M2C_FIELD(arg0, s16 *, 0x4C) != 0) {
                            fn_8003E484((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 0xA));
                        }
                        M2C_FIELD(arg0, f32 *, 0x48) = (f32) lbl_4_rodata_88;
                        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_4_rodata_A4;
                        M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                        return;
                    }
                    break;
                case 2:                             /* switch 4 */
                    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
                    if (M2C_FIELD(arg0, s16 *, 0x4C) != 0) {
                        w_r98 = &lbl_4_rodata_98;
                        var_f3 = *w_r98;
                        M2C_FIELD(arg0, f32 *, 0x48) = (f32) ((lbl_4_rodata_A8 * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x48));
                        temp_f0 = M2C_FIELD(arg0, f32 *, 0x48);
                        if (temp_f0 > var_f3) {

                        } else {
                            var_f3 = temp_f0;
                        }
                        M2C_FIELD(arg0, f32 *, 0x48) = var_f3;
                        fn_8003FC30((s32) w_r98, M2C_FIELD(arg0, f32 *, 0x48));
                    }
                    if (((u32) M2C_FIELD(arg0, u32 *, 0x44) == 0) && (M2C_FIELD(arg0, f32 *, 0x3C) <= lbl_4_rodata_74)) {
                        M2C_FIELD(arg0, u32 *, 0x44) = fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), 0U, 0xFFU, 1U, lbl_4_rodata_74);
                    }
                    if (M2C_FIELD(arg0, f32 *, 0x3C) < lbl_4_rodata_88) {
                        M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                        fn_8001D398(7);
                    }
                    break;
                }
                break;
            }
        }
    }
}