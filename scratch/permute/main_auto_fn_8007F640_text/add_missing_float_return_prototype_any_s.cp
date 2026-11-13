#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80083C70(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);
extern "C" M2C_UNK fn_8015F1BC(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80385B00;
extern "C" f32 lbl_803881EC;
extern "C" const f64 lbl_80388220;
extern "C" f32 lbl_80388228;
extern "C" f32 lbl_80388238;
extern "C" const f64 lbl_80388288;
extern "C" const f32 lbl_803882B0;

extern "C" u32 fn_8007F640(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f31;
    s32 var_r29;
    f32 var_f30;
    f64 var_f1;
    s32 temp_r3_2;
    s32 temp_r28;
    f32 temp_f3;
    u8 temp_r3;
    void *temp_r4;
    void *var_r30;

    var_f30 = lbl_803882B0 * lbl_803882B0;
    temp_f31 = -lbl_803882B0;
    var_r30 = M2C_FIELD(&lbl_802B2900, void **, 0);
    var_r29 = 0;
    temp_r28 = M2C_FIELD(&lbl_802B2900, s32 *, 0x20) + M2C_FIELD(&lbl_802B2900, s32 *, 0x3C) + M2C_FIELD(&lbl_802B2900, s32 *, 0x58) + M2C_FIELD(&lbl_802B2900, s32 *, 0x74);
loop_12:
    if (var_r29 < temp_r28) {
        if (((u8) M2C_FIELD((u32) var_r30, u8 *, 4) == 5) && ((u32) var_r30 != arg0)) {
            temp_r3 = M2C_FIELD(var_r30, u8 *, 0x1FE);
            if (((s8) temp_r3 != 0) && ((s8) temp_r3 != 0x15)) {
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x140) - M2C_FIELD(var_r30, f32 *, 0x140);
                if ((temp_f1 > temp_f31) && (temp_f1 < lbl_803882B0)) {
                    temp_f3 = M2C_FIELD(arg0, f32 *, 0x13C);
                    temp_f2 = M2C_FIELD(arg0, f32 *, 0x144) - M2C_FIELD(var_r30, f32 *, 0x144);
                    temp_f1_2 = temp_f3 - M2C_FIELD(var_r30, f32 *, 0x13C);
                    temp_f29 = (temp_f1_2 * temp_f1_2) + (temp_f2 * temp_f2);
                    if (temp_f29 < var_f30) {
                        /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        temp_r3_2 = fn_8015F1BC(temp_f1_2, temp_f2, temp_f3);
                        M2C_FIELD(arg1, f32 *, 0) = fn_8015F068((s32) temp_r3_2);
                        M2C_FIELD(arg1, f32 *, 8) = fn_8015EFD0((s32) temp_r3_2);
                        var_f30 = temp_f29;
                        M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_803881EC;
                        temp_r4 = M2C_FIELD(arg0, void **, 0x130);
                        if ((temp_r4 != NULL) && (((M2C_FIELD(arg1, f32 *, 8) * M2C_FIELD(var_r30, f32 *, 0x150)) + ((M2C_FIELD(arg1, f32 *, 0) * M2C_FIELD(var_r30, f32 *, 0x148)) + (M2C_FIELD(arg1, f32 *, 4) * M2C_FIELD(var_r30, f32 *, 0x14C)))) > (lbl_80388228 * lbl_80385B00))) {
                            M2C_FIELD(temp_r4, s8 *, 0x10E) = 1;
                            fn_80083C70(arg0, 1U, 0U, 0U);
                        }
                    }
                }
            }
        }
        var_r30 = M2C_FIELD(var_r30, void **, 0x18);
        var_r29 += 1;
        goto loop_12;
    }
    ((s32)0);
    if (var_f30 == lbl_80388238) {
        return M2C_BITWISE(u32, lbl_803881EC);
    }
    if (lbl_803881EC == var_f30) {
        var_f1 = lbl_80388220;
    } else {
        var_f1 = (f64) var_f30 * __frsqrte(var_f30);
    }
    return M2C_BITWISE(u32, (f32) (lbl_80388288 - var_f1));
}
