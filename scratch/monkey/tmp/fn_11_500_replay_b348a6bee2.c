#include "types.h"

extern u32 fn_11_31198();                           /* extern */
extern M2C_UNK fn_11_34918();   /* extern */
extern M2C_UNK fn_11_D50();               /* extern */
extern M2C_UNK fn_80057E9C();                              /* extern */
__declspec(section ".data") extern u32 lbl_11_bss_0;
__declspec(section ".data") extern f32 lbl_11_rodata_348;
__declspec(section ".data") extern f32 lbl_11_rodata_34C;
extern M2C_UNK lbl_80223560;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2D20;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_500(void *arg0) {
    s32 sp1C;
    M2C_UNK sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_7;
    s32 var_r28;
    u32 *var_r5;
    u32 temp_r0;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r30;
    u8 temp_r0_6;
    u8 temp_r3;

    fn_8001DCD4();
    __typeof__(fn_8007323C(0U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw1;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14C) != 0) {
        fn_8001D398(7);
        return;
    }
    if ((u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) == 0) {
        M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) = (s32) (M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) + 1);
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        if ((u32) lbl_11_bss_0 != 0U) {
            if (fn_8001AF34() <= 0) {
                if (fn_80059138(0x1000U) != 0) {
                    fn_80057E9C();
                }
            }
        }
        if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
            temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
            switch (temp_r0) {                      /* switch 1 */
            case 0:                                 /* switch 1 */
                fn_8001D398(1);
                M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) = 0;
                fn_11_D50(arg0, &lbl_802A2B60);
                fn_8003E878(0);
                fn_8003E828(0U);
                fn_8010C758();
                fn_80114454();
                M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                M2C_FIELD(arg0, u32 *, 0x34) = 1U;
                M2C_FIELD(arg0, s32 *, 0x38) = 0;
                /* fallthrough */
            case 1:                                 /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 3U) {
                    fn_8003E878(1);
                    fn_8001D398(4);
                    fn_8001D398(5);
                    M2C_FIELD(arg0, u32 *, 0x34) = 2U;
                    M2C_FIELD(arg0, s32 *, 0x38) = 0;
                    return;
                }
                break;
            case 2:                                 /* switch 1 */
                temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x38);
                switch (temp_r0_2) {                /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    fn_8003E828(1U);
                    lbl_11_bss_0 = 1U;
                    fn_8001D4F8();
                    M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) = 0U;
                    M2C_FIELD(&lbl_802A2D20, s8 *, 0xB8) = 0;
                    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                    /* fallthrough */
                case 1:                             /* switch 2 */
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5) {
                        temp_f1 = M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) + lbl_80385B08;
                        lbl_11_bss_0 = 1U;
                        M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = temp_f1;
                        if (temp_f1 > lbl_11_rodata_34C) {
                            M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = (f32) lbl_11_rodata_34C;
                        }
                        temp_f1_2 = M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) - lbl_80385B08;
                        M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = temp_f1_2;
                        if (temp_f1_2 < lbl_11_rodata_348) {
                            M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) lbl_11_rodata_348;
                        }
                        var_r5 = M2C_FIELD(&lbl_802A2B60, u32 **, 0);
                        if (var_r5 != NULL) {
                            if ((u32) *var_r5 == (u32) M2C_FIELD(&lbl_802A2B60, u32 *, 4)) {

                            } else {
                                goto block_28;
                            }
                        } else {
block_28:
                            var_r5 = NULL;
                        }
                        if (var_r5 == NULL) {
                            fn_8001D100((s32) &lbl_11_rodata_348);
                            return;
                        }
                    } else {
                        lbl_11_bss_0 = 0U;
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 6U) {
                            if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) != 0) {
                                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x19) {
                                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1A) {
                                        goto block_35;
                                    }
                                    goto block_37;
                                }
block_35:
                                if ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x1C) > 0) {
                                    M2C_FIELD(arg0, u32 *, 0x34) = 9U;
                                    M2C_FIELD(arg0, s32 *, 0x38) = 0;
                                    return;
                                }
block_37:
                                M2C_FIELD(arg0, u32 *, 0x34) = 4U;
                                M2C_FIELD(arg0, s32 *, 0x38) = 0;
                                return;
                            }
                            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
                            M2C_FIELD(arg0, s32 *, 0x38) = 0;
                            return;
                        }
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 5U) {
                            M2C_FIELD(arg0, u32 *, 0x34) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x38) = 0;
                            return;
                        }
                    }
                    break;
                }
                break;
            case 3:                                 /* switch 1 */
                temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x38);
                switch (temp_r0_3) {                /* switch 3; irregular */
                case 0:                             /* switch 3 */
                    if (!(((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x16F) >> 1U) & 1)) {
                        temp_f1_3 = M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) - lbl_80385B08;
                        M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = temp_f1_3;
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if (temp_f1_3 == lbl_11_rodata_348) {
                            M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = (f32) lbl_11_rodata_348;
                            fn_8001D398(7);
                            M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                        case 1:                     /* switch 3 */
                            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 9U) {
                                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) <= 5U) {
                                    goto block_50;
                                }
                            } else {
block_50:
                                M2C_FIELD(arg0, u32 *, 0x34) = 1U;
                                M2C_FIELD(arg0, s32 *, 0x38) = 0;
                                return;
                            }
                        }
                    }
                    break;
                }
                break;
            case 4:                                 /* switch 1 */
                temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x38);
                switch (temp_r0_4) {                /* switch 4; irregular */
                case 0:                             /* switch 4 */
                    if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) <= 0) {
                        M2C_FIELD(&lbl_802A2D20, s8 *, 1) = 1;
                    }
                    if (!(((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x16F) >> 1U) & 1)) {
                        if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) <= 0) {
                            fn_8008FD50(6, 2);
                        }
                        M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                    case 1:                         /* switch 4 */
                        temp_f1_4 = M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) - lbl_80385B08;
                        M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = temp_f1_4;
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if (temp_f1_4 == lbl_11_rodata_348) {
                            M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = (f32) lbl_11_rodata_348;
                            if ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x18) <= 0) {
                                if ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x1C) > 0) {
                                    goto block_66;
                                }
                                M2C_FIELD(arg0, u32 *, 0x34) = 6U;
                                M2C_FIELD(arg0, s32 *, 0x38) = 0;
                                return;
                            }
block_66:
                            M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = (u16) (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) | 0x400);
                            fn_80114188();
                            M2C_FIELD(arg0, s32 *, 0x38) = 2;
                            return;
                        }
                    }
                    break;
                case 2:                             /* switch 4 */
                    if (fn_80114404() == 0) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 6U;
                        M2C_FIELD(arg0, s32 *, 0x38) = 0;
                        return;
                    }
                    break;
                }
                break;
            case 9:                                 /* switch 1 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x38) != 0) {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 3U) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 6U;
                        M2C_FIELD(arg0, s32 *, 0x38) = 0;
                        fn_80114454();
                        return;
                    }
                } else {
                    if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) <= 0) {
                        M2C_FIELD(&lbl_802A2D20, s8 *, 1) = 1;
                    }
                    fn_800A9C40(0x21);
                    fn_8001D398(1);
                    fn_80114188();
                    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                    return;
                }
                break;
            case 6:                                 /* switch 1 */
                temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x38);
                switch (temp_r0_5) {                /* switch 5; irregular */
                case 0:                             /* switch 5 */
                    fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x17C));
                    fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x188));
                    fn_8001E04C();
                    if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) <= 0) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 7U;
                        M2C_FIELD(arg0, s32 *, 0x38) = 0;
                        return;
                    }
                    temp_r0_6 = M2C_FIELD(&lbl_802A2D20, u8 *, 0) - 1;
                    M2C_FIELD(&lbl_802A2D20, u8 *, 0) = temp_r0_6;
                    M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) = temp_r0_6;
                    fn_80073C40();
                    var_r30 = 0;
                    if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) >= 0) {
                        fn_8001D458(0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
                        M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0);
                        fn_11_34918(&sp10, &sp1C, &lbl_802A2D20);
                        temp_r3 = M2C_FIELD((&lbl_80223560 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) * 0x14)), u8 *, 6);
                        if (temp_r3 & 4) {
                            var_r28 = 1;
                        } else if (temp_r3 & 2) {
                            var_r28 = 3;
                        } else {
                            var_r28 = 0;
                        }
                        if (var_r28 != 0) {
                            var_r30 = fn_8003AB80((s32) &sp10, (s32) &sp1C, var_r28);
                            if (var_r30 == 0) {
                                var_r28 = 0;
                            }
                        }
                        sp8 = (s16) sp1C;
                        spA = (s16) sp20;
                        spC = (s16) sp24;
                        temp_r3_2 = fn_800796A4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x17C));
                        switch (var_r28) {          /* switch 6; irregular */
                        case 1:                     /* switch 6 */
                            fn_80042068(0U, var_r30);
                            break;
                        case 3:                     /* switch 6 */
                            fn_80042DE4(0, (void *) var_r30);
                            break;
                        default:                    /* switch 6 */
                        case 2:                     /* switch 6 */
                        case 0:                     /* switch 6 */
                            fn_80040EFC(0, (s32) temp_r3_2);
                            break;
                        }
                    }
                    fn_8003E828(1U);
                    fn_8003E878(1);
                    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                    return;
                case 1:                             /* switch 5 */
                    temp_ret = fn_11_31198(0);
                    fn_800B4028(temp_ret, (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    fn_8010C758();
                    fn_80114454();
                    __m2c_bw1 = (fn_8007323C(0U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                    fn_8007323C(1U, (*( f32 *)(void *)&__m2c_bw1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                    fn_80096ECC();
                    fn_8008FD50(7, 0);
                    fn_80177900(3U);
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) < 0xB) {
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) < 9) {

                        } else {
                            M2C_FIELD(&lbl_802A2B60, s8 *, 0x154) = 1;
                        }
                    }
                    fn_8001D398(4);
                    fn_8001D398(5);
                    M2C_FIELD(arg0, u32 *, 0x34) = 2U;
                    M2C_FIELD(arg0, s32 *, 0x38) = 0;
                    return;
                }
                break;
            case 7:                                 /* switch 1 */
                temp_r0_7 = M2C_FIELD(arg0, s32 *, 0x38);
                switch (temp_r0_7) {                /* switch 7; irregular */
                case 0:                             /* switch 7 */
                    M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = (u16) (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) | 0x400);
                    fn_801143CC();
                    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
                    /* fallthrough */
                case 1:                             /* switch 7 */
                    if (fn_8011442C() == 0) {
                        fn_8001D398(7);
                    }
                    break;
                }
                break;
            }
        }
    } else {
    default:                                        /* switch 1 */
    }
}