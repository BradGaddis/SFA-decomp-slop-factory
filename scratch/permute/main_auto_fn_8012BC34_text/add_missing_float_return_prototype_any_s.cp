#include "types.h"
extern u32 fn_8003CFD0(u32, u32);
extern u32 fn_801531A4(u32);
extern u32 fn_80153FC4(u32);
extern u32 fn_8001EBF4(s32);
extern u32 fn_801F6ED0(u32, u32, u32, s32, s32);
extern u32 fn_8014FA7C(s32, s32);
extern u32 jumptable_802623CC;
extern u32 fn_80154658(u32, u32, u32, u32, u32);
extern u32 fn_8012C7F4(u32, u32);
extern u32 fn_801551DC(u32, u32);
extern u32 fn_80153EA8(u32, u32, u32);
extern u32 fn_8012CB64(u32, u32);
extern u32 fn_8015276C(s32, s32);
extern u32 fn_8012CDF8(u32, u32);
extern u32 fn_80152F68(u32, u32, u32, u32);
extern u32 fn_8012D110(u32);
extern u32 fn_80152860(u32, u32, u32);

u32 memcpy(s32, void *, s32);                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80215BE4;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385774;
extern const f32 lbl_80385B08;
extern s32 lbl_80386470;
extern const f32 lbl_8038A92C;

u32 fn_8012BC34(u32 arg0) {
    s32 temp_r3;
    s32 temp_r3_5;
    s32 temp_r3_6;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_13;
    u32 temp_r0_14;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r4;
    u32 var_r28;
    u32 var_r29;
    u32 var_r3;
    u32 var_r3_2;
    u8 *var_r30;
    u8 *var_r31;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    switch (temp_r0) {                              /* switch 1 */
    case 1:                                         /* switch 1 */
        M2C_FIELD(arg0, u32 *, 0x6C) = 1U;
        temp_r3 = fn_80152860(M2C_FIELD(arg0, u32 *, 0x6C), arg0 + 0x78, arg0 + 0x7C);
        if (temp_r3 != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0U;
        }
        if (temp_r3 != 0) {
            return (u32) temp_r3;
        }
        M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 1);
        return (u32) temp_r3;
    case 0:                                         /* switch 1 */
        return fn_8012D110(arg0);
    case 2:                                         /* switch 1 */
        var_r3 = fn_80152F68(M2C_FIELD(arg0, u32 *, 0x6C), M2C_FIELD(arg0, u32 *, 0x108), 0U, 0U);
        if ((s32) var_r3 != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
            return var_r3;
        }
    case -1:                                        /* switch 2 */
        return var_r3;
    case 3:                                         /* switch 1 */
        return fn_8012CDF8(arg0, 6U);
    case 6:                                         /* switch 1 */
        var_r3 = fn_8015276C((s32) M2C_FIELD(arg0, u32 *, 0x6C), 0);
        if ((s32) var_r3 != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 7U;
            return var_r3;
        }
        /* Duplicate return node #286. Try simplifying control flow for better match */
        return var_r3;
    case 7:                                         /* switch 1 */
        return fn_8012CB64(arg0, 9U);
    case 9:                                         /* switch 1 */
        var_r3 = fn_80153EA8(M2C_FIELD(arg0, u32 *, 0x6C), arg0 + 0x38, arg0 + 0x88);
        switch ((s32) var_r3) {                     /* switch 2; irregular */
        case -3:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 1;
            temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_2 < 0xA) {
                if ((s32) temp_r0_2 != 1) {
                    if ((s32) temp_r0_2 < 1) {
                        if ((s32) temp_r0_2 < 0) {
                            return var_r3;
                        }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            if ((s32) temp_r0_2 != 0x1A) {
                if ((s32) temp_r0_2 < 0x1A) {
                    if ((s32) temp_r0_2 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case -4:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 7;
            temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_3 < 0xA) {
                if ((s32) temp_r0_3 != 1) {
                    if ((s32) temp_r0_3 < 1) {
                        if ((s32) temp_r0_3 < 0) {
                            return var_r3;
                        }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            if ((s32) temp_r0_3 != 0x1A) {
                if ((s32) temp_r0_3 < 0x1A) {
                    if ((s32) temp_r0_3 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case -6:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 5;
            temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_4 < 0xA) {
                if ((s32) temp_r0_4 != 1) {
                    if ((s32) temp_r0_4 < 1) {
                        if ((s32) temp_r0_4 < 0) {
                            return var_r3;
                        }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            if ((s32) temp_r0_4 != 0x1A) {
                if ((s32) temp_r0_4 < 0x1A) {
                    if ((s32) temp_r0_4 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case 0:                                     /* switch 2 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0xCU;
            return var_r3;
        default:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 1;
            temp_r0_5 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_5 < 0xA) {
                if ((s32) temp_r0_5 != 1) {
                    if ((s32) temp_r0_5 < 1) {
                        if ((s32) temp_r0_5 < 0) {
                            return var_r3;
                        }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            if ((s32) temp_r0_5 != 0x1A) {
                if ((s32) temp_r0_5 < 0x1A) {
                    if ((s32) temp_r0_5 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        }
        break;
    case 12:                                        /* switch 1 */
        var_r3 = fn_801551DC(M2C_FIELD(arg0, u32 *, 0x6C), (u32) &lbl_80385774);
        switch ((s32) var_r3) {                     /* switch 3; irregular */
        case -3:                                    /* switch 3 */
            M2C_FIELD(arg0, s32 *, 0x74) = 1;
            temp_r0_6 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_6 < 0xA) {
                if ((s32) temp_r0_6 != 1) {
                    if ((s32) temp_r0_6 < 1) {
                        if ((s32) temp_r0_6 < 0) {
                            return var_r3;
                        }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            if ((s32) temp_r0_6 != 0x1A) {
                if ((s32) temp_r0_6 < 0x1A) {
                    if ((s32) temp_r0_6 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case 0:                                     /* switch 3 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0xDU;
            return var_r3;
        default:                                    /* switch 3 */
        case -2:                                    /* switch 3 */
        case -128:                                  /* switch 3 */
            M2C_FIELD(arg0, s32 *, 0x74) = 1;
            temp_r0_7 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_7 < 0xA) {
                if ((s32) temp_r0_7 != 1) {
                    if ((s32) temp_r0_7 < 1) {
                        if ((s32) temp_r0_7 < 0) {
                            return var_r3;
                        }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            if ((s32) temp_r0_7 != 0x1A) {
                if ((s32) temp_r0_7 < 0x1A) {
                    if ((s32) temp_r0_7 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case -1:                                    /* switch 3 */
            return var_r3;
        }
        break;
    case 13:                                        /* switch 1 */
        return fn_8012C7F4(arg0, 0x14U);
    case 20:                                        /* switch 1 */
        fn_80154658(arg0 + 0x88, M2C_FIELD(arg0, u32 *, 0x58), M2C_FIELD(arg0, u32 *, 0x5C), 0U, 0U);
        M2C_FIELD(arg0, s32 *, 0x74) = 0xF;
        temp_r3_2 = M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        M2C_FIELD(arg0, u32 *, 0x34) = 0x15U;
        return temp_r3_2;
    case 21:                                        /* switch 1 */
        var_r3 = fn_8014FA7C((s32) M2C_FIELD(arg0, u32 *, 0x6C), (s32) &jumptable_802623CC);
        switch ((s32) var_r3) {                     /* switch 4; irregular */
        case -3:                                    /* switch 4 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0x11;
            temp_r0_8 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_8 < 0xA) {
                if ((s32) temp_r0_8 != 1) {
                    if ((s32) temp_r0_8 < 1) {
                        if ((s32) temp_r0_8 < 0) {
                            return var_r3;
                        }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            if ((s32) temp_r0_8 != 0x1A) {
                if ((s32) temp_r0_8 < 0x1A) {
                    if ((s32) temp_r0_8 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case -1:                                    /* switch 4 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xF;
            return M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        case -4:                                    /* switch 4 */
            M2C_FIELD(arg0, s32 *, 0x74) = 7;
            temp_r0_9 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_9 < 0xA) {
                if ((s32) temp_r0_9 != 1) {
                    if ((s32) temp_r0_9 < 1) {
                        if ((s32) temp_r0_9 < 0) {
                            return var_r3;
                        }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            if ((s32) temp_r0_9 != 0x1A) {
                if ((s32) temp_r0_9 < 0x1A) {
                    if ((s32) temp_r0_9 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case -14:                                   /* switch 4 */
        case -11:                                   /* switch 4 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0x11;
            temp_r0_10 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_10 < 0xA) {
                if ((s32) temp_r0_10 != 1) {
                    if ((s32) temp_r0_10 < 1) {
                        if ((s32) temp_r0_10 < 0) {
                            return var_r3;
                        }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            if ((s32) temp_r0_10 != 0x1A) {
                if ((s32) temp_r0_10 < 0x1A) {
                    if ((s32) temp_r0_10 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case 0:                                     /* switch 4 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0;
            M2C_FIELD(arg0, u32 *, 0x34) = 0x16U;
            return 0U;
        default:                                    /* switch 4 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0x11;
            temp_r0_11 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_11 < 0xA) {
                if ((s32) temp_r0_11 != 1) {
                    if ((s32) temp_r0_11 < 1) {
                        if ((s32) temp_r0_11 < 0) {
                            return var_r3;
                        }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            if ((s32) temp_r0_11 != 0x1A) {
                if ((s32) temp_r0_11 < 0x1A) {
                    if ((s32) temp_r0_11 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        }
        break;
    case 22:                                        /* switch 1 */
        temp_r4 = M2C_FIELD(arg0, u32 *, 0x58);
        temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x64) + 0x2027;
        var_r31 = (unsigned char *)(temp_r4 + 0x2000);
        var_r29 = M2C_FIELD(temp_r4, u32 *, 0x200C);
        var_r28 = *(var_r31 + (((temp_r3_6 / 8192) << 0xD) + 0xC));
        if ((var_r29 == 0U) && ((u32) (var_r28 + 0x10000) == -1U)) {
            var_r29 = 2U;
            var_r28 = 1U;
        }
        if ((var_r29 >= var_r28) != 0) {
            var_r30 = var_r31 + ((temp_r3_6 / 8192) << 0xD);
        } else {
            var_r30 = var_r31;
            var_r31 += (temp_r3_6 / 8192) << 0xD;
        }
        lbl_80386470 = M2C_FIELD(var_r31, s32 *, 0xC);
        if (fn_801F6ED0((u32) (var_r31 + 4), (u32) &lbl_80215BE4, 8U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)) != 0) {
            var_r3_2 = 0;
        } else {
            var_r3_2 = fn_8001EBF4(M2C_FIELD(var_r31, s32 *, 0x10) + 0x10);
        }
        if ((var_r3_2 != (u32) M2C_FIELD(var_r31, u32 *, 0)) || (fn_801F6ED0((u32) (var_r31 + 4), (u32) &lbl_80215BE4, 8U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)) != 0)) {
            lbl_80386470 = M2C_FIELD(var_r30, s32 *, 0xC);
            var_r3 = fn_801F6ED0((u32) (var_r30 + 4), (u32) &lbl_80215BE4, 8U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
            if ((s32) !var_r3) {
                var_r3 = fn_8001EBF4(M2C_FIELD(var_r30, s32 *, 0x10) + 0x10);
                if ((var_r3 == (u32) M2C_FIELD(var_r30, u32 *, 0)) && ((var_r29 != 0U) || (var_r28 != 0U))) {
                    temp_r3_4 = memcpy(M2C_FIELD(arg0, s32 *, 0x60), var_r30 + 0x14, M2C_FIELD(var_r30, s32 *, 0x10));
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 2);
                    return temp_r3_4;
                }
            }
            M2C_FIELD(arg0, s32 *, 0x74) = 0x12;
            temp_r0_12 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_12 < 0xA) {
                if ((s32) temp_r0_12 != 1) {
                    if ((s32) temp_r0_12 < 1) {
                        if ((s32) temp_r0_12 < 0) {
                            return var_r3;
                        }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            if ((s32) temp_r0_12 != 0x1A) {
                if ((s32) temp_r0_12 < 0x1A) {
                    if ((s32) temp_r0_12 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        return var_r3;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    return var_r3;
                }
                /* Duplicate return node #286. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        }
        temp_r3_3 = memcpy(M2C_FIELD(arg0, s32 *, 0x60), var_r31 + 0x14, M2C_FIELD(var_r31, s32 *, 0x10));
        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
        M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 2);
        return temp_r3_3;
    case 25:                                        /* switch 1 */
        var_r3 = fn_80153FC4(arg0 + 0x88);
        if (((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) && ((s32) var_r3 != -2)) {
            switch ((s32) var_r3) {                 /* switch 5; irregular */
            case -128:                              /* switch 5 */
                break;
            case -3:                                /* switch 5 */
                M2C_FIELD(arg0, s32 *, 0x74) = 1;
                temp_r0_13 = M2C_FIELD(arg0, u32 *, 0x34);
                if ((s32) temp_r0_13 < 0xA) {
                    switch ((s32) temp_r0_13) {     /* switch 6; irregular */
                    case 1:                         /* switch 6 */
                        break;
                    case 0:                         /* switch 6 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        break;
                    default:                        /* switch 6 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        break;
                    }
                } else {
                    switch ((s32) temp_r0_13) {     /* switch 7; irregular */
                    default:                        /* switch 7 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                        break;
                    case 25:                        /* switch 7 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                        break;
                    case 26:                        /* switch 7 */
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                        break;
                    }
                }
                break;
            case 0:                                 /* switch 5 */
                M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                break;
            }
        }
        if ((s32) var_r3 != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
            return var_r3;
        }
        /* Duplicate return node #286. Try simplifying control flow for better match */
        return var_r3;
    case 26:                                        /* switch 1 */
        temp_r3_5 = fn_801531A4(M2C_FIELD(arg0, u32 *, 0x6C));
        switch (temp_r3_5) {                        /* switch 8; irregular */
        case 0:                                     /* switch 8 */
        case -3:                                    /* switch 8 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return (u32) temp_r3_5;
        default:                                    /* switch 8 */
        case -2:                                    /* switch 8 */
        case -128:                                  /* switch 8 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return (u32) temp_r3_5;
        case -1:                                    /* switch 8 */
            return (u32) temp_r3_5;
        }
        break;
    default:                                        /* switch 1 */
        if (M2C_FIELD(arg0, s32 *, 0x10C) & 2) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0x10;
            temp_r0_14 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_14 < 0xA) {
                switch ((s32) temp_r0_14) {         /* switch 9; irregular */
                case 1:                             /* switch 9 */
                    break;
                case 0:                             /* switch 9 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                default:                            /* switch 9 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                }
            } else {
                switch ((s32) temp_r0_14) {         /* switch 10; irregular */
                default:                            /* switch 10 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                    break;
                case 25:                            /* switch 10 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                    break;
                case 26:                            /* switch 10 */
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                    break;
                }
            }
            var_r3 = M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x110) == lbl_8038A92C) {
                return fn_8003CFD0((u32) &lbl_802B2900, arg0);
            }
            /* Duplicate return node #286. Try simplifying control flow for better match */
            return var_r3;
        }
        M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
        /* Duplicate return node #286. Try simplifying control flow for better match */
        return var_r3;
    }
}
