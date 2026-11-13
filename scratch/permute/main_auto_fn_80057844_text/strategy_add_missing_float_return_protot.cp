#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_80057CBC();
extern "C" u32 fn_80057A88();

__declspec(section ".data") extern s32 lbl_80227BE8;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80385B00;
extern "C" f32 lbl_80385B08;
extern "C" f32 lbl_80387A40;
extern "C" const f32 lbl_80387A4C;
extern "C" const f32 lbl_80387A50;
extern "C" f32 lbl_80387A68;
extern "C" f32 lbl_80387A6C;
extern "C" const f32 lbl_80387A70;
extern "C" const f32 lbl_80387A74;
extern "C" const f32 lbl_80387A78;
extern "C" const f32 lbl_80387A7C;

extern "C" u32 fn_80057844(u32 arg0, f32 farg0, f32 farg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f3;
    f32 var_f3_2;
    s32 *var_r29;
    s32 temp_r0;
    s32 temp_r3;
    s32 var_r30;
    u32 temp_r28;
    u32 temp_r3_2;
    u32 var_r3;

    var_r3 = arg0;
    temp_r28 = var_r3;
    temp_r0 = M2C_FIELD(var_r3, s32 *, 0x34);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 < 0) {
                return var_r3;
            }
            var_r29 = &lbl_80227BE8;
            var_r30 = 0;
            M2C_FIELD(temp_r28, f32 *, 0x90) = (f32) lbl_80387A40;
            M2C_FIELD(temp_r28, f32 *, 0x9C) = (f32) lbl_80387A50;
            M2C_FIELD(temp_r28, f32 *, 0x98) = (f32) lbl_80387A50;
            do {
                /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3_2 = fn_8003D1D4((u32) &lbl_802B2900, temp_r28, -1U, 0x400U);
                if (temp_r3_2 != 0) {
                    M2C_FIELD(temp_r3_2, u32 (**)(u32, f32, f32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float, float, float, float))(fn_80057A88);
                    M2C_FIELD(temp_r3_2, void (**)(s32), 0x2C) = (void (*)(int))(fn_80057CBC);
                    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
                    M2C_FIELD(temp_r3_2, s32 *, 0x84) = 0x1000090C;
                    M2C_FIELD(temp_r3_2, f32 *, 0x40) = (f32) ((lbl_80387A6C * (f32) var_r30) + lbl_80387A4C);
                    M2C_FIELD(temp_r3_2, f32 *, 0x44) = (f32) lbl_80387A70;
                    M2C_FIELD(temp_r3_2, f32 *, 0x48) = (f32) lbl_80387A50;
                    M2C_FIELD(temp_r3_2, f32 *, 0x50) = (f32) (lbl_80387A68 * (f32) *var_r29);
                    M2C_FIELD(temp_r3_2, f32 *, 0x54) = (f32) lbl_80387A40;
                    M2C_FIELD(temp_r3_2, f32 *, 0x58) = (f32) lbl_80387A68;
                    M2C_FIELD(temp_r3_2, f32 *, 0x5C) = (f32) lbl_80387A68;
                    M2C_FIELD(temp_r3_2, f32 *, 0x60) = (f32) lbl_80387A50;
                    M2C_FIELD(temp_r3_2, f32 *, 0x64) = (f32) lbl_80387A50;
                    M2C_FIELD(temp_r3_2, s32 *, 0x68) = 0;
                    M2C_FIELD(temp_r3_2, s32 *, 0x6C) = 0;
                    M2C_FIELD(temp_r3_2, f32 *, 0x70) = (f32) lbl_80387A50;
                    M2C_FIELD(temp_r3_2, f32 *, 0x74) = (f32) lbl_80387A50;
                    M2C_FIELD(temp_r3_2, f32 *, 0x78) = (f32) lbl_80387A50;
                    M2C_FIELD(temp_r3_2, f32 *, 0x7C) = (f32) lbl_80387A50;
                    M2C_FIELD(temp_r3_2, s32 *, 0x80) = 0x01000004;
                    M2C_FIELD(temp_r3_2, s32 *, 0x94) = var_r30;
                }
                var_r30 += 1;
                var_r29 += 0xC;
            } while (var_r30 < 0xD);
            temp_r3 = M2C_FIELD(temp_r28, s32 *, 0x34);
            M2C_FIELD(temp_r28, s32 *, 0x34) = (s32) (temp_r3 + 1);
            return (u32) temp_r3;
        }
        /* Duplicate return node #21. Try simplifying control flow for better match */
        return var_r3;
    }
    M2C_FIELD(temp_r28, f32 *, 0x90) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x90) + lbl_80385B08);
    if (M2C_FIELD(temp_r28, f32 *, 0x90) > lbl_80387A74) {
        var_f3 = lbl_80387A40;
        M2C_FIELD(temp_r28, f32 *, 0x98) = (f32) -((lbl_80387A78 * lbl_80385B00) - M2C_FIELD(temp_r28, f32 *, 0x98));
        temp_f0 = M2C_FIELD(temp_r28, f32 *, 0x98);
        if (var_f3 > temp_f0) {

        } else {
            var_f3 = temp_f0;
        }
        M2C_FIELD(temp_r28, f32 *, 0x98) = var_f3;
    }
    if (M2C_FIELD(temp_r28, f32 *, 0x90) > lbl_80387A7C) {
        var_f3_2 = lbl_80387A40;
        M2C_FIELD(temp_r28, f32 *, 0x9C) = (f32) -((lbl_80387A78 * lbl_80385B00) - M2C_FIELD(temp_r28, f32 *, 0x9C));
        temp_f0_2 = M2C_FIELD(temp_r28, f32 *, 0x9C);
        if (var_f3_2 > temp_f0_2) {

        } else {
            var_f3_2 = temp_f0_2;
        }
        M2C_FIELD(temp_r28, f32 *, 0x9C) = var_f3_2;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(temp_r28, f32 *, 0x9C) == lbl_80387A40) {
        var_r3 = (u32) M2C_FIELD(temp_r28, s32 *, 0x34);
        M2C_FIELD(temp_r28, s32 *, 0x34) = (s32) (var_r3 - 1);
    }
    return var_r3;
}
