#include "types.h"

extern M2C_UNK fn_80011798();                              /* extern */
extern M2C_UNK memcpy();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80211A30;
__declspec(section ".data") extern M2C_UNK lbl_802995E0;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AE0;
extern f32 lbl_80385B00;
extern const f32 lbl_803891C0;
extern const f32 lbl_803891CC;
extern const f32 lbl_803891D8;
extern const f32 lbl_803891F4;

void fn_800C5F74(u32 arg0, f32 farg0) {
    M2C_UNK sp50;
    M2C_UNK sp2C;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 temp_r0;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r3;
    u8 temp_r4_3;

    M2C_FIELD(arg0, f32 *, 0x54) = (f32) ((lbl_803891F4 * fn_8015EFD0((lbl_80385AE0 << 0x10) / 30)) + lbl_803891F4);
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x4A);
    if (((s8) temp_r3 != 2) && ((s8) temp_r3 != 0xE) && ((s8) temp_r3 != 0x17) && ((s8) temp_r3 != 7) && ((s8) temp_r3 != 8) && (((temp_r4 = M2C_FIELD(arg0, s32 *, 0x34), ((temp_r4 == 9) != 0)) && ((s8) temp_r3 != 3)) || ((temp_r4 == 0xA) && ((s8) temp_r3 == 0x11)))) {
        temp_r3_2 = fn_80127DF4(0);
        switch (temp_r3_2) {                        /* switch 1; irregular */
        case 1:                                     /* switch 1 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 0U;
            M2C_FIELD(arg0, u8 *, 0x48) = 1U;
            M2C_FIELD(arg0, s32 *, 0x70) = 1;
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            break;
        case 0:                                     /* switch 1 */
            M2C_FIELD(arg0, s32 *, 0x70) = 0;
            break;
        }
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if ((u32) temp_r0 <= 0xEU) {
        switch (temp_r0) {                          /* switch 2 */
        case 0:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x5C) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x5C) = temp_f1;
            if (temp_f1 < lbl_803891CC) {
                M2C_FIELD(arg0, s32 *, 0x34) = 1;
                return;
            }
            break;
        case 1:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
            fn_8012BAC4((s32) arg0, (s32) &lbl_80211A30, M2C_FIELD(arg0, s32 *, 0x3C), M2C_FIELD(arg0, s32 *, 0x40), (s32) fn_800C67CC);
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            return;
        case 2:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = -1U;
            fn_8012A2DC(arg0, (u32) &lbl_80211A30, M2C_FIELD(arg0, u32 *, 0x38), (u32) M2C_FIELD(arg0, s32 *, 0x40), (u32) fn_800C67CC);
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            return;
        case 3:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 0x10U;
            fn_80129BE4((s32) arg0, (s32) fn_800C67CC);
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            return;
        case 4:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 0x19U;
            fn_80127E34((s32) arg0, (s32) &lbl_80211A30, (s32) fn_800C67CC);
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            return;
        case 8:                                     /* switch 2 */
            if ((s8) M2C_FIELD(arg0, u8 *, 0x48) != 0) {
                temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x5C) - lbl_80385B00;
                M2C_FIELD(arg0, f32 *, 0x5C) = temp_f1_2;
                if (!(temp_f1_2 > lbl_803891CC)) {
                    M2C_FIELD(arg0, u8 *, 0x48) = 0U;
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x70) != 0) {
                        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_803891C0;
                    }
                    temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x70);
                    if ((u32) temp_r4_2 <= 0x15U) {
                        switch (temp_r4_2) {        /* switch 3 */
                        case 1:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 2U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return;
                        case 2:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 3U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return;
                        case 3:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 4U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return;
                        case 4:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 5U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return;
                        case 5:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 6U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return;
                        case 7:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 9U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 0U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return;
                        case 8:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xAU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return;
                        case 9:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xBU;
                            return;
                        case 10:                    /* switch 3 */
                            M2C_FIELD(&lbl_802995E0, s8 *, 2) = 1;
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xCU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xC;
                            return;
                        case 11:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xDU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return;
                        case 12:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x10U;
                            return;
                        case 13:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x11U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return;
                        case 14:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x12U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return;
                        case 15:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x14U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 8;
                            return;
                        case 16:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x15U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xB;
                            return;
                        case 17:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x16U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return;
                        case 18:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x18U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return;
                        case 19:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x19U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 8;
                            return;
                        case 20:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x1AU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return;
                        case 21:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x1BU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return;
                        }
                    } else {
                    case 6:                         /* switch 3 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = (u8) (temp_r4_2 + 0x64);
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                        return;
                    }
                }
            } else if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
                temp_r4_3 = M2C_FIELD(arg0, u8 *, 0x4A);
                if ((u32) (s8) temp_r4_3 <= 0x19U) {
                    switch ((s8) temp_r4_3) {       /* switch 4 */
                    case 1:                         /* switch 4 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 9U;
                        M2C_FIELD(arg0, u8 *, 0x49) = 0U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 9;
                        return;
                    case 11:                        /* switch 4 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0xCU;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xC;
                        return;
                    case 16:                        /* switch 4 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0x11U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                        return;
                    case 20:                        /* switch 4 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0x15U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xB;
                        return;
                    case 25:                        /* switch 4 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0x1AU;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                        return;
                    }
                } else {
                case 0:                             /* switch 4 */
                case 2:                             /* switch 4 */
                case 3:                             /* switch 4 */
                case 4:                             /* switch 4 */
                case 5:                             /* switch 4 */
                case 6:                             /* switch 4 */
                case 7:                             /* switch 4 */
                case 8:                             /* switch 4 */
                case 9:                             /* switch 4 */
                case 10:                            /* switch 4 */
                case 12:                            /* switch 4 */
                case 13:                            /* switch 4 */
                case 14:                            /* switch 4 */
                case 15:                            /* switch 4 */
                case 17:                            /* switch 4 */
                case 18:                            /* switch 4 */
                case 19:                            /* switch 4 */
                case 21:                            /* switch 4 */
                case 22:                            /* switch 4 */
                case 23:                            /* switch 4 */
                case 24:                            /* switch 4 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = (u8) ((s8) temp_r4_3 + 0xC8);
                    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                    return;
                }
            }
            break;
        case 9:                                     /* switch 2 */
            if (M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100) {
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100)) {
                    fn_8018A7C0((u32) M2C_FIELD(arg0, u16 *, 0x4C), (u32) M2C_FIELD(arg0, u16 *, 0x4E), 0U, 0U, (u32) &sp50, lbl_803891D8);
                }
                if ((s8) M2C_FIELD(arg0, u8 *, 0x49) == 0) {
                    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x4A);
                    if ((u32) (s8) temp_r0_2 <= 0x18U) {
                        switch ((s8) temp_r0_2) {   /* switch 5 */
                        case 9:                     /* switch 5 */
                            M2C_FIELD(arg0, s32 *, 0x34) = 2;
                            return;
                        case 14:                    /* switch 5 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 8U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return;
                        case 6:                     /* switch 5 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xFU;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return;
                        case 15:                    /* switch 5 */
                            M2C_FIELD(arg0, s32 *, 0x34) = 3;
                            return;
                        case 24:                    /* switch 5 */
                            M2C_FIELD(arg0, s32 *, 0x34) = 4;
                            return;
                        }
                    } else {
                    case 0:                         /* switch 5 */
                    case 1:                         /* switch 5 */
                    case 2:                         /* switch 5 */
                    case 3:                         /* switch 5 */
                    case 4:                         /* switch 5 */
                    case 5:                         /* switch 5 */
                    case 7:                         /* switch 5 */
                    case 8:                         /* switch 5 */
                    case 10:                        /* switch 5 */
                    case 11:                        /* switch 5 */
                    case 12:                        /* switch 5 */
                    case 13:                        /* switch 5 */
                    case 16:                        /* switch 5 */
                    case 17:                        /* switch 5 */
                    case 18:                        /* switch 5 */
                    case 19:                        /* switch 5 */
                    case 20:                        /* switch 5 */
                    case 21:                        /* switch 5 */
                    case 22:                        /* switch 5 */
                    case 23:                        /* switch 5 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = -1U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
                        return;
                    }
                } else {
                    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x4A);
                    if ((u32) (s8) temp_r0_3 <= 0x18U) {
                        switch ((s8) temp_r0_3) {   /* switch 6 */
                        case 2:                     /* switch 6 */
                        case 3:                     /* switch 6 */
                        case 4:                     /* switch 6 */
                        case 5:                     /* switch 6 */
                        case 8:                     /* switch 6 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 7U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return;
                        case 6:                     /* switch 6 */
                        case 9:                     /* switch 6 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 8U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return;
                        case 14:                    /* switch 6 */
                        case 15:                    /* switch 6 */
                        case 23:                    /* switch 6 */
                            M2C_FIELD(arg0, s32 *, 0x34) = 1;
                            return;
                        case 24:                    /* switch 6 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x17U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return;
                        }
                    } else {
                    case 0:                         /* switch 6 */
                    case 1:                         /* switch 6 */
                    case 7:                         /* switch 6 */
                    case 10:                        /* switch 6 */
                    case 11:                        /* switch 6 */
                    case 12:                        /* switch 6 */
                    case 13:                        /* switch 6 */
                    case 16:                        /* switch 6 */
                    case 17:                        /* switch 6 */
                    case 18:                        /* switch 6 */
                    case 19:                        /* switch 6 */
                    case 20:                        /* switch 6 */
                    case 21:                        /* switch 6 */
                    case 22:                        /* switch 6 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = -1U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
                        return;
                    }
                }
            } else if ((fn_800A0984(0U, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)) != 0) || (fn_800A0984(0U, 2U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)) != 0)) {
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100)) {
                    fn_8018A7C0((u32) M2C_FIELD(arg0, u16 *, 0x4C), (u32) M2C_FIELD(arg0, u16 *, 0x50), 0U, 0U, (u32) &sp2C, lbl_803891D8);
                }
                M2C_FIELD(arg0, u8 *, 0x49) = (u8) (1 - M2C_FIELD(arg0, u8 *, 0x49));
                return;
            }
            break;
        case 10:                                    /* switch 2 */
            if (M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100) {
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100)) {
                    fn_8018A7C0((u32) M2C_FIELD(arg0, u16 *, 0x4C), (u32) M2C_FIELD(arg0, u16 *, 0x4E), 0U, 0U, (u32) &sp8, lbl_803891D8);
                }
                temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x4A);
                switch ((s8) temp_r0_4) {           /* switch 7 */
                case 7:                             /* switch 7 */
                case 19:                            /* switch 7 */
                case 26:                            /* switch 7 */
                case 27:                            /* switch 7 */
                    M2C_FIELD(arg0, s32 *, 0x34) = 1;
                    return;
                case 10:                            /* switch 7 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = 8U;
                    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 9;
                    return;
                case 13:                            /* switch 7 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = 0xEU;
                    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 9;
                    return;
                case 17:                            /* switch 7 */
                    M2C_FIELD(arg0, s32 *, 0x34) = 2;
                    return;
                case 18:                            /* switch 7 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = 0x13U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                    return;
                case 22:                            /* switch 7 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = 0x17U;
                    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 9;
                    return;
                default:                            /* switch 7 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = -1U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
                    return;
                }
            }
            break;
        case 11:                                    /* switch 2 */
            memcpy(M2C_FIELD(arg0, u32 *, 0x38), M2C_FIELD(arg0, s32 *, 0x3C), M2C_FIELD(arg0, s32 *, 0x40));
            fn_80011798();
            M2C_FIELD(&lbl_802995E0, s8 *, 2) = 1;
            fn_8001B3F4();
            /* fallthrough */
        case 12:                                    /* switch 2 */
            M2C_FIELD(arg0, f32 *, 0x58) = (f32) lbl_803891CC;
            M2C_FIELD(arg0, s32 *, 0x34) = 0xD;
            /* fallthrough */
        case 13:                                    /* switch 2 */
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x58) + lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x58) = temp_f1_3;
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if ((temp_f1_3 == lbl_803891C0) || (M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
                M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
            case 14:                                /* switch 2 */
                fn_8003CE84((u32) &lbl_802B2900, arg0);
                fn_8003CFD0((u32) &lbl_802B2900, arg0);
            }
            break;
        }
    }
}