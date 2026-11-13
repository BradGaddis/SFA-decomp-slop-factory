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

u32 fn_800C5F74(u32 arg0, f32 farg0) {
    M2C_UNK sp50;
    M2C_UNK sp2C;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 temp_r0;
    s32 temp_r3_8;
    s32 temp_r4;
    s32 temp_r4_2;
    u16 temp_r3_10;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_9;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r3_7;
    u8 temp_r4_3;
    u32 phi_r3;
    u32 phi_r3_2;

    M2C_FIELD(arg0, f32 *, 0x54) = (f32) ((lbl_803891F4 * fn_8015EFD0((lbl_80385AE0 << 0x10) / 30)) + lbl_803891F4);
    temp_r3_7 = M2C_FIELD(arg0, u8 *, 0x4A);
    phi_r3_2 = (u32) temp_r3_7;
    if (((s8) temp_r3_7 != 2) && ((s8) temp_r3_7 != 0xE) && ((s8) temp_r3_7 != 0x17) && ((s8) temp_r3_7 != 7) && ((s8) temp_r3_7 != 8) && (((temp_r4 = M2C_FIELD(arg0, s32 *, 0x34), ((temp_r4 == 9) != 0)) && ((s8) temp_r3_7 != 3)) || ((temp_r4 == 0xA) && ((s8) temp_r3_7 == 0x11)))) {
        temp_r3_8 = fn_80127DF4(0);
        phi_r3_2 = (u32) temp_r3_8;
        switch (temp_r3_8) {                        /* switch 1; irregular */
        case 1:                                     /* switch 1 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 0U;
            M2C_FIELD(arg0, u8 *, 0x48) = 1U;
            M2C_FIELD(arg0, s32 *, 0x70) = 1;
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            phi_r3_2 = 1U;
            break;
        case 0:                                     /* switch 1 */
            M2C_FIELD(arg0, s32 *, 0x70) = 0;
            break;
        }
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if ((u32) temp_r0 <= 0xEU) {
        phi_r3_2 = (u32) &jumptable_8025A884;
        switch (temp_r0) {                          /* switch 2 */
        case 0:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x5C) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x5C) = temp_f1;
            if (temp_f1 < lbl_803891CC) {
                M2C_FIELD(arg0, s32 *, 0x34) = 1;
                return (u32) &jumptable_8025A884;
            }
            /* Duplicate return node #101. Try simplifying control flow for better match */
            return phi_r3_2;
        case 1:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
            temp_r3 = fn_8012BAC4((s32) arg0, (s32) &lbl_80211A30, M2C_FIELD(arg0, s32 *, 0x3C), M2C_FIELD(arg0, s32 *, 0x40), (s32) fn_800C67CC);
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            return temp_r3;
        case 2:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = -1U;
            temp_r3_2 = fn_8012A2DC(arg0, (u32) &lbl_80211A30, M2C_FIELD(arg0, u32 *, 0x38), (u32) M2C_FIELD(arg0, s32 *, 0x40), (u32) fn_800C67CC);
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            return temp_r3_2;
        case 3:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 0x10U;
            temp_r3_3 = fn_80129BE4((s32) arg0, (s32) fn_800C67CC);
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            return temp_r3_3;
        case 4:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x4A) = 0x19U;
            temp_r3_4 = fn_80127E34((s32) arg0, (s32) &lbl_80211A30, (s32) fn_800C67CC);
            M2C_FIELD(arg0, s32 *, 0x34) = 8;
            return temp_r3_4;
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
                        phi_r3_2 = (u32) &jumptable_8025A82C;
                        switch (temp_r4_2) {        /* switch 3 */
                        case 1:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 2U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 1U;
                        case 2:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 3U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 1U;
                        case 3:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 4U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 1U;
                        case 4:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 5U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 1U;
                        case 5:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 6U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 1U;
                        case 7:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 9U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 0U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 9U;
                        case 8:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xAU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return (u32) &jumptable_8025A82C;
                        case 9:                     /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xBU;
                            return (u32) &jumptable_8025A82C;
                        case 10:                    /* switch 3 */
                            M2C_FIELD(&lbl_802995E0, s8 *, 2) = 1;
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xCU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xC;
                            return (u32) &lbl_802995E0;
                        case 11:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xDU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 0xDU;
                        case 12:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x10U;
                            return (u32) &jumptable_8025A82C;
                        case 13:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x11U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 0x11U;
                        case 14:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x12U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 0x12U;
                        case 15:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x14U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 8;
                            return 0x14U;
                        case 16:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x15U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xB;
                            return 0x15U;
                        case 17:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x16U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 0x16U;
                        case 18:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x18U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 1U;
                        case 19:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x19U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 8;
                            return 0x19U;
                        case 20:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x1AU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 0x1AU;
                        case 21:                    /* switch 3 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x1BU;
                            M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                            return 0x1BU;
                        }
                    } else {
                    case 6:                         /* switch 3 */
                        temp_r3_6 = temp_r4_2 + 0x64;
                        M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_6;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                        return (u32) temp_r3_6;
                    }
                } else {
                    /* Duplicate return node #101. Try simplifying control flow for better match */
                    return phi_r3_2;
                }
            } else if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
                temp_r4_3 = M2C_FIELD(arg0, u8 *, 0x4A);
                if ((u32) (s8) temp_r4_3 <= 0x19U) {
                    switch ((s8) temp_r4_3) {       /* switch 4 */
                    case 1:                         /* switch 4 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 9U;
                        M2C_FIELD(arg0, u8 *, 0x49) = 0U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 9;
                        return 9U;
                    case 11:                        /* switch 4 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0xCU;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xC;
                        return (u32) &jumptable_8025A7C4;
                    case 16:                        /* switch 4 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0x11U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                        return 0x11U;
                    case 20:                        /* switch 4 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0x15U;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xB;
                        return 0x15U;
                    case 25:                        /* switch 4 */
                        M2C_FIELD(arg0, u8 *, 0x4A) = 0x1AU;
                        M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                        return 0x1AU;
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
                    temp_r3_5 = (s8) temp_r4_3 + 0xC8;
                    M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_5;
                    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                    return (u32) temp_r3_5;
                }
            } else {
                /* Duplicate return node #101. Try simplifying control flow for better match */
                return phi_r3_2;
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
                            return (u32) &jumptable_8025A760;
                        case 14:                    /* switch 5 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 8U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 1U;
                        case 6:                     /* switch 5 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0xFU;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 1U;
                        case 15:                    /* switch 5 */
                            M2C_FIELD(arg0, s32 *, 0x34) = 3;
                            return (u32) &jumptable_8025A760;
                        case 24:                    /* switch 5 */
                            M2C_FIELD(arg0, s32 *, 0x34) = 4;
                            return (u32) &jumptable_8025A760;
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
                        return -1U;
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
                            return 7U;
                        case 6:                     /* switch 6 */
                        case 9:                     /* switch 6 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 8U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 1U;
                        case 14:                    /* switch 6 */
                        case 15:                    /* switch 6 */
                        case 23:                    /* switch 6 */
                            M2C_FIELD(arg0, s32 *, 0x34) = 1;
                            return (u32) &jumptable_8025A6FC;
                        case 24:                    /* switch 6 */
                            M2C_FIELD(arg0, u8 *, 0x4A) = 0x17U;
                            M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                            M2C_FIELD(arg0, s32 *, 0x34) = 9;
                            return 1U;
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
                        return -1U;
                    }
                }
            } else {
                if ((fn_800A0984(0U, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)) != 0) || (temp_r3_9 = fn_800A0984(0U, 2U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)), phi_r3_2 = temp_r3_9, ((temp_r3_9 == 0) == 0))) {
                    temp_r3_10 = M2C_FIELD(arg0, u16 *, 0x4C);
                    phi_r3 = (u32) temp_r3_10;
                    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100)) {
                        phi_r3 = fn_8018A7C0((u32) temp_r3_10, (u32) M2C_FIELD(arg0, u16 *, 0x50), 0U, 0U, (u32) &sp2C, lbl_803891D8);
                    }
                    M2C_FIELD(arg0, u8 *, 0x49) = (u8) (1 - M2C_FIELD(arg0, u8 *, 0x49));
                    return phi_r3;
                }
                /* Duplicate return node #101. Try simplifying control flow for better match */
                return phi_r3_2;
            }
            break;
        case 10:                                    /* switch 2 */
            phi_r3_2 = (u32) &lbl_8029A8B0;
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
                    return (u32) &jumptable_8025A6A8;
                case 10:                            /* switch 7 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = 8U;
                    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 9;
                    return 1U;
                case 13:                            /* switch 7 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = 0xEU;
                    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 9;
                    return 1U;
                case 17:                            /* switch 7 */
                    M2C_FIELD(arg0, s32 *, 0x34) = 2;
                    return (u32) &jumptable_8025A6A8;
                case 18:                            /* switch 7 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = 0x13U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
                    return 0x13U;
                case 22:                            /* switch 7 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = 0x17U;
                    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 9;
                    return 1U;
                default:                            /* switch 7 */
                    M2C_FIELD(arg0, u8 *, 0x4A) = -1U;
                    M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
                    return -1U;
                }
            } else {
                /* Duplicate return node #101. Try simplifying control flow for better match */
                return phi_r3_2;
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
            if ((temp_f1_3 == lbl_803891C0) || (phi_r3_2 = (u32) &lbl_8029A8B0, (((M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100) == 0) == 0))) {
                M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
            case 14:                                /* switch 2 */
                fn_8003CE84((u32) &lbl_802B2900, arg0);
                phi_r3_2 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
            }
            /* Duplicate return node #101. Try simplifying control flow for better match */
            return phi_r3_2;
        }
    } else {
    case 5:                                         /* switch 2 */
    case 6:                                         /* switch 2 */
    case 7:                                         /* switch 2 */
    case 0:                                         /* switch 3 */
        return phi_r3_2;
    }
}