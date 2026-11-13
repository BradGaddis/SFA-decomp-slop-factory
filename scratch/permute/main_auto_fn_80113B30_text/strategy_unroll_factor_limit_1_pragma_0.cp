#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800317AC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" f32 lbl_80385B00;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A4D8;
extern "C" const f32 lbl_8038A4DC;
extern "C" f32 lbl_8038A52C;
extern "C" f32 lbl_8038A530;
extern "C" const f32 lbl_8038A534;
extern "C" const f32 lbl_8038A538;
extern "C" const f32 lbl_8038A53C;
extern "C" const f32 lbl_8038A540;
extern "C" f32 lbl_8038A544;
extern "C" f32 lbl_8038A548;
extern "C" f32 lbl_8038A54C;
extern "C" const f32 lbl_8038A550;

    extern M2C_UNK jumptable_8025F564;
    extern M2C_UNK jumptable_8025F548;
extern "C" u32 fn_80113B30(u32 arg0) {
    M2C_UNK *var_r3;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_ret;
    s32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r3;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_12;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;

    var_r3 = &lbl_802A2B60;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x90);
        if (temp_r0 != 2) {
            if (temp_r0 < 2) {
                if (temp_r0 < 1) {
                    return (u32) &lbl_802A2B60;
                }
                temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x98);
                if (temp_r0_2 <= 6U) {
                    var_r3 = &jumptable_8025F548;
                    switch (temp_r0_2) {            /* switch 2 */
                    case 0:                         /* switch 2 */
                        if ((s32) M2C_FIELD(arg0, s32 *, 0x9C) == 0) {
                            M2C_FIELD(arg0, f32 *, 0xA0) = (f32) M2C_FIELD(arg0, f32 *, 0xA4);
                            M2C_FIELD(arg0, s32 *, 0x9C) = 1;
                        }
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) - lbl_80385B08);
                        ((s32)0);
                        if (M2C_FIELD(arg0, f32 *, 0xA0) == lbl_8038A4D8) {
                            temp_r3_7 = M2C_FIELD(arg0, u32 *, 0x98) + 1;
                            M2C_FIELD(arg0, u32 *, 0x98) = temp_r3_7;
                            M2C_FIELD(arg0, s32 *, 0x9C) = 0;
                            return temp_r3_7;
                        }
                        /* Duplicate return node #71. Try simplifying control flow for better match */
                        return (u32) var_r3;
                    case 1:                         /* switch 2 */
                        if ((s32) M2C_FIELD(arg0, s32 *, 0x9C) == 0) {
                            M2C_FIELD(arg0, f32 *, 0xA8) = (f32) lbl_8038A530;
                            M2C_FIELD(arg0, f32 *, 0xAC) = (f32) lbl_8038A53C;
                            M2C_FIELD(arg0, f32 *, 0xB0) = (f32) lbl_8038A53C;
                            M2C_FIELD(arg0, f32 *, 0xB4) = (f32) lbl_8038A540;
                            M2C_FIELD(arg0, f32 *, 0xB8) = (f32) lbl_8038A540;
                            M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A4D8;
                            M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_8038A4D8;
                            M2C_FIELD(arg0, s32 *, 0x9C) = 1;
                        }
                        temp_ret = fn_800317AC(0x44C, (s32) &lbl_802A2B60, ((s32)0), ((s32)0));
                        var_r3 = (*( M2C_UNK * *)(void *)&(temp_ret));
                        M2C_FIELD(arg0, f32 *, 0xA8) = temp_ret;
                        ((s32)0);
                        if (M2C_FIELD(arg0, f32 *, 0xA8) == lbl_8038A544) {
                            M2C_FIELD(arg0, f32 *, 0xA8) = (f32) lbl_8038A544;
                            temp_r3_8 = M2C_FIELD(arg0, u32 *, 0x98) + 1;
                            M2C_FIELD(arg0, u32 *, 0x98) = temp_r3_8;
                            M2C_FIELD(arg0, s32 *, 0x9C) = 0;
                            return temp_r3_8;
                        }
                        /* Duplicate return node #71. Try simplifying control flow for better match */
                        return (u32) var_r3;
                    case 2:                         /* switch 2 */
                        M2C_FIELD(arg0, f32 *, 0xB4) = (f32) -((lbl_8038A548 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xB4));
                        M2C_FIELD(arg0, f32 *, 0xBC) = (f32) ((lbl_8038A54C * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0xBC));
                        ((s32)0);
                        if (M2C_FIELD(arg0, f32 *, 0xB4) == lbl_8038A4DC) {
                            M2C_FIELD(arg0, f32 *, 0xB4) = (f32) lbl_8038A4DC;
                            M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A4DC;
                            temp_r3_9 = M2C_FIELD(arg0, u32 *, 0x98);
                            M2C_FIELD(arg0, u32 *, 0x98) = (u32) (temp_r3_9 + 1);
                            return temp_r3_9;
                        }
                        /* Duplicate return node #71. Try simplifying control flow for better match */
                        return (u32) var_r3;
                    case 3:                         /* switch 2 */
                        if ((s32) M2C_FIELD(arg0, s32 *, 0x9C) == 0) {
                            M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A550;
                            M2C_FIELD(arg0, s32 *, 0x9C) = 1;
                        }
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) - lbl_80385B08);
                        ((s32)0);
                        if (M2C_FIELD(arg0, f32 *, 0xA0) == lbl_8038A4D8) {
                            temp_r3_10 = M2C_FIELD(arg0, u32 *, 0x98) + 1;
                            M2C_FIELD(arg0, u32 *, 0x98) = temp_r3_10;
                            M2C_FIELD(arg0, s32 *, 0x9C) = 0;
                            return temp_r3_10;
                        }
                        /* Duplicate return node #71. Try simplifying control flow for better match */
                        return (u32) var_r3;
                    case 4:                         /* switch 2 */
                        M2C_FIELD(arg0, f32 *, 0xB8) = (f32) -((lbl_8038A548 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xB8));
                        M2C_FIELD(arg0, f32 *, 0xC0) = (f32) ((lbl_8038A54C * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0xC0));
                        ((s32)0);
                        if (M2C_FIELD(arg0, f32 *, 0xB8) == lbl_8038A4DC) {
                            M2C_FIELD(arg0, f32 *, 0xB8) = (f32) lbl_8038A4DC;
                            M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_8038A4DC;
                            temp_r3_11 = M2C_FIELD(arg0, u32 *, 0x98);
                            M2C_FIELD(arg0, u32 *, 0x98) = (u32) (temp_r3_11 + 1);
                            return temp_r3_11;
                        }
                        /* Duplicate return node #71. Try simplifying control flow for better match */
                        return (u32) var_r3;
                    case 5:                         /* switch 2 */
                        if ((s32) M2C_FIELD(arg0, s32 *, 0x9C) == 0) {
                            M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A534;
                            M2C_FIELD(arg0, s32 *, 0x9C) = 1;
                        }
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) - lbl_80385B08);
                        ((s32)0);
                        if (M2C_FIELD(arg0, f32 *, 0xA0) == lbl_8038A4D8) {
                            M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A4DC;
                            temp_r3_12 = M2C_FIELD(arg0, u32 *, 0x98);
                            M2C_FIELD(arg0, u32 *, 0x98) = (u32) (temp_r3_12 + 1);
                            return temp_r3_12;
                        }
                        /* Duplicate return node #71. Try simplifying control flow for better match */
                        return (u32) var_r3;
                    case 6:                         /* switch 2 */
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) - lbl_80385B08);
                        ((s32)0);
                        if (M2C_FIELD(arg0, f32 *, 0xA0) == lbl_8038A4D8) {
                            M2C_FIELD(arg0, s32 *, 0x90) = 0;
                            M2C_FIELD(arg0, s32 *, 0x94) = 0;
                            M2C_FIELD(arg0, u32 *, 0x98) = 0U;
                            M2C_FIELD(arg0, s32 *, 0x9C) = 0;
                        }
                        M2C_FIELD(arg0, f32 *, 0xBC) = (f32) M2C_FIELD(arg0, f32 *, 0xA0);
                        return (u32) &jumptable_8025F548;
                    }
                } else {
                    /* Duplicate return node #71. Try simplifying control flow for better match */
                    return (u32) var_r3;
                }
            } else {
                if (temp_r0 < 4) {
                    temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x98);
                    if ((s32) temp_r0_3 != 2) {
                        if ((s32) temp_r0_3 < 2) {
                            if ((s32) temp_r0_3 != 0) {
                                if ((s32) temp_r0_3 < 0) {
                                    return (u32) &lbl_802A2B60;
                                }
                                M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) + lbl_80385B08);
                                ((s32)0);
                                if (M2C_FIELD(arg0, f32 *, 0xA0) == lbl_8038A534) {
                                    var_r3 = (M2C_UNK *) M2C_FIELD(arg0, u32 *, 0x98);
                                    M2C_FIELD(arg0, u32 *, 0x98) = (u32) (var_r3 + 1);
                                }
                                M2C_FIELD(arg0, f32 *, 0xBC) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) * lbl_8038A538);
                                return (u32) var_r3;
                            }
                            if ((s32) M2C_FIELD(arg0, s32 *, 0x9C) == 0) {
                                M2C_FIELD(arg0, f32 *, 0xA0) = (f32) M2C_FIELD(arg0, f32 *, 0xA4);
                                M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A4D8;
                                M2C_FIELD(arg0, s32 *, 0x9C) = 1;
                            }
                            M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) - lbl_80385B08);
                            ((s32)0);
                            if (M2C_FIELD(arg0, f32 *, 0xA0) == lbl_8038A4D8) {
                                temp_r3_6 = M2C_FIELD(arg0, u32 *, 0x98) + 1;
                                M2C_FIELD(arg0, u32 *, 0x98) = temp_r3_6;
                                M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A4D8;
                                M2C_FIELD(arg0, s32 *, 0x9C) = 0;
                                return temp_r3_6;
                            }
                            /* Duplicate return node #71. Try simplifying control flow for better match */
                            return (u32) var_r3;
                        }
                        if ((s32) temp_r0_3 != 4) {
                            if ((s32) temp_r0_3 < 4) {
                                goto block_66;
                            }
                            /* Duplicate return node #71. Try simplifying control flow for better match */
                            return (u32) var_r3;
                        }
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) - lbl_80385B08);
                        if (M2C_FIELD(arg0, f32 *, 0xA0) < lbl_8038A4D8) {
                            M2C_FIELD(arg0, s32 *, 0x90) = 0;
                            M2C_FIELD(arg0, s32 *, 0x94) = 0;
                            M2C_FIELD(arg0, u32 *, 0x98) = 0U;
                            M2C_FIELD(arg0, s32 *, 0x9C) = 0;
                        }
                        M2C_FIELD(arg0, f32 *, 0xBC) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) * lbl_8038A538);
                        /* Duplicate return node #71. Try simplifying control flow for better match */
                        return (u32) var_r3;
                    }
                    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A4D8;
                    M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A4DC;
                    var_r3 = (M2C_UNK *) M2C_FIELD(arg0, u32 *, 0x98);
                    M2C_FIELD(arg0, u32 *, 0x98) = (u32) (var_r3 + 1);
block_66:
                    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) + lbl_80385B08);
                    if (M2C_FIELD(arg0, f32 *, 0xA0) > lbl_8038A4DC) {
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A534;
                        temp_r3_5 = M2C_FIELD(arg0, u32 *, 0x98);
                        M2C_FIELD(arg0, u32 *, 0x98) = (u32) (temp_r3_5 + 1);
                        return temp_r3_5;
                    }
                    /* Duplicate return node #71. Try simplifying control flow for better match */
                    return (u32) var_r3;
                }
                /* Duplicate return node #71. Try simplifying control flow for better match */
                return (u32) var_r3;
            }
        } else {
            temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x98);
            if (temp_r0_4 <= 6U) {
                var_r3 = &jumptable_8025F564;
                switch (temp_r0_4) {                /* switch 1 */
                case 0:                             /* switch 1 */
                    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A4D8;
                    M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A4D8;
                    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_8038A4D8;
                    M2C_FIELD(arg0, s32 *, 0x9C) = 1;
                    M2C_FIELD(arg0, f32 *, 0xA8) = (f32) lbl_8038A4D8;
                    M2C_FIELD(arg0, f32 *, 0xB0) = (f32) lbl_8038A4D8;
                    var_r3 = (M2C_UNK *) M2C_FIELD(arg0, u32 *, 0x98);
                    M2C_FIELD(arg0, u32 *, 0x98) = (u32) (var_r3 + 1);
                    /* fallthrough */
                case 1:                             /* switch 1 */
                    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) + lbl_80385B08);
                    temp_f0 = M2C_FIELD(arg0, f32 *, 0xA0);
                    ((s32)0);
                    if (temp_f0 == lbl_8038A4DC) {
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A4D8;
                        M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_8038A4DC;
                        temp_r3 = M2C_FIELD(arg0, u32 *, 0x98);
                        M2C_FIELD(arg0, u32 *, 0x98) = (u32) (temp_r3 + 1);
                        return temp_r3;
                    }
                    M2C_FIELD(arg0, f32 *, 0xBC) = temp_f0;
                    return (u32) var_r3;
                case 2:                             /* switch 1 */
                    M2C_FIELD(arg0, f32 *, 0xA8) = (f32) ((lbl_8038A52C * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0xA8));
                    if (M2C_FIELD(arg0, f32 *, 0xA8) > lbl_8038A530) {
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A4D8;
                        temp_r3_2 = M2C_FIELD(arg0, u32 *, 0x98);
                        M2C_FIELD(arg0, u32 *, 0x98) = (u32) (temp_r3_2 + 1);
                        return temp_r3_2;
                    }
                    /* Duplicate return node #71. Try simplifying control flow for better match */
                    return (u32) var_r3;
                case 3:                             /* switch 1 */
                    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) + lbl_80385B08);
                    temp_f1 = M2C_FIELD(arg0, f32 *, 0xA0);
                    ((s32)0);
                    if (temp_f1 == lbl_8038A534) {
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A4D8;
                        M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_8038A4DC;
                        temp_r3_3 = M2C_FIELD(arg0, u32 *, 0x98);
                        M2C_FIELD(arg0, u32 *, 0x98) = (u32) (temp_r3_3 + 1);
                        return temp_r3_3;
                    }
                    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (temp_f1 * lbl_8038A538);
                    return (u32) &jumptable_8025F564;
                case 4:                             /* switch 1 */
                    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) + lbl_80385B08);
                    if (M2C_FIELD(arg0, f32 *, 0xA0) > lbl_8038A4DC) {
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A4DC;
                        temp_r3_4 = M2C_FIELD(arg0, u32 *, 0x98);
                        M2C_FIELD(arg0, u32 *, 0x98) = (u32) (temp_r3_4 + 1);
                        return temp_r3_4;
                    }
                    /* Duplicate return node #71. Try simplifying control flow for better match */
                    return (u32) var_r3;
                case 5:                             /* switch 1 */
                    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) - lbl_80385B08);
                    ((s32)0);
                    if (M2C_FIELD(arg0, f32 *, 0xA0) == lbl_8038A4D8) {
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A4D8;
                        M2C_FIELD(arg0, s32 *, 0x94) = 0;
                        var_r3 = (M2C_UNK *) M2C_FIELD(arg0, u32 *, 0x98);
                        M2C_FIELD(arg0, u32 *, 0x98) = (u32) (var_r3 + 1);
                    }
                    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) M2C_FIELD(arg0, f32 *, 0xA0);
                    return (u32) var_r3;
                case 6:                             /* switch 1 */
                    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (M2C_FIELD(arg0, f32 *, 0xA0) + lbl_80385B08);
                    ((s32)0);
                    if (M2C_FIELD(arg0, f32 *, 0xA0) == lbl_8038A4DC) {
                        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A4D8;
                        M2C_FIELD(arg0, s32 *, 0x90) = 0;
                        M2C_FIELD(arg0, u32 *, 0x98) = 0U;
                        M2C_FIELD(arg0, s32 *, 0x9C) = 0;
                        return (u32) &jumptable_8025F564;
                    }
                    /* Duplicate return node #71. Try simplifying control flow for better match */
                    return (u32) var_r3;
                }
            } else {
                /* Duplicate return node #71. Try simplifying control flow for better match */
                return (u32) var_r3;
            }
        }
    } else {
        return (u32) var_r3;
    }
}
