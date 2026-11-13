#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80386470;
extern const f32 lbl_8038A92C;

void fn_80128868(u32 arg0) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r6;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    switch (temp_r0) {                              /* switch 1 */
    case 1:                                         /* switch 1 */
        M2C_FIELD(arg0, s32 *, 0x6C) = 1;
        temp_r3 = CARDProbeEx(M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x78, arg0 + 0x7C);
        if (temp_r3 != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0U;
        }
        if (temp_r3 != 0) {
            return;
        }
        M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 1);
        return;
    case 0:                                         /* switch 1 */
        fn_8012D110((s32) arg0);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            return;
        }
    case 1:                                         /* switch 3 */
    case 1:                                         /* switch 5 */
    case 1:                                         /* switch 7 */
    case 1:                                         /* switch 10 */
    case 1:                                         /* switch 12 */
    case 1:                                         /* switch 14 */
    case 1:                                         /* switch 16 */
        return;
    case 2:                                         /* switch 1 */
        if (CARDMountAsync(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, void **, 0x108), 0, 0) != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
            return;
        }
        break;
    case 3:                                         /* switch 1 */
        fn_8012CDF8(arg0, 6U);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            return;
        }
        break;
    case 6:                                         /* switch 1 */
        if (CARDCheckAsync(M2C_FIELD(arg0, s32 *, 0x6C), 0) != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 7U;
            return;
        }
        break;
    case 7:                                         /* switch 1 */
        fn_8012CB64((s32) arg0, 9);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            return;
        }
        break;
    case 9:                                         /* switch 1 */
        temp_r3_2 = fn_80153EA8((u32) M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x38, arg0 + 0x88);
        switch (temp_r3_2) {                        /* switch 2; irregular */
        case -3:                                    /* switch 2 */
        case -6:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_2 < 0xA) {
                switch ((s32) temp_r0_2) {          /* switch 3; irregular */
                case 0:                             /* switch 3 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 3 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_2) {          /* switch 4; irregular */
                default:                            /* switch 4 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 4 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 4 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case -4:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 6;
            temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_3 < 0xA) {
                switch ((s32) temp_r0_3) {          /* switch 5; irregular */
                case 0:                             /* switch 5 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 5 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_3) {          /* switch 6; irregular */
                default:                            /* switch 6 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 6 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 6 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case 0:                                     /* switch 2 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x10U;
            return;
        default:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_4 < 0xA) {
                switch ((s32) temp_r0_4) {          /* switch 7; irregular */
                case 0:                             /* switch 7 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 7 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_4) {          /* switch 8; irregular */
                default:                            /* switch 8 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 8 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 8 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        }
        break;
    case 16:                                        /* switch 1 */
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x64) + 0x2027;
        CARDWriteAsync(arg0 + 0x88, M2C_FIELD(arg0, s32 *, 0x58) + 0x2000, (temp_r6 / 8192) << 0xD, ((lbl_80386470 & 1) * ((temp_r6 / 8192) << 0xD)) + 0x2000, 0);
        M2C_FIELD(arg0, s32 *, 0x74) = 9;
        M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        M2C_FIELD(arg0, u32 *, 0x34) = 0x11U;
        return;
    case 17:                                        /* switch 1 */
        fn_80129128(arg0, 0xEU);
        return;
    case 14:                                        /* switch 1 */
        M2C_FIELD(arg0, s32 *, 0xD4) = 0;
        M2C_FIELD(arg0, s32 *, 0xCC) = 0x40;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCA) & 0xFFFFFFFC) | 1);
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCA) & 0xFFFFFFFB) | 4);
        M2C_FIELD(arg0, u16 *, 0xD0) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD0) & 0xFFFFFFFC) | 1);
        M2C_FIELD(arg0, u16 *, 0xD2) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD2) & 0xFFFFFFFC) | 3);
        M2C_FIELD(arg0, u16 *, 0xD0) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD0) & 0xFFFFFFF3) | 4);
        M2C_FIELD(arg0, u16 *, 0xD2) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD2) & 0xFFFFFFF3) | 0xC);
        M2C_FIELD(arg0, u16 *, 0xD0) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD0) & 0xFFFFFFCF) | 0x10);
        M2C_FIELD(arg0, u16 *, 0xD2) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD2) & 0xFFFFFFCF) | 0x30);
        M2C_FIELD(arg0, u16 *, 0xD2) = (u16) (M2C_FIELD(arg0, u16 *, 0xD2) & 0xFFFFFF3F);
        CARDWriteAsync(arg0 + 0x88, M2C_FIELD(arg0, s32 *, 0x58), 0x2000, 0, 0);
        M2C_FIELD(arg0, s32 *, 0x74) = 9;
        M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        M2C_FIELD(arg0, u32 *, 0x34) = 0xFU;
        return;
    case 15:                                        /* switch 1 */
        fn_80129128(arg0, 0x12U);
        return;
    case 18:                                        /* switch 1 */
        if (CARDSetStatusAsync(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, s32 *, 0x8C), arg0 + 0x9C, 0) != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0x13U;
            return;
        }
        break;
    case 19:                                        /* switch 1 */
        temp_r3_3 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) &jumptable_8026221C);
        switch (temp_r3_3) {                        /* switch 9; irregular */
        case -3:                                    /* switch 9 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_5 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_5 < 0xA) {
                switch ((s32) temp_r0_5) {          /* switch 10; irregular */
                case 0:                             /* switch 10 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 10 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_5) {          /* switch 11; irregular */
                default:                            /* switch 11 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 11 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 11 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case -4:                                    /* switch 9 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_6 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_6 < 0xA) {
                switch ((s32) temp_r0_6) {          /* switch 12; irregular */
                case 0:                             /* switch 12 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 12 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_6) {          /* switch 13; irregular */
                default:                            /* switch 13 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 13 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 13 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case -5:                                    /* switch 9 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_7 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_7 < 0xA) {
                switch ((s32) temp_r0_7) {          /* switch 14; irregular */
                case 0:                             /* switch 14 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 14 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_7) {          /* switch 15; irregular */
                default:                            /* switch 15 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 15 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 15 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case 0:                                     /* switch 9 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
            M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 2);
            return;
        default:                                    /* switch 9 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_8 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_8 < 0xA) {
                switch ((s32) temp_r0_8) {          /* switch 16; irregular */
                case 0:                             /* switch 16 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 16 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_8) {          /* switch 17; irregular */
                default:                            /* switch 17 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 17 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 17 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        }
        break;
    case 25:                                        /* switch 1 */
        temp_r3_4 = CARDClose(arg0 + 0x88);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
            switch (temp_r3_4) {                    /* switch 18; irregular */
            case -2:                                /* switch 18 */
            case -128:                              /* switch 18 */
                break;
            case 0:                                 /* switch 18 */
            case -3:                                /* switch 18 */
                M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                break;
            }
        }
        if (temp_r3_4 != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
            return;
        }
        break;
    case 26:                                        /* switch 1 */
        temp_r3_5 = fn_801531A4((u32) M2C_FIELD(arg0, s32 *, 0x6C));
        switch (temp_r3_5) {                        /* switch 19; irregular */
        case 0:                                     /* switch 19 */
        case -3:                                    /* switch 19 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return;
        default:                                    /* switch 19 */
        case -2:                                    /* switch 19 */
        case -128:                                  /* switch 19 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return;
        }
        break;
    default:                                        /* switch 1 */
        if (M2C_FIELD(arg0, s32 *, 0x10C) & 2) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0xA;
            temp_r0_9 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_9 < 0xA) {
                switch ((s32) temp_r0_9) {          /* switch 20; irregular */
                case 1:                             /* switch 20 */
                    break;
                case 0:                             /* switch 20 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                default:                            /* switch 20 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                }
            } else {
                switch ((s32) temp_r0_9) {          /* switch 21; irregular */
                default:                            /* switch 21 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    break;
                case 25:                            /* switch 21 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                case 26:                            /* switch 21 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                }
            }
            M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x110) == lbl_8038A92C) {
                fn_8003CFD0((u32) &lbl_802B2900, arg0);
                return;
            }
        } else {
            M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        break;
    }
}
