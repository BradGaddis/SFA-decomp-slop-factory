#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385774;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A92C;

void fn_8012A7F4(u32 arg0) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r3_8;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_13;
    u32 temp_r0_14;
    u32 temp_r0_15;
    u32 temp_r0_16;
    u32 temp_r0_17;
    u32 temp_r0_18;
    u32 temp_r0_19;
    u32 temp_r0_20;
    u32 temp_r0_21;
    u32 temp_r0_22;
    u32 temp_r0_23;
    u32 temp_r0_24;
    u32 temp_r0_25;
    u32 temp_r0_26;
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
    case 0:                                         /* switch 1 */
        fn_8012D110((s32) arg0);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            return;
        }
    case 1:                                         /* switch 11 */
    case 1:                                         /* switch 9 */
    case 1:                                         /* switch 14 */
    case 1:                                         /* switch 16 */
    case 1:                                         /* switch 18 */
    case 1:                                         /* switch 26 */
    case 1:                                         /* switch 28 */
    case 1:                                         /* switch 30 */
    case 1:                                         /* switch 32 */
    case 1:                                         /* switch 34 */
    case 1:                                         /* switch 36 */
    case 1:                                         /* switch 39 */
    case 1:                                         /* switch 41 */
    case 1:                                         /* switch 43 */
    case 1:                                         /* switch 45 */
    case 1:                                         /* switch 48 */
    case 1:                                         /* switch 50 */
    case 1:                                         /* switch 52 */
    case 1:                                         /* switch 54 */
        return;
    case 2:                                         /* switch 1 */
        if (CARDMountAsync(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, void **, 0x108), 0, 0) != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
            return;
        }
        break;
    case 3:                                         /* switch 1 */
        fn_8012CDF8(arg0, 8U);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            return;
        }
        break;
    case 8:                                         /* switch 1 */
        temp_r3 = fn_8014FAAC((u32) M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x80, arg0 + 0x84);
        switch (temp_r3) {                          /* switch 2; irregular */
        case -3:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_2 < 0xA) {
                switch ((s32) temp_r0_2) {          /* switch 3; irregular */
                case 1:                             /* switch 3 */
                    break;
                case 0:                             /* switch 3 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                default:                            /* switch 3 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                }
            } else {
                switch ((s32) temp_r0_2) {          /* switch 4; irregular */
                default:                            /* switch 4 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    break;
                case 25:                            /* switch 4 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                case 26:                            /* switch 4 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                }
            }
            break;
        case 0:                                     /* switch 2 */
            M2C_FIELD(arg0, u32 *, 0x34) = 9U;
            break;
        case -6:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_3 < 0xA) {
                switch ((s32) temp_r0_3) {          /* switch 5; irregular */
                case 1:                             /* switch 5 */
                    break;
                case 0:                             /* switch 5 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                default:                            /* switch 5 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                }
            } else {
                switch ((s32) temp_r0_3) {          /* switch 6; irregular */
                default:                            /* switch 6 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    break;
                case 25:                            /* switch 6 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                case 26:                            /* switch 6 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                }
            }
            break;
        default:                                    /* switch 2 */
        case -128:                                  /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_4 < 0xA) {
                switch ((s32) temp_r0_4) {          /* switch 7; irregular */
                case 1:                             /* switch 7 */
                    break;
                case 0:                             /* switch 7 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                default:                            /* switch 7 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                }
            } else {
                switch ((s32) temp_r0_4) {          /* switch 8; irregular */
                default:                            /* switch 8 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    break;
                case 25:                            /* switch 8 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                case 26:                            /* switch 8 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                }
            }
            break;
        }
        if (temp_r3 == 0) {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x84) <= 0) {
                M2C_FIELD(arg0, s32 *, 0x74) = 8;
                temp_r0_5 = M2C_FIELD(arg0, u32 *, 0x34);
                if ((s32) temp_r0_5 < 0xA) {
                    switch ((s32) temp_r0_5) {      /* switch 9; irregular */
                    case 0:                         /* switch 9 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return;
                    default:                        /* switch 9 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        return;
                    }
                } else {
                    switch ((s32) temp_r0_5) {      /* switch 10; irregular */
                    default:                        /* switch 10 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return;
                    case 25:                        /* switch 10 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        return;
                    case 26:                        /* switch 10 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return;
                    }
                }
            } else if ((s32) ((s32) M2C_FIELD(arg0, s32 *, 0x80) / (s32) M2C_FIELD(arg0, s32 *, 0x7C)) < 5) {
                M2C_FIELD(arg0, s32 *, 0x74) = 8;
                temp_r0_6 = M2C_FIELD(arg0, u32 *, 0x34);
                if ((s32) temp_r0_6 < 0xA) {
                    switch ((s32) temp_r0_6) {      /* switch 11; irregular */
                    case 0:                         /* switch 11 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return;
                    default:                        /* switch 11 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        return;
                    }
                } else {
                    switch ((s32) temp_r0_6) {      /* switch 12; irregular */
                    default:                        /* switch 12 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return;
                    case 25:                        /* switch 12 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        return;
                    case 26:                        /* switch 12 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return;
                    }
                }
            }
        }
        break;
    case 9:                                         /* switch 1 */
        temp_r3_2 = fn_80153EA8((u32) M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x38, arg0 + 0x88);
        switch (temp_r3_2) {                        /* switch 13; irregular */
        case -3:                                    /* switch 13 */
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
        case -4:                                    /* switch 13 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0xCU;
            return;
        case -6:                                    /* switch 13 */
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
        case 0:                                     /* switch 13 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0xDU;
            return;
        default:                                    /* switch 13 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_9 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_9 < 0xA) {
                switch ((s32) temp_r0_9) {          /* switch 18; irregular */
                case 0:                             /* switch 18 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 18 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_9) {          /* switch 19; irregular */
                default:                            /* switch 19 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 19 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 19 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        }
        break;
    case 12:                                        /* switch 1 */
        temp_r3_3 = fn_801551DC((u32) M2C_FIELD(arg0, s32 *, 0x6C), (u32) &lbl_80385774);
        switch (temp_r3_3) {                        /* switch 20; irregular */
        case -3:                                    /* switch 20 */
            M2C_FIELD(arg0, s32 *, 0x74) = 1;
            temp_r0_10 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_10 < 0xA) {
                switch ((s32) temp_r0_10) {         /* switch 21; irregular */
                case 1:                             /* switch 21 */
                    break;
                case 0:                             /* switch 21 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                default:                            /* switch 21 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                }
            } else {
                switch ((s32) temp_r0_10) {         /* switch 22; irregular */
                default:                            /* switch 22 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    break;
                case 25:                            /* switch 22 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                case 26:                            /* switch 22 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                }
            }
            break;
        case 0:                                     /* switch 20 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0xAU;
            break;
        default:                                    /* switch 20 */
        case -2:                                    /* switch 20 */
        case -128:                                  /* switch 20 */
            M2C_FIELD(arg0, s32 *, 0x74) = 1;
            temp_r0_11 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_11 < 0xA) {
                switch ((s32) temp_r0_11) {         /* switch 23; irregular */
                case 1:                             /* switch 23 */
                    break;
                case 0:                             /* switch 23 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                default:                            /* switch 23 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                }
            } else {
                switch ((s32) temp_r0_11) {         /* switch 24; irregular */
                default:                            /* switch 24 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    break;
                case 25:                            /* switch 24 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                case 26:                            /* switch 24 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                }
            }
            break;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            return;
        }
        break;
    case 10:                                        /* switch 1 */
        CARDCreateAsync(M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x38, M2C_FIELD(arg0, s32 *, 0x7C) * 5, arg0 + 0x88, NULL);
        M2C_FIELD(arg0, s32 *, 0x74) = 9;
        M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        M2C_FIELD(arg0, u32 *, 0x34) = 0xBU;
        return;
    case 11:                                        /* switch 1 */
        temp_r3_4 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) &jumptable_80262360);
        switch (temp_r3_4) {                        /* switch 25; irregular */
        case -3:                                    /* switch 25 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_12 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_12 < 0xA) {
                switch ((s32) temp_r0_12) {         /* switch 26; irregular */
                case 0:                             /* switch 26 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 26 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_12) {         /* switch 27; irregular */
                default:                            /* switch 27 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 27 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 27 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case -1:                                    /* switch 25 */
            M2C_FIELD(arg0, s32 *, 0x74) = 9;
            M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
            return;
        case -7:                                    /* switch 25 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_13 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_13 < 0xA) {
                switch ((s32) temp_r0_13) {         /* switch 28; irregular */
                case 0:                             /* switch 28 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 28 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_13) {         /* switch 29; irregular */
                default:                            /* switch 29 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 29 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 29 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case -8:                                    /* switch 25 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_14 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_14 < 0xA) {
                switch ((s32) temp_r0_14) {         /* switch 30; irregular */
                case 0:                             /* switch 30 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 30 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_14) {         /* switch 31; irregular */
                default:                            /* switch 31 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 31 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 31 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case -9:                                    /* switch 25 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_15 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_15 < 0xA) {
                switch ((s32) temp_r0_15) {         /* switch 32; irregular */
                case 0:                             /* switch 32 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 32 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_15) {         /* switch 33; irregular */
                default:                            /* switch 33 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 33 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 33 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case -5:                                    /* switch 25 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_16 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_16 < 0xA) {
                switch ((s32) temp_r0_16) {         /* switch 34; irregular */
                case 0:                             /* switch 34 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 34 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_16) {         /* switch 35; irregular */
                default:                            /* switch 35 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 35 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 35 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case 0:                                     /* switch 25 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x10U;
            return;
        default:                                    /* switch 25 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_17 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_17 < 0xA) {
                switch ((s32) temp_r0_17) {         /* switch 36; irregular */
                case 0:                             /* switch 36 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 36 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_17) {         /* switch 37; irregular */
                default:                            /* switch 37 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 37 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 37 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        }
        break;
    case 13:                                        /* switch 1 */
        fn_8012C7F4((s32) arg0, 0x10);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0x12) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            return;
        }
        break;
    case 16:                                        /* switch 1 */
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
        CARDWriteAsync(arg0 + 0x88, M2C_FIELD(arg0, s32 *, 0x58), M2C_FIELD(arg0, s32 *, 0x5C), 0, 0);
        M2C_FIELD(arg0, s32 *, 0x74) = 9;
        M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        M2C_FIELD(arg0, u32 *, 0x34) = 0x11U;
        return;
    case 17:                                        /* switch 1 */
        temp_r3_5 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) &jumptable_80262360);
        switch (temp_r3_5) {                        /* switch 38; irregular */
        case -3:                                    /* switch 38 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_18 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_18 < 0xA) {
                switch ((s32) temp_r0_18) {         /* switch 39; irregular */
                case 0:                             /* switch 39 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 39 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_18) {         /* switch 40; irregular */
                default:                            /* switch 40 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 40 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 40 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case -1:                                    /* switch 38 */
            M2C_FIELD(arg0, s32 *, 0x74) = 9;
            M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
            return;
        case -5:                                    /* switch 38 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_19 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_19 < 0xA) {
                switch ((s32) temp_r0_19) {         /* switch 41; irregular */
                case 0:                             /* switch 41 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 41 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_19) {         /* switch 42; irregular */
                default:                            /* switch 42 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 42 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 42 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case -4:                                    /* switch 38 */
        case -14:                                   /* switch 38 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_20 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_20 < 0xA) {
                switch ((s32) temp_r0_20) {         /* switch 43; irregular */
                case 0:                             /* switch 43 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 43 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_20) {         /* switch 44; irregular */
                default:                            /* switch 44 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 44 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 44 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case 0:                                     /* switch 38 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0;
            M2C_FIELD(arg0, u32 *, 0x34) = 0x12U;
            return;
        default:                                    /* switch 38 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_21 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_21 < 0xA) {
                switch ((s32) temp_r0_21) {         /* switch 45; irregular */
                case 0:                             /* switch 45 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 45 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_21) {         /* switch 46; irregular */
                default:                            /* switch 46 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 46 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 46 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        }
        break;
    case 18:                                        /* switch 1 */
        if (CARDSetStatusAsync(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, s32 *, 0x8C), arg0 + 0x9C, 0) != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0x13U;
            return;
        }
        break;
    case 19:                                        /* switch 1 */
        temp_r3_6 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) &jumptable_80262360);
        switch (temp_r3_6) {                        /* switch 47; irregular */
        case -3:                                    /* switch 47 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_22 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_22 < 0xA) {
                switch ((s32) temp_r0_22) {         /* switch 48; irregular */
                case 0:                             /* switch 48 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 48 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_22) {         /* switch 49; irregular */
                default:                            /* switch 49 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 49 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 49 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case -4:                                    /* switch 47 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_23 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_23 < 0xA) {
                switch ((s32) temp_r0_23) {         /* switch 50; irregular */
                case 0:                             /* switch 50 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 50 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_23) {         /* switch 51; irregular */
                default:                            /* switch 51 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 51 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 51 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case -5:                                    /* switch 47 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_24 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_24 < 0xA) {
                switch ((s32) temp_r0_24) {         /* switch 52; irregular */
                case 0:                             /* switch 52 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 52 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_24) {         /* switch 53; irregular */
                default:                            /* switch 53 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 53 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 53 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        case 0:                                     /* switch 47 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
            M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 2);
            return;
        default:                                    /* switch 47 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
            temp_r0_25 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_25 < 0xA) {
                switch ((s32) temp_r0_25) {         /* switch 54; irregular */
                case 0:                             /* switch 54 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 54 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_25) {         /* switch 55; irregular */
                default:                            /* switch 55 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 55 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 55 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        }
        break;
    case 25:                                        /* switch 1 */
        temp_r3_7 = CARDClose(arg0 + 0x88);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
            switch (temp_r3_7) {                    /* switch 56; irregular */
            case -2:                                /* switch 56 */
            case -128:                              /* switch 56 */
                break;
            case 0:                                 /* switch 56 */
            case -3:                                /* switch 56 */
                M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                break;
            }
        }
        if (temp_r3_7 != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
            return;
        }
        break;
    case 26:                                        /* switch 1 */
        temp_r3_8 = fn_801531A4((u32) M2C_FIELD(arg0, s32 *, 0x6C));
        switch (temp_r3_8) {                        /* switch 57; irregular */
        case 0:                                     /* switch 57 */
        case -3:                                    /* switch 57 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return;
        default:                                    /* switch 57 */
        case -2:                                    /* switch 57 */
        case -128:                                  /* switch 57 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return;
        }
        break;
    default:                                        /* switch 1 */
        if (M2C_FIELD(arg0, s32 *, 0x10C) & 2) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0xA;
            temp_r0_26 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_26 < 0xA) {
                switch ((s32) temp_r0_26) {         /* switch 58; irregular */
                case 1:                             /* switch 58 */
                    break;
                case 0:                             /* switch 58 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                default:                            /* switch 58 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                }
            } else {
                switch ((s32) temp_r0_26) {         /* switch 59; irregular */
                default:                            /* switch 59 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    break;
                case 25:                            /* switch 59 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                case 26:                            /* switch 59 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                }
            }
            M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - lbl_80385B08);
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
