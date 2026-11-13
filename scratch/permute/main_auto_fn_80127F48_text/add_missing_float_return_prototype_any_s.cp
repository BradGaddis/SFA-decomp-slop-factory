#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u32 fn_8003CFD0(u32, u32);
extern "C" u32 fn_801531A4(u32);
extern "C" u32 fn_80153FC4(u32);
extern "C" u32 fn_8014FA7C(s32, s32);
extern "C" u32 jumptable_802621B0;
extern "C" u32 fn_80154C04(u32, u32, u32);
extern "C" u32 fn_80153EA8(u32, u32, u32);
extern "C" u32 fn_8012CB64(u32, u32);
extern "C" u32 fn_8015276C(s32, s32);
extern "C" u32 fn_8012CDF8(u32, u32);
extern "C" u32 fn_80152F68(u32, u32, u32, u32);
extern "C" u32 fn_8012D110(u32);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A92C;

extern "C" u32 fn_80127F48(u32 arg0) {
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 b0;
    u32 var_r3;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    switch (temp_r0) {                              /* switch 1 */
    case 0:                                         /* switch 1 */
        var_r3 = fn_8012D110(arg0);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0x15;
                }
        case 2:                                         /* switch 1 */
        var_r3 = fn_80152F68(M2C_FIELD(arg0, u32 *, 0x6C), M2C_FIELD(arg0, u32 *, 0x108), 0U, 0U);
        if ((s32) var_r3 != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
                }
        /* Duplicate return node #83. Try simplifying control flow for better match */
        case 3:                                         /* switch 1 */
        var_r3 = fn_8012CDF8(arg0, 6U);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0x15;
                }
        /* Duplicate return node #83. Try simplifying control flow for better match */
        case 6:                                         /* switch 1 */
        var_r3 = fn_8015276C((s32) M2C_FIELD(arg0, u32 *, 0x6C), 0);
        if ((s32) var_r3 != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 7U;
                }
        /* Duplicate return node #83. Try simplifying control flow for better match */
        case 7:                                         /* switch 1 */
        var_r3 = fn_8012CB64(arg0, 9U);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0x15;
                }
        /* Duplicate return node #83. Try simplifying control flow for better match */
        case 9:                                         /* switch 1 */
        var_r3 = fn_80153EA8(M2C_FIELD(arg0, u32 *, 0x6C), arg0 + 0x38, arg0 + 0x88);
        if ((s32) var_r3 == 0) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0x17U;
                }
        if ((s32) var_r3 == -4) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                }
        /* Duplicate return node #83. Try simplifying control flow for better match */
        case 23:                                        /* switch 1 */
        fn_80154C04(M2C_FIELD(arg0, u32 *, 0x6C), arg0 + 0x38, 0U);
        M2C_FIELD(arg0, s32 *, 0x74) = 0x13;
        temp_r3 = M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        M2C_FIELD(arg0, u32 *, 0x34) = 0x18U;
        return temp_r3;
    case 24:                                        /* switch 1 */
        var_r3 = fn_8014FA7C((s32) M2C_FIELD(arg0, u32 *, 0x6C), (s32) &jumptable_802621B0);
        switch ((s32) var_r3) {                     /* switch 2; irregular */
        case -1:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0x13;
            return M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        case -4:                                    /* switch 2 */
        case 0:                                     /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0;
            M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
            M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 2);
            return 0U;
        case -3:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0x15;
            temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_2 < 0xA) {
                if ((s32) temp_r0_2 != 1) {
                    if ((s32) temp_r0_2 < 1) {
                        if ((s32) temp_r0_2 < 0) {
                                                }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                                        }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                                }
                /* Duplicate return node #83. Try simplifying control flow for better match */
                        }
            if ((s32) temp_r0_2 != 0x1A) {
                if ((s32) temp_r0_2 < 0x1A) {
                    if ((s32) temp_r0_2 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                                        }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                                }
                /* Duplicate return node #83. Try simplifying control flow for better match */
                        }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                default:                                    /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x74) = 0x15;
            temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_3 < 0xA) {
                if ((s32) temp_r0_3 != 1) {
                    if ((s32) temp_r0_3 < 1) {
                        if ((s32) temp_r0_3 < 0) {
                                                }
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                                        }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                                }
                /* Duplicate return node #83. Try simplifying control flow for better match */
                        }
            if ((s32) temp_r0_3 != 0x1A) {
                if ((s32) temp_r0_3 < 0x1A) {
                    if ((s32) temp_r0_3 < 0x19) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
                                        }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                                }
                /* Duplicate return node #83. Try simplifying control flow for better match */
                        }
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
                }
        break;
    case 25:                                        /* switch 1 */
        var_r3 = fn_80153FC4(arg0 + 0x88);
        if ((s32) var_r3 != -1) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
                }
        /* Duplicate return node #83. Try simplifying control flow for better match */
        case 26:                                        /* switch 1 */
        var_r3 = fn_801531A4(M2C_FIELD(arg0, u32 *, 0x6C));
        if ((s32) var_r3 != -1) {
            temp_r3_2 = M2C_FIELD(arg0, u32 *, 0x34);
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_2 + 1);
            return temp_r3_2;
        }
        /* Duplicate return node #83. Try simplifying control flow for better match */
        default:                                        /* switch 1 */
        if (M2C_FIELD(arg0, s32 *, 0x10C) & 2) {
            M2C_FIELD(arg0, s32 *, 0x74) = 0x14;
            temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x34);
            if ((s32) temp_r0_4 < 0xA) {
                switch ((s32) temp_r0_4) {          /* switch 3; irregular */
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
                switch ((s32) temp_r0_4) {          /* switch 4; irregular */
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
            var_r3 = M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x110) == lbl_8038A92C) {
                return fn_8003CFD0((u32) &lbl_802B2900, arg0);
            }
            /* Duplicate return node #83. Try simplifying control flow for better match */
                }
        M2C_FIELD(arg0, u32 (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
        /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
        /* Duplicate return node #83. Try simplifying control flow for better match */
        }
}
