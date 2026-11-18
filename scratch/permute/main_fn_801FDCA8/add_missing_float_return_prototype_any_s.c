#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021CC10;
__declspec(section ".data") extern M2C_UNK lbl_8021CD18;
extern const f64 lbl_8038B498;
extern const f64 lbl_8038B4A0;
extern const f64 lbl_8038B4A8;
extern f64 lbl_8038B4B0;
extern const f64 lbl_8038B4B8;
extern const f64 lbl_8038B4C0;
extern const f64 lbl_8038B4C8;
extern const f64 lbl_8038B4D0;
extern const f64 lbl_8038B4D8;
extern f64 lbl_8038B4E0;
extern f64 lbl_8038B4E8;

u32 fn_801FDCA8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK sp30;
    f64 sp28;
    f64 sp20;
    f64 sp18;
    f64 __m2c_bw1;
    f64 __m2c_bw2;
    u8 *unksp14;
    u8 *unkspC;
    f64 sp10;                                       /* compiler-managed */
    f64 sp8;
    M2C_UNK *var_r4;
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    f64 temp_f2_4;
    f64 temp_f2_5;
    f64 temp_f2_6;
    f64 temp_f2_7;
    f64 temp_f2_8;
    f64 temp_f3;
    f64 temp_f3_2;
    f64 temp_f3_3;
    f64 temp_f3_4;
    f64 temp_f4;
    f64 temp_f5;
    f64 var_f1;
    f64 var_f4;
    s32 temp_r31;
    s32 temp_r4;
    s32 temp_r6;
    s32 var_r3;
    u32 temp_r5;
    u32 var_r6;

    sp8 = (f64) farg0;
    temp_r31 = (*( s32 *)(void *)&(sp8));
    temp_r6 = temp_r31 & 0x7FFFFFFF;
    if (temp_r6 > 0x3FE921FB) {
        goto block_2;
    }
    M2C_FIELD(arg0, f64 *, 0) = (f64) farg0;
    M2C_FIELD(arg0, f64 *, 8) = (f64) lbl_8038B498;
    return 0U;
block_2:
    if (temp_r6 >= 0x4002D97C) {
        goto block_12;
    }
    if (temp_r31 <= 0) {
        goto block_8;
    }
  sp10 = temp_f2;
     temp_f2 = (f64) farg0 - lbl_8038B4A0;
    if ((u32) (temp_r6 + 0xC0070000) == 0x21FBU) {
        goto block_6;
    }
    M2C_FIELD(arg0, f64 *, 0) = (f64) (temp_f2 - lbl_8038B4A8);
    M2C_FIELD(arg0, f64 *, 8) = (f64) ((temp_f2 - M2C_FIELD(arg0, f64 *, 0)) - lbl_8038B4A8);
    goto block_7;
block_6:
    temp_f2_2 = temp_f2 - lbl_8038B4B0;
    sp10 = temp_f2_2;
    M2C_FIELD(arg0, f64 *, 0) = (f64) (temp_f2_2 - lbl_8038B4B8);
    M2C_FIELD(arg0, f64 *, 8) = (f64) ((temp_f2_2 - M2C_FIELD(arg0, f64 *, 0)) - lbl_8038B4B8);
block_7:
    return 1U;
block_8:
    temp_f2_3 = lbl_8038B4A0 + (f64) farg0;
    sp10 = temp_f2_3;
    if ((u32) (temp_r6 + 0xC0070000) == 0x21FBU) {
        goto block_10;
    }
    M2C_FIELD(arg0, f64 *, 0) = (f64) (lbl_8038B4A8 + temp_f2_3);
    M2C_FIELD(arg0, f64 *, 8) = (f64) (lbl_8038B4A8 + (temp_f2_3 - M2C_FIELD(arg0, f64 *, 0)));
    goto block_11;
block_10:
    temp_f2_4 = temp_f2_3 + lbl_8038B4B0;
    sp10 = temp_f2_4;
    M2C_FIELD(arg0, f64 *, 0) = (f64) (lbl_8038B4B8 + temp_f2_4);
    M2C_FIELD(arg0, f64 *, 8) = (f64) (lbl_8038B4B8 + (temp_f2_4 - M2C_FIELD(arg0, f64 *, 0)));
block_11:
    return -1U;
block_12:
    if (temp_r6 > 0x413921FB) {
        goto block_22;
    }
  var_r3 = (s32) ((lbl_8038B4C8 * temp_f4) + lbl_8038B4C0);
     temp_f4 = fabs(farg0);
    temp_f5 = (f64) var_r3;
    var_f4 = -((lbl_8038B4A0 * temp_f5) - temp_f4);
    var_f1 = lbl_8038B4A8 * temp_f5;
    if (var_r3 >= 0x20) {
        goto block_16;
    }
    if (temp_r6 == (s32) M2C_FIELD(((u8 *)&lbl_8021CD18 + (var_r3 * 4)), s32 *, -4)) {
        goto block_16;
    }
    M2C_FIELD(arg0, f64 *, 0) = (f64) (var_f4 - var_f1);
    goto block_19;
block_16:
    temp_r4 = temp_r6 >> 0x14;
    M2C_FIELD(arg0, f64 *, 0) = (f64) (var_f4 - var_f1);
    __m2c_bw1 = (M2C_FIELD(arg0, f64 *, 0));
    if ((s32) (temp_r4 - (((*( u32 *)(void *)&__m2c_bw1) >> 0x14U) & 0x7FF)) <= 0x10) {
        goto block_19;
    }
    temp_f3 = var_f4;
    temp_f2_5 = lbl_8038B4B0 * temp_f5;
    var_f4 -= temp_f2_5;
    var_f1 = (lbl_8038B4B8 * temp_f5) - ((temp_f3 - var_f4) - temp_f2_5);
    M2C_FIELD(arg0, f64 *, 0) = (f64) (var_f4 - var_f1);
    __m2c_bw2 = (M2C_FIELD(arg0, f64 *, 0));
    if ((s32) (temp_r4 - (((*( u32 *)(void *)&__m2c_bw2) >> 0x14U) & 0x7FF)) <= 0x31) {
        goto block_19;
    }
    temp_f2_6 = var_f4;
    temp_f3_2 = lbl_8038B4D0 * temp_f5;
    var_f4 -= temp_f3_2;
    var_f1 = (lbl_8038B4D8 * temp_f5) - ((temp_f2_6 - var_f4) - temp_f3_2);
    M2C_FIELD(arg0, f64 *, 0) = (f64) (var_f4 - var_f1);
block_19:
    M2C_FIELD(arg0, f64 *, 8) = (f64) ((var_f4 - M2C_FIELD(arg0, f64 *, 0)) - var_f1);
    if (temp_r31 >= 0) {
        goto block_29;
    }
    M2C_FIELD(arg0, f64 *, 0) = (f64) -M2C_FIELD(arg0, f64 *, 0);
    M2C_FIELD(arg0, f64 *, 8) = (f64) -M2C_FIELD(arg0, f64 *, 8);
    return (u32) -var_r3;
block_22:
    if (temp_r6 < 0x7FF00000) {
        goto block_24;
    }
    temp_f0 = (f64) farg0 - (f64) farg0;
    M2C_FIELD(arg0, f64 *, 8) = temp_f0;
    M2C_FIELD(arg0, f64 *, 0) = temp_f0;
    return 0U;
block_24:
    temp_r5 = (temp_r6 >> 0x14) - 0x416;
    unksp14 = unkspC;
    var_r4 = &sp30;
    var_r6 = 3;
    sp10 = temp_r6 - (temp_r5 << 0x14);
    temp_f3_3 = (*( f64 *)(void *)&(sp10));
    temp_f2_7 = (f64) (s32) temp_f3_3;
    sp18 = temp_f2_7;
    temp_f3_4 = lbl_8038B4E0 * (temp_f3_3 - temp_f2_7);
    sp10 = temp_f3_4;
    temp_f2_8 = (f64) (s32) temp_f3_4;
    sp20 = temp_f2_8;
    temp_f0_2 = lbl_8038B4E0 * (temp_f3_4 - temp_f2_8);
    sp10 = temp_f0_2;
    sp28 = temp_f0_2;
        goto block_29;
block_25:
    var_r4 -= 8;
    var_r6 -= 1;
loop_26:
    if ((f32) lbl_8038B498 == (f32) M2C_FIELD(var_r4, f64 *, -8)) {
        goto block_25;
    }
    /* add `extern f32 fn_801FE13C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_801FE13C((u32) &sp18, arg0, temp_r5, var_r6, 2U, (u32) &lbl_8021CC10, (f32) lbl_8038B498, (f32) temp_f2_8, (f32) temp_f3_4, (f32) lbl_8038B4E0, (f32) lbl_8038B4E8, ((s32)0));
    if (temp_r31 >= 0) {
    goto loop_26;
    }
    var_r3 = -var_r3;
    M2C_FIELD(arg0, f64 *, 0) = (f64) -M2C_FIELD(arg0, f64 *, 0);
    M2C_FIELD(arg0, f64 *, 8) = (f64) -M2C_FIELD(arg0, f64 *, 8);
block_29:
    return (u32) var_r3;
}
