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
    u32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f64 __m2c_bw4;
    f64 __m2c_bw5;
    u32 __m2c_bw6;
    u8 *unksp14;
    u8 *unkspC;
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

    var_f1 = farg0;
    sp10 = (f64) farg1;
    temp_r4 = (*( u32 *)(void *)&(sp10));
    sp8 = (f64) var_f1;
    temp_r6 = temp_r4 & 0x7FFFFFFF;
    temp_r5 = (*( u32 *)(void *)&(sp8));
    temp_r7 = temp_r5 & 0x7FFFFFFF;
    if ((u32) (temp_r6 | ((u32) ((u32) unksp14 | -(u32) unksp14) >> 0x1FU)) > 0x7FF00000U) {
        goto block_2;
    }
    if ((u32) (temp_r7 | ((u32) ((u32) unkspC | -(u32) unkspC) >> 0x1FU)) <= 0x7FF00000U) {
        goto block_3;
    }
block_2:
    __m2c_bw1 = ((sp10 + sp8));
    return (*( u32 *)(void *)&__m2c_bw1);
block_3:
    if (((temp_r4 + 0xC0100000) | (u32) unksp14) != 0) {
        goto block_5;
    }
    __m2c_bw3 = (fn_801FF244(0x7FF00000U, temp_r4, var_f1, farg1));
    __m2c_bw2 = ((*( f32 *)(void *)&__m2c_bw3));
    return (*( u32 *)(void *)&__m2c_bw2);
block_5:
    temp_r31 = ((temp_r4 >> 0x1EU) & 2 & ~1) | (temp_r5 >> 0x1FU);
    if ((temp_r7 | (u32) unkspC) != 0) {
        goto block_15;
    }
    if (temp_r31 == 2) {
        goto block_13;
    }
    if (temp_r31 >= 2) {
        goto block_10;
    }
    if (temp_r31 >= 0) {
        goto block_63;
    }
    goto block_15;
block_10:
    if (temp_r31 >= 4) {
        goto block_15;
    }
    goto block_14;
block_13:
    return (*( u32 *)(void *)&(lbl_8038B238));
block_14:
    return (*( u32 *)(void *)&(lbl_8038B240));
block_15:
    if ((temp_r6 | (u32) unksp14) != 0) {
        goto block_19;
    }
    if ((s32) temp_r5 >= 0) {
        goto block_18;
    }
    return (*( u32 *)(void *)&(lbl_8038B248));
block_18:
    return (*( u32 *)(void *)&(lbl_8038B250));
block_19:
    if ((u32) (temp_r6 + 0x80100000) != 0U) {
        goto block_43;
    }
    if ((u32) (temp_r7 + 0x80100000) != 0U) {
        goto block_32;
    }
    if (temp_r31 == 2) {
        goto block_30;
    }
    if (temp_r31 >= 2) {
        goto block_26;
    }
    if (temp_r31 == 0) {
        goto block_28;
    }
    if (temp_r31 >= 0) {
        goto block_29;
    }
    goto block_43;
block_26:
    if (temp_r31 >= 4) {
        goto block_43;
    }
    goto block_31;
block_28:
    return (*( u32 *)(void *)&(lbl_8038B258));
block_29:
    return (*( u32 *)(void *)&(lbl_8038B260));
block_30:
    return (*( u32 *)(void *)&(lbl_8038B268));
block_31:
    return (*( u32 *)(void *)&(lbl_8038B270));
block_32:
    if (temp_r31 == 2) {
        goto block_41;
    }
    if (temp_r31 >= 2) {
        goto block_37;
    }
    if (temp_r31 == 0) {
        goto block_39;
    }
    if (temp_r31 >= 0) {
        goto block_40;
    }
    goto block_43;
block_37:
    if (temp_r31 >= 4) {
        goto block_43;
    }
    goto block_42;
block_39:
    return (*( u32 *)(void *)&(lbl_8038B278));
block_40:
    return (*( u32 *)(void *)&(lbl_8038B280));
block_41:
    return (*( u32 *)(void *)&(lbl_8038B238));
block_42:
    return (*( u32 *)(void *)&(lbl_8038B240));
block_43:
    if ((u32) (temp_r7 + 0x80100000) != 0U) {
        goto block_47;
    }
    if ((s32) temp_r5 >= 0) {
        goto block_46;
    }
    return (*( u32 *)(void *)&(lbl_8038B248));
block_46:
    return (*( u32 *)(void *)&(lbl_8038B250));
block_47:
    temp_r0 = (s32) (temp_r7 - temp_r6) >> 0x14;
    if (temp_r0 <= 0x3C) {
        goto block_49;
    }
    sp18 = lbl_8038B250;
    goto block_53;
block_49:
    if ((s32) temp_r4 >= 0) {
        goto block_52;
    }
    if (temp_r0 >= -0x3C) {
        goto block_52;
    }
    sp18 = lbl_8038B278;
    goto block_53;
block_52:
    __m2c_bw4 = (fn_801FF244(0x7FF00000U, temp_r4, fabs(sp8 / sp10), farg1));
    sp18 = (*( f64 *)(void *)&__m2c_bw4);
block_53:
    if (temp_r31 == 1) {
        goto block_60;
    }
    if (temp_r31 >= 1) {
        goto block_57;
    }
    if (temp_r31 >= 0) {
        goto block_59;
    }
    goto block_62;
block_57:
    if (temp_r31 >= 3) {
        goto block_62;
    }
    goto block_61;
block_59:
    return (*( u32 *)(void *)&(sp18));
block_60:
    sp18 = (*( s32 *)(void *)&(sp18)) ^ 0x80000000;
    __m2c_bw5 = ((*( f64 *)(void *)&(sp18)));
    return (*( u32 *)(void *)&__m2c_bw5);
block_61:
    __m2c_bw6 = ((lbl_8038B238 - (sp18 - lbl_8038B288)));
    return (*( u32 *)(void *)&__m2c_bw6);
block_62:
    var_f1 = (f32) ((sp18 - lbl_8038B288) - lbl_8038B238);
block_63:
    return (*( u32 *)(void *)&(var_f1));
}
