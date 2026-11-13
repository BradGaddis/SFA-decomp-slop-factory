#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003C370(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003C92C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003C9A4(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80227410;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" s32 lbl_80385AFC;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_803876A8;
extern "C" const f32 lbl_803876AC;
extern "C" const f32 lbl_803876D0;
extern "C" f32 lbl_803876D4;

extern "C" void fn_800456D8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 temp_f1;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_ret;
    f32 var_f0;
    f32 var_f3;
    s16 temp_r0;
    s16 temp_r0_2;
    s32 temp_r4;
    s32 temp_r5_2;
    s32 var_r0;
    s32 var_r4;
    u8 temp_r4_2;
    u8 temp_r4_4;
    u8 temp_r5;
    u8 *temp_r3;
    void *temp_r4_3;
    u8 *temp_r6;
    void *temp_r4_5;

    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x20) {
        return;
    }
    temp_r5 = M2C_FIELD(arg0, u8 *, 0x100);
    if (temp_r5 > 1U) {
        return;
    }
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x264);
    if (temp_r0 > 0x12C) {
        var_r4 = 0;
    } else if (temp_r0 > 0x96) {
        var_r4 = 1;
    } else if (temp_r0 > 0) {
        var_r4 = 2;
    } else {
        var_r4 = 3;
    }
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x266);
    if (temp_r0_2 > 0x12C) {
        var_r0 = 0;
    } else if (temp_r0_2 > 0x96) {
        var_r0 = 1;
    } else if (temp_r0_2 > 0) {
        var_r0 = 2;
    } else {
        var_r0 = 3;
    }
  temp_r4 = var_r4 * 8;
     temp_r5_2 = var_r0 * 8;
    temp_r3 = (u8 *)&lbl_80227410 + ((temp_r5 << 6) & 0x3FC0);
    temp_r6 = temp_r3 + 4;
    temp_f30 = lbl_803876D0 * (*(temp_r3 + temp_r5_2) - *(temp_r3 + temp_r4));
    temp_f31 = lbl_803876D0 * (*(temp_r6 + temp_r4) + *(temp_r6 + temp_r5_2));
    /* add `extern f32 fn_8003C370(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003C370( (M2C_UNK)((void *)(M2C_UNK)((s32) temp_r3)) , (M2C_UNK)((void *)(M2C_UNK)(temp_r4)) , temp_r5_2, (s32) temp_r6, ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x294) = (f32) (M2C_FIELD(arg0, f32 *, 0x294) + temp_ret);
    M2C_FIELD(arg0, f32 *, 0x298) = (f32) (M2C_FIELD(arg0, f32 *, 0x298) + fn_8003C370( (M2C_UNK)((*( s32 *)(void *)&(temp_ret))) , (M2C_UNK)((s32) (u32) (*( u64 *)(void *)&(temp_ret))) , ((s32)0), ((s32)0), ((s32)0)));
    M2C_FIELD(arg0, f32 *, 0x29C) = (f32) (M2C_FIELD(arg0, f32 *, 0x29C) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x29C) < lbl_803876A8) {
        temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x100);
        M2C_FIELD(arg0, f32 *, 0x29C) = fn_8003C92C( (M2C_UNK)((s32) ((u8 *)&lbl_80227410 + (temp_r4_2 << 6))) , (s32) temp_r4_2);
        temp_r4_3 = (u8 *)&lbl_80227410 + (M2C_FIELD(arg0, u8 *, 0x100) << 6);
        M2C_FIELD(arg0, s32 *, 0x2A0) = fn_8003C9A4(M2C_FIELD(temp_r4_3, s32 *, 0x28), M2C_FIELD(temp_r4_3, s32 *, 0x2C));
    }
    M2C_FIELD(arg0, f32 *, 0x2A4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2A4) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x2A4) < lbl_803876A8) {
        temp_r4_4 = M2C_FIELD(arg0, u8 *, 0x100);
        M2C_FIELD(arg0, f32 *, 0x2A4) = fn_8003C92C( (M2C_UNK)((s32) ((u8 *)&lbl_80227410 + (temp_r4_4 << 6))) , (s32) temp_r4_4);
        temp_r4_5 = (u8 *)&lbl_80227410 + (M2C_FIELD(arg0, u8 *, 0x100) << 6);
        M2C_FIELD(arg0, s32 *, 0x2A8) = fn_8003C9A4(M2C_FIELD(temp_r4_5, s32 *, 0x38), M2C_FIELD(temp_r4_5, s32 *, 0x3C));
    }
    M2C_FIELD(arg0, s32 *, 0x28C) = (s32) (M2C_FIELD(arg0, s32 *, 0x28C) + (lbl_80385AFC * M2C_FIELD(arg0, s32 *, 0x2A0)));
    M2C_FIELD(arg0, s32 *, 0x290) = (s32) (M2C_FIELD(arg0, s32 *, 0x290) + (lbl_80385AFC * M2C_FIELD(arg0, s32 *, 0x2A8)));
    if (arg1 != 0) {
        var_f3 = lbl_803876D4;
        M2C_FIELD(arg1, u8 ***, 0) = (unsigned char **)(u32) ((f32) (M2C_FIELD(arg1, M2C_UNK *, 0) + ((lbl_803876D0 * temp_f31) + (temp_f31 * fn_8015F068( (M2C_UNK)((s32) M2C_FIELD(arg0, u8 ***, 0x290) >> 8) )))));
        temp_f1 = M2C_FIELD(arg1, M2C_UNK *, 0);
        if (var_f3 > temp_f1) {

        } else {
            var_f3 = temp_f1;
        }
        var_f0 = lbl_803876AC;
        if (var_f3 > var_f0) {

        } else {
            var_f0 = lbl_803876D4;
            if (var_f0 > temp_f1) {

            } else {
                var_f0 = temp_f1;
            }
        }
        M2C_FIELD(arg1, M2C_UNK *, 0) = var_f0;
    }
    fn_8015F068( (M2C_UNK)((void *)(M2C_UNK)((s32) M2C_FIELD(arg0, s32 *, 0x28C) >> 8)) );
}
