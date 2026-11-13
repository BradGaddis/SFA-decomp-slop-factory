#include "types.h"




extern "C" M2C_UNK CARDMountAsync(M2C_UNK, void *, M2C_UNK, M2C_UNK);

extern "C" M2C_UNK CARDProbeEx(M2C_UNK, M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8012CB64(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8012CDF8(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8012D110(M2C_UNK);
extern "C" M2C_UNK fn_801531A4(M2C_UNK);
extern "C" M2C_UNK fn_80153EA8(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801551DC(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" M2C_UNK lbl_80385774;
extern "C" s32 lbl_8038B708;
extern "C" s32 lbl_8038B70C;

extern "C" void fn_80129420(u32 arg0) {
    s32 spC;
    s32 sp8;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_11;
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
        return;
    case 2:                                         /* switch 1 */
        if (CARDMountAsync(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, void **, 0x108), 0, 0) != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
            return;
        }
    case 1:                                         /* switch 3 */
    case 1:                                         /* switch 5 */
    case 1:                                         /* switch 7 */
    case 1:                                         /* switch 9 */
    case 1:                                         /* switch 12 */
    case 1:                                         /* switch 14 */
    case 1:                                         /* switch 16 */
        return;
    case 3:                                         /* switch 1 */
        fn_8012CDF8(arg0, 6U);
        return;
    case 6:                                         /* switch 1 */
        if (CARDCheckAsync(M2C_FIELD(arg0, s32 *, 0x6C), 0) != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 7U;
            return;
        }
        break;
    case 7:                                         /* switch 1 */
        fn_8012CB64((s32) arg0, 9);
        return;
    case 9:                                         /* switch 1 */
        temp_r3_2 = fn_80153EA8((u32) M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x38, arg0 + 0x88);
        switch (temp_r3_2) {                        /* switch 2; irregular */
        case -3:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 1;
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
        case -6:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 5;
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
        case 0:                                     /* switch 2 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0xCU;
            return;
        default:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 1;
            temp_r0_5 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_5 < 0xA) {
                switch ((s32) temp_r0_5) {          /* switch 9; irregular */
                case 0:                             /* switch 9 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                default:                            /* switch 9 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                }
            } else {
                switch ((s32) temp_r0_5) {          /* switch 10; irregular */
                default:                            /* switch 10 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    return;
                case 25:                            /* switch 10 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return;
                case 26:                            /* switch 10 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    return;
                }
            }
            break;
        }
        break;
    case 12:                                        /* switch 1 */
        sp8 = lbl_8038B708;
        spC = lbl_8038B70C;
        temp_r3_3 = fn_801551DC((u32) M2C_FIELD(arg0, s32 *, 0x6C), (u32) &sp8);
        switch (temp_r3_3) {                        /* switch 11; irregular */
        case -3:                                    /* switch 11 */
            M2C_FIELD(arg0, s32 *, 0x74) = 1;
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
        case 0:                                     /* switch 11 */
            if (memcmp(&lbl_80385774, &sp8, 8) != 0) {
                M2C_FIELD(arg0, s32 *, 0x74) = 0x21;
                temp_r0_7 = M2C_FIELD(arg0, u32 *, 0x34);
                if ((s32) temp_r0_7 < 0xA) {
                    switch ((s32) temp_r0_7) {      /* switch 14; irregular */
                    case 0:                         /* switch 14 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return;
                    default:                        /* switch 14 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        return;
                    }
                } else {
                    switch ((s32) temp_r0_7) {      /* switch 15; irregular */
                    default:                        /* switch 15 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return;
                    case 25:                        /* switch 15 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        return;
                    case 26:                        /* switch 15 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return;
                    }
                }
            } else {
                M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                return;
            }
            break;
        default:                                    /* switch 11 */
        case -2:                                    /* switch 11 */
        case -128:                                  /* switch 11 */
            M2C_FIELD(arg0, s32 *, 0x74) = 1;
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
            case -3:                                /* switch 18 */
                M2C_FIELD(arg0, s32 *, 0x74) = 1;
                temp_r0_9 = M2C_FIELD(arg0, u32 *, 0x34);
                if ((s32) temp_r0_9 < 0xA) {
                    switch ((s32) temp_r0_9) {      /* switch 19; irregular */
                    case 1:                         /* switch 19 */
                        break;
                    case 0:                         /* switch 19 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        break;
                    default:                        /* switch 19 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        break;
                    }
                } else {
                    switch ((s32) temp_r0_9) {      /* switch 20; irregular */
                    default:                        /* switch 20 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        break;
                    case 25:                        /* switch 20 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        break;
                    case 26:                        /* switch 20 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        break;
                    }
                }
                break;
            case 0:                                 /* switch 18 */
                M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                break;
            default:                                /* switch 18 */
            case -2:                                /* switch 18 */
            case -128:                              /* switch 18 */
                M2C_FIELD(arg0, s32 *, 0x74) = 1;
                temp_r0_10 = M2C_FIELD(arg0, u32 *, 0x34);
                if ((s32) temp_r0_10 < 0xA) {
                    switch ((s32) temp_r0_10) {     /* switch 21; irregular */
                    case 1:                         /* switch 21 */
                        break;
                    case 0:                         /* switch 21 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        break;
                    default:                        /* switch 21 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        break;
                    }
                } else {
                    switch ((s32) temp_r0_10) {     /* switch 22; irregular */
                    default:                        /* switch 22 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        break;
                    case 25:                        /* switch 22 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        break;
                    case 26:                        /* switch 22 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        break;
                    }
                }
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
        switch (temp_r3_5) {                        /* switch 23; irregular */
        case 0:                                     /* switch 23 */
        case -3:                                    /* switch 23 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return;
        default:                                    /* switch 23 */
        case -2:                                    /* switch 23 */
        case -128:                                  /* switch 23 */
            if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
                M2C_FIELD(arg0, s32 *, 0x74) = 1;
                temp_r0_11 = M2C_FIELD(arg0, u32 *, 0x34);
                if ((s32) temp_r0_11 < 0xA) {
                    switch ((s32) temp_r0_11) {     /* switch 24; irregular */
                    case 1:                         /* switch 24 */
                        break;
                    case 0:                         /* switch 24 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        break;
                    default:                        /* switch 24 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        break;
                    }
                } else {
                    switch ((s32) temp_r0_11) {     /* switch 25; irregular */
                    default:                        /* switch 25 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        break;
                    case 25:                        /* switch 25 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        break;
                    case 26:                        /* switch 25 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        break;
                    }
                }
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return;
        }
        break;
    default:                                        /* switch 1 */
        M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        break;
    }
}
