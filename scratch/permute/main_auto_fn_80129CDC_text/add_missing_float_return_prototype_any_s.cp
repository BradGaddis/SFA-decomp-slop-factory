#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u32 fn_8003CFD0(u32, u32);
extern "C" u32 fn_801531A4(u32);
extern "C" u32 fn_801539EC(s32, s32);
extern "C" u32 fn_8014FA7C(s32, s32);
extern "C" u32 jumptable_802622F4;
extern "C" u32 fn_80152F68(u32, u32, u32, u32);
extern "C" u32 fn_8012D110(u32);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" const f32 lbl_80385B08;
extern "C" const f32 lbl_8038A92C;

extern "C" u32 fn_80129CDC(u32 arg0) {
    s32 temp_r3_2;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r3;
    u32 var_r3;
    u32 b0;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    switch (temp_r0) {                              /* switch 1 */
    case 0:                                         /* switch 1 */
        var_r3 = fn_8012D110(arg0);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0xE;
            return var_r3;
        }
    case -1:                                        /* switch 2 */
        return var_r3;
    case 2:                                         /* switch 1 */
        var_r3 = fn_80152F68(M2C_FIELD(arg0, u32 *, 0x6C), M2C_FIELD(arg0, u32 *, 0x108), 0U, 0U);
        if ((s32) var_r3 != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
            return var_r3;
        }
        /* Duplicate return node #148. Try simplifying control flow for better match */
        return var_r3;
    case 3:                                         /* switch 1 */
        var_r3 = fn_8014FA7C((s32) M2C_FIELD(arg0, u32 *, 0x6C), (s32) &jumptable_802622F4);
        switch ((s32) var_r3) {                     /* switch 2; irregular */
        case -2:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xE;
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case -3:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xE;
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case -5:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xE;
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case 0:                                     /* switch 2 */
        case -13:                                   /* switch 2 */
            M2C_FIELD(arg0, u32 *, 0x34) = 4U;
            return var_r3;
        default:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xE;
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        }
        break;
    case 4:                                         /* switch 1 */
        fn_801539EC((s32) M2C_FIELD(arg0, u32 *, 0x6C), 0);
        M2C_FIELD(arg0, s32 *, 0x74) = 0xC;
        temp_r3 = M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        M2C_FIELD(arg0, u32 *, 0x34) = 5U;
        return temp_r3;
    case 5:                                         /* switch 1 */
        var_r3 = fn_8014FA7C((s32) M2C_FIELD(arg0, u32 *, 0x6C), (s32) &jumptable_802622F4);
        switch ((s32) var_r3) {                     /* switch 3; irregular */
        case -1:                                    /* switch 3 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xC;
            return M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        case -3:                                    /* switch 3 */
        case -5:                                    /* switch 3 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xE;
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        case 0:                                     /* switch 3 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0;
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
            M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 2);
            return 0U;
        default:                                    /* switch 3 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0xE;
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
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
                /* Duplicate return node #148. Try simplifying control flow for better match */
                return var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return var_r3;
        }
        break;
    case 26:                                        /* switch 1 */
        temp_r3_2 = fn_801531A4(M2C_FIELD(arg0, u32 *, 0x6C));
        switch (temp_r3_2) {                        /* switch 4; irregular */
        case 0:                                     /* switch 4 */
        case -3:                                    /* switch 4 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return (u32) temp_r3_2;
        default:                                    /* switch 4 */
        case -2:                                    /* switch 4 */
        case -128:                                  /* switch 4 */
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
            return (u32) temp_r3_2;
        case -1:                                    /* switch 4 */
            return (u32) temp_r3_2;
        }
        break;
    default:                                        /* switch 1 */
        if (M2C_FIELD(arg0, s32 *, 0x10C) & 2) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0xD;
            temp_r0_8 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_8 < 0xA) {
                switch ((s32) temp_r0_8) {          /* switch 5; irregular */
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
                switch ((s32) temp_r0_8) {          /* switch 6; irregular */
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
            var_r3 = M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x110) == lbl_8038A92C) {
                return fn_8003CFD0((u32) &lbl_802B2900, arg0);
            }
            /* Duplicate return node #148. Try simplifying control flow for better match */
            return var_r3;
        }
        M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
        /* Duplicate return node #148. Try simplifying control flow for better match */
        return var_r3;
    }
}
