#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80211A30;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AE0;
extern f32 lbl_80385B00;
extern const f32 lbl_803891C0;
extern const f32 lbl_803891CC;
extern const f32 lbl_803891D8;
extern const f32 lbl_803891F4;

u32 fn_800C58A0(u32 arg0, f32 farg0) {
    M2C_UNK sp50;
    M2C_UNK sp2C;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_ret;
    s32 temp_r0_2;
    s32 temp_r3_10;
    s32 temp_r3_9;
    u16 temp_r3_11;
    u16 temp_r3_13;
    u32 temp_r3;
    u32 temp_r3_12;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u8 temp_r0;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r3_4;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r3_7;
    u8 temp_r3_8;
    u32 phi_r3;
    u32 phi_r3_2;
    u32 phi_r3_3;

    temp_ret = fn_8015EFD0((lbl_80385AE0 << 0x10) / 30);
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) ((lbl_803891F4 * temp_ret) + lbl_803891F4);
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x4A);
    phi_r3_3 = (*( u32 *)(void *)&(temp_ret));
    if (((s8) temp_r0 != 2) && ((s8) temp_r0 != 0xE)) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 9) {

        } else {
            temp_r3_9 = fn_80127DF4(0);
            phi_r3_3 = (u32) temp_r3_9;
            switch (temp_r3_9) {                    /* switch 1; irregular */
            case 1:                                 /* switch 1 */
                M2C_FIELD(arg0, u8 *, 0x4A) = 0U;
                M2C_FIELD(arg0, u8 *, 0x48) = 1U;
                M2C_FIELD(arg0, s32 *, 0x70) = 1;
                M2C_FIELD(arg0, s32 *, 0x34) = 8;
                phi_r3_3 = 1U;
                break;
            case 0:                                 /* switch 1 */
                M2C_FIELD(arg0, s32 *, 0x70) = 0;
                break;
            }
        }
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x34);
    if ((u32) temp_r0_2 <= 0xEU) {
        phi_r3_3 = (u32) &jumptable_8025A66C;
        switch (temp_r0_2) {                        /* switch 2 */
        case 0:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x5C) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x5C) = temp_f1;
            if (temp_f1 < lbl_803891CC) {
                M2C_FIELD(arg0, s32 *, 0x34) = 5;
                return (u32) &jumptable_8025A66C;
            }
            /* Duplicate return node #97. Try simplifying control flow for better match */
            return phi_r3_3;
        case 5:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
            temp_r3 = fn_801292EC((s32) arg0, (s32) &lbl_80211A30, M2C_FIELD(arg0, s32 *, 0x38), M2C_FIELD(arg0, s32 *, 0x40), (s32) fn_800C67CC);
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            return temp_r3;
        case 6:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 0xBU;
            temp_r3_2 = fn_80128378(arg0, (u32) &lbl_80211A30, (u32) M2C_FIELD(arg0, s32 *, 0x38), (u32) M2C_FIELD(arg0, s32 *, 0x40), (u32) fn_800C67CC);
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            return temp_r3_2;
        case 3:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 0x10U;
            temp_r3_3 = fn_80129BE4((s32) arg0, (s32) fn_800C67CC);
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            return temp_r3_3;
        case 8:                                     /* switch 2 */
            if ((s8) M2C_FIELD(arg0, u8 *, 0x48) != 0) {
                temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x5C) - lbl_80385B00;
                M2C_FIELD(arg0, f32 *, 0x5C) = temp_f1_2;
                if (!(temp_f1_2 > lbl_803891CC) && (M2C_FIELD(arg0, u8 *, 0x48) = 0U, (((s32) M2C_FIELD(arg0, s32 *, 0x70) == 0) == 0))) {
                    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_803891C0;
                    temp_r3_10 = fn_8012D398(M2C_FIELD(arg0, s32 *, 0x70));
                    if ((u32) (temp_r3_10 - 0x19) <= 0xEU) {
                        phi_r3_3 = (u32) &jumptable_8025A630;
                        switch (temp_r3_10) {       /* switch 3 */
                        case 25:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
                            return (u32) &jumptable_8025A630;
                        case 26:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 2U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 2U;
                        case 27:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 3U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 3U;
                        case 28:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 4U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 4U;
                        case 29:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 5U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 5U;
                        case 30:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 6U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 1U;
                        case 31:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 7U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 7U;
                        case 32:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 8U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 8U;
                        case 33:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 9U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 9U;
                        case 34:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xBU;
                            return (u32) &jumptable_8025A630;
                        case 35:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xCU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xC;
                            return (u32) &jumptable_8025A630;
                        case 36:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xDU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 0xDU;
                        case 38:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x11U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 0x11U;
                        case 39:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x12U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 0x12U;
                        }
                    } else {
                        temp_r3_5 = M2C_FIELD(arg0, s32 *, 0x70) + 0x64;
                        M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_5;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                        return (u32) temp_r3_5;
                    }
                } else {
                    /* Duplicate return node #97. Try simplifying control flow for better match */
                    return phi_r3_3;
                }
            } else if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
                temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x4A);
                switch ((s8) temp_r0_3) {           /* switch 4; irregular */
                case 1:                             /* switch 4 */
                    if ((s8) M2C_FIELD(arg0, u8 *, 0x4B) != 0) {
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0xBU;
                        M2C_FIELD(arg0, s32 *, 0x34) = 6;
                        return 0xBU;
                    }
                    M2C_FIELD(arg0, u8 *, 0x4A) = 0xAU;
                    M2C_FIELD(arg0, u8 *, 0x49) = 0U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 9;
                    return 0U;
                case 11:                            /* switch 4 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = 0xCU;
                    M2C_FIELD(arg0, s32 *, 0x34) = 0xC;
                    return (u32) &jumptable_8025A66C;
                case 16:                            /* switch 4 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = 0x11U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                    return 0x11U;
                default:                            /* switch 4 */
                    temp_r3_4 = M2C_FIELD(arg0, u8 *, 0x4A) + 0xC8;
                    M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_4;
                    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                    return (u32) temp_r3_4;
                }
            } else {
                /* Duplicate return node #97. Try simplifying control flow for better match */
                return phi_r3_3;
            }
            break;
        case 9:                                     /* switch 2 */
            if (M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100) {
                temp_r3_11 = M2C_FIELD(arg0, u16 *, 0x4C);
                phi_r3 = (u32) temp_r3_11;
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100)) {
                    phi_r3 = fn_8018A7C0((u32) temp_r3_11, (u32) M2C_FIELD(arg0, u16 *, 0x4E), 0U, 0U, (u32) &sp50, lbl_803891D8);
                }
                if ((s8) M2C_FIELD(arg0, u8 *, 0x49) == 0) {
                    temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x4A);
                    switch ((s8) temp_r0_4) {       /* switch 5; irregular */
                    case 6:                         /* switch 5 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0xFU;
                        M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 9;
                        return 1U;
                    case 10:                        /* switch 5 */
                        M2C_FIELD(arg0, s32 *, 0x34) = 6;
                        return phi_r3;
                    case 14:                        /* switch 5 */
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
                        return phi_r3;
                    case 15:                        /* switch 5 */
                        M2C_FIELD(arg0, s32 *, 0x34) = 3;
                        return phi_r3;
                    default:                        /* switch 5 */
                        temp_r3_7 = M2C_FIELD(arg0, u8 *, 0x4A) + 0x12C;
                        M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_7;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                        return (u32) temp_r3_7;
                    }
                } else {
                    temp_r0_5 = M2C_FIELD(arg0, u8 *, 0x4A);
                    switch ((s8) temp_r0_5) {       /* switch 6; irregular */
                    case 10:                        /* switch 6 */
                    case 15:                        /* switch 6 */
                    case 6:                         /* switch 6 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0xEU;
                        M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 9;
                        return 1U;
                    case 14:                        /* switch 6 */
                        M2C_FIELD(arg0, s32 *, 0x34) = 5;
                        return phi_r3;
                    default:                        /* switch 6 */
                        temp_r3_6 = M2C_FIELD(arg0, u8 *, 0x4A) + 0x190;
                        M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_6;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                        return (u32) temp_r3_6;
                    }
                }
            } else {
                if ((fn_800A0984(0U, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)) != 0) || (temp_r3_12 = fn_800A0984(0U, 2U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)), phi_r3_3 = temp_r3_12, ((temp_r3_12 == 0) == 0))) {
                    temp_r3_13 = M2C_FIELD(arg0, u16 *, 0x4C);
                    phi_r3_2 = (u32) temp_r3_13;
                    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100)) {
                        phi_r3_2 = fn_8018A7C0((u32) temp_r3_13, (u32) M2C_FIELD(arg0, u16 *, 0x50), 0U, 0U, (u32) &sp2C, lbl_803891D8);
                    }
                    M2C_FIELD(arg0, u8 *, 0x49) = (u8) (1 - M2C_FIELD(arg0, u8 *, 0x49));
                    return phi_r3_2;
                }
                /* Duplicate return node #97. Try simplifying control flow for better match */
                return phi_r3_3;
            }
            break;
        case 10:                                    /* switch 2 */
            phi_r3_3 = (u32) &lbl_8029A8B0;
            if (M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100) {
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100)) {
                    fn_8018A7C0((u32) M2C_FIELD(arg0, u16 *, 0x4C), (u32) M2C_FIELD(arg0, u16 *, 0x4E), 0U, 0U, (u32) &sp8, lbl_803891D8);
                }
                temp_r0_6 = M2C_FIELD(arg0, u8 *, 0x4A);
                if ((u32) (s8) temp_r0_6 <= 0x13U) {
                    switch ((s8) temp_r0_6) {       /* switch 7 */
                    case 2:                         /* switch 7 */
                    case 3:                         /* switch 7 */
                    case 4:                         /* switch 7 */
                    case 5:                         /* switch 7 */
                    case 7:                         /* switch 7 */
                    case 8:                         /* switch 7 */
                    case 9:                         /* switch 7 */
                    case 13:                        /* switch 7 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0xEU;
                        M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 9;
                        return 1U;
                    case 18:                        /* switch 7 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0x13U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                        return 0x13U;
                    case 17:                        /* switch 7 */
                    case 19:                        /* switch 7 */
                        M2C_FIELD(arg0, s32 *, 0x34) = 5;
                        return (u32) &jumptable_8025A5E0;
                    }
                } else {
                case 0:                             /* switch 7 */
                case 1:                             /* switch 7 */
                case 6:                             /* switch 7 */
                case 10:                            /* switch 7 */
                case 11:                            /* switch 7 */
                case 12:                            /* switch 7 */
                case 14:                            /* switch 7 */
                case 15:                            /* switch 7 */
                case 16:                            /* switch 7 */
                    temp_r3_8 = M2C_FIELD(arg0, u8 *, 0x4A) + 0x1F4;
                    M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_8;
                    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                    return (u32) temp_r3_8;
                }
            } else {
                /* Duplicate return node #97. Try simplifying control flow for better match */
                return phi_r3_3;
            }
            break;
        case 12:                                    /* switch 2 */
            fn_8001B3F4();
            M2C_FIELD(arg0, f32 *, 0x58) = (f32) lbl_803891CC;
            M2C_FIELD(arg0, s32 *, 0x34) = 0xD;
            /* fallthrough */
        case 13:                                    /* switch 2 */
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x58) + lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x58) = temp_f1_3;
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if ((temp_f1_3 == lbl_803891C0) || (phi_r3_3 = (u32) &lbl_8029A8B0, (((M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100) == 0) == 0))) {
                M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
            case 14:                                /* switch 2 */
                fn_8003CE84((u32) &lbl_802B2900, arg0);
                phi_r3_3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
            }
            /* Duplicate return node #97. Try simplifying control flow for better match */
            return phi_r3_3;
        }
    } else {
    case 1:                                         /* switch 2 */
    case 2:                                         /* switch 2 */
    case 4:                                         /* switch 2 */
    case 7:                                         /* switch 2 */
    case 11:                                        /* switch 2 */
    case 37:                                        /* switch 3 */
        return phi_r3_3;
    }
}