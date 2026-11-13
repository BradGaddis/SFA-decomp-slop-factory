#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f64 lbl_8038B238;
extern f64 lbl_8038B240;
extern const f64 lbl_8038B248;
extern f64 lbl_8038B250;
extern const f64 lbl_8038B258;
extern f64 lbl_8038B260;
extern const f64 lbl_8038B268;
extern const f64 lbl_8038B270;
extern const f64 lbl_8038B278;
extern f64 lbl_8038B280;
extern f64 lbl_8038B288;

u32 fn_801FCA0C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1) {
    u8 *unkspC;
    u8 *unksp14;
    f64 sp18;                                       /* compiler-managed */
    f64 sp10;
    f64 sp8;
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r31;
    s32 temp_r6;
    s32 temp_r7;
    u32 temp_r4;
    u32 temp_r5;

    *((s32 *) &var_f1) = farg0;
  temp_r4 = M2C_BITWISE(u32, sp10);
   sp10 = (f64) farg1;
    sp8 = (f64) var_f1;
    temp_r6 = temp_r4 & ~0x80000000;
  temp_r7 = temp_r5 & 0x7FFFFFFF;
     temp_r5 = M2C_BITWISE(u32, sp8);
    if (((u32) (temp_r6 | ((u32) ((u32) unksp14 | -(u32) unksp14) >> 0x1FU)) > 0x7FF00000U) || ((u32) (temp_r7 | ((u32) ((u32) unkspC | -(u32) unkspC) >> 0x1FU)) > 0x7FF00000U)) {
        return M2C_BITWISE(u32, (sp10 + sp8));
    }
    if (((temp_r4 + 0xC0100000) | (u32) unksp14) == 0) {
        return M2C_BITWISE(u32, M2C_BITWISE(f32, fn_801FF244(0x7FF00000U, temp_r4, var_f1, farg1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))));
    }
    temp_r31 = ((temp_r4 >> 0x1EU) & 2 & ~1) | (temp_r5 >> 0x1FU);
    if ((temp_r7 | (u32) unkspC) == 0) {
        if (temp_r31 != 2) {
            if (temp_r31 < 2) {
                if ((temp_r31 < 0) != 0) {
                    goto block_15;
                }
                /* Duplicate return node #63. Try simplifying control flow for better match */
                return M2C_BITWISE(u32, var_f1);
            }
            if (temp_r31 < 4) {
                return M2C_BITWISE(u32, lbl_8038B240);
            }
            goto block_15;
        }
        return M2C_BITWISE(u32, lbl_8038B238);
    }
block_15:
    if ((temp_r6 | (u32) unksp14) == 0) {
        if ((s32) temp_r5 < 0) {
            return M2C_BITWISE(u32, lbl_8038B248);
        }
        return M2C_BITWISE(u32, lbl_8038B250);
    }
    if ((u32) (temp_r6 + 0x80100000) == 0U) {
        if ((u32) (temp_r7 + 0x80100000) == 0U) {
            if (temp_r31 != 2) {
                if (temp_r31 < 2) {
                    if (temp_r31 != 0) {
                        if (temp_r31 < 0) {
                            goto block_43;
                        }
                        return M2C_BITWISE(u32, lbl_8038B260);
                    }
                    return M2C_BITWISE(u32, lbl_8038B258);
                }
                if (temp_r31 < 4) {
                    return M2C_BITWISE(u32, lbl_8038B270);
                }
                goto block_43;
            }
            return M2C_BITWISE(u32, lbl_8038B268);
        }
        if (temp_r31 != 2) {
            if (temp_r31 < 2) {
                if (temp_r31 != 0) {
                    if (temp_r31 < 0) {
                        goto block_43;
                    }
                    return M2C_BITWISE(u32, lbl_8038B280);
                }
                return M2C_BITWISE(u32, lbl_8038B278);
            }
            if (temp_r31 < 4) {
                return M2C_BITWISE(u32, lbl_8038B240);
            }
            goto block_43;
        }
        return M2C_BITWISE(u32, lbl_8038B238);
    }
block_43:
    if ((u32) (temp_r7 + 0x80100000) == 0U) {
        if ((s32) temp_r5 < 0) {
            return M2C_BITWISE(u32, lbl_8038B248);
        }
        return M2C_BITWISE(u32, lbl_8038B250);
    }
    temp_r0 = (s32) (temp_r7 - temp_r6) >> 0x14;
    if (temp_r0 > 0x3C) {
        *((s32 *) &sp18) = lbl_8038B250;
    } else if (((s32) temp_r4 < 0) && (temp_r0 < -0x3C)) {
        sp18 = lbl_8038B278;
    } else {
        sp18 = M2C_BITWISE(f64, fn_801FF244(0x7FF00000U, temp_r4, fabs(sp8 / sp10), farg1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    }
    if (temp_r31 != 1) {
        if (temp_r31 < 1) {
            if (temp_r31 < 0) {
                goto block_62;
            }
            return M2C_BITWISE(u32, sp18);
        }
        if (temp_r31 < 3) {
            return M2C_BITWISE(u32, (lbl_8038B238 - (sp18 - lbl_8038B288)));
        }
block_62:
        var_f1 = (f32) ((sp18 - lbl_8038B288) - lbl_8038B238);
        return M2C_BITWISE(u32, var_f1);
    }
    sp18 = M2C_BITWISE(s32, sp18) ^ 0x80000000;
    return M2C_BITWISE(u32, M2C_BITWISE(f64, sp18));
}
