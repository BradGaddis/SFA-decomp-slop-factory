#include "types.h"

extern f32 fn_8003C370(f32, f32, f32, f32, f32);
extern f32 fn_8003C92C(f32, f32);
extern s32 fn_8003C9A4(s32, s32);
extern f32 fn_8015F068(s32);

__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 lbl_80227410[];
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern const f32 lbl_803876A8;
extern const f32 lbl_803876AC;
extern const f32 lbl_803876B4;
extern const f32 lbl_803876D0;
extern const f32 lbl_803876D4;
extern const f32 lbl_803876D8;

f32 fn_800456D8(u8 *arg0, f32 *arg1) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f30;
    f32 temp_f31;
    s32 var_r0;
    s32 var_r4;
    s32 temp_r0;
    s16 var_s0;
    u8 var_r5;
    u8 *temp_r3;
    u8 *temp_r6;

    if (M2C_FIELD(lbl_802A2B60, u16 *, 0x14A) & 0x20) {
        return lbl_803876A8;
    }
    var_r5 = M2C_FIELD(arg0, u8 *, 0x100);
    if (var_r5 > 1U) {
        return lbl_803876A8;
    }
    var_s0 = M2C_FIELD(arg0, s16 *, 0x264);
    if (var_s0 > 0x12C) {
        var_r4 = 0;
    } else if (var_s0 > 0x96) {
        var_r4 = 1;
    } else if (var_s0 > 0) {
        var_r4 = 2;
    } else {
        var_r4 = 3;
    }
    var_s0 = M2C_FIELD(arg0, s16 *, 0x266);
    if (var_s0 > 0x12C) {
        var_r0 = 0;
    } else if (var_s0 > 0x96) {
        var_r0 = 1;
    } else if (var_s0 > 0) {
        var_r0 = 2;
    } else {
        var_r0 = 3;
    }
  temp_f0 = M2C_FIELD(temp_r3, f32 *, var_r0 * 8);
     temp_r3 = lbl_80227410 + (var_r5 << 6);
    temp_r6 = temp_r3 + 4;
    temp_f2 = M2C_FIELD(temp_r3, f32 *, var_r4 * 8);
    temp_f1 = M2C_FIELD(temp_r6, f32 *, var_r0 * 8);
    temp_f3 = M2C_FIELD(temp_r6, f32 *, var_r4 * 8);
    temp_f30 = lbl_803876D0 * (temp_f0 - temp_f2);
    temp_f31 = lbl_803876D0 * (temp_f3 + temp_f1);
    temp_f2 = lbl_803876D0 * (temp_f2 + temp_f0);
    M2C_FIELD(arg0, f32 *, 0x294) = M2C_FIELD(arg0, f32 *, 0x294) +
        fn_8003C370(lbl_803876A8, lbl_803876D4, lbl_803876D8, lbl_803876D8, temp_f2 - M2C_FIELD(arg0, f32 *, 0x294));
    M2C_FIELD(arg0, f32 *, 0x298) = M2C_FIELD(arg0, f32 *, 0x298) +
        fn_8003C370(lbl_803876A8, lbl_803876D4, lbl_803876D8, lbl_803876D8, temp_f30 - M2C_FIELD(arg0, f32 *, 0x298));
    M2C_FIELD(arg0, f32 *, 0x29C) = M2C_FIELD(arg0, f32 *, 0x29C) - lbl_80385B08;
    if (M2C_FIELD(arg0, f32 *, 0x29C) < lbl_803876A8) {
        temp_r3 = lbl_80227410 + (M2C_FIELD(arg0, u8 *, 0x100) << 6);
        M2C_FIELD(arg0, f32 *, 0x29C) = fn_8003C92C(M2C_FIELD(temp_r3, f32 *, 0x20), M2C_FIELD(temp_r3, f32 *, 0x24));
        temp_r3 = lbl_80227410 + (M2C_FIELD(arg0, u8 *, 0x100) << 6);
        M2C_FIELD(arg0, s32 *, 0x2A0) = fn_8003C9A4(M2C_FIELD(temp_r3, s32 *, 0x28), M2C_FIELD(temp_r3, s32 *, 0x2C));
    }
    M2C_FIELD(arg0, f32 *, 0x2A4) = M2C_FIELD(arg0, f32 *, 0x2A4) - lbl_80385B08;
    if (M2C_FIELD(arg0, f32 *, 0x2A4) < lbl_803876A8) {
        temp_r3 = lbl_80227410 + (M2C_FIELD(arg0, u8 *, 0x100) << 6);
        M2C_FIELD(arg0, f32 *, 0x2A4) = fn_8003C92C(M2C_FIELD(temp_r3, f32 *, 0x30), M2C_FIELD(temp_r3, f32 *, 0x34));
        temp_r3 = lbl_80227410 + (M2C_FIELD(arg0, u8 *, 0x100) << 6);
        M2C_FIELD(arg0, s32 *, 0x2A8) = fn_8003C9A4(M2C_FIELD(temp_r3, s32 *, 0x38), M2C_FIELD(temp_r3, s32 *, 0x3C));
    }
    M2C_FIELD(arg0, s32 *, 0x28C) = M2C_FIELD(arg0, s32 *, 0x28C) + (lbl_80385AFC * M2C_FIELD(arg0, s32 *, 0x2A0));
    M2C_FIELD(arg0, s32 *, 0x290) = M2C_FIELD(arg0, s32 *, 0x290) + (lbl_80385AFC * M2C_FIELD(arg0, s32 *, 0x2A8));
    if (arg1 != 0) {
        temp_f1 = fn_8015F068(M2C_FIELD(arg0, s32 *, 0x290) >> 8);
        *arg1 = *arg1 + (lbl_803876D0 * temp_f31 + temp_f31 * temp_f1);
        *arg1 = ((lbl_803876D4 > temp_f1 ? lbl_803876D4 : temp_f1) > lbl_803876AC) ? lbl_803876AC : (lbl_803876D4 > temp_f1 ? lbl_803876D4 : temp_f1);
    }
    return lbl_803876B4 * (M2C_FIELD(arg0, f32 *, 0x294) * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x28C) >> 8) +
        M2C_FIELD(arg0, f32 *, 0x298));
}

/* C transcription of the retail body; -Cpp_exceptions off so retail extab is adopted verbatim. */
/* pass2 */
