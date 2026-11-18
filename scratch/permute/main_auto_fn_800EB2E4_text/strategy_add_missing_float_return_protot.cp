#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_800EA3F4();
extern "C" u32 fn_800EA548();

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" M2C_UNK lbl_80386220;
extern "C" f32 lbl_803897B8;
extern "C" const f32 lbl_803897DC;

extern "C" u32 fn_800EB2E4(u32 arg0) {
    u8 __attribute__((aligned(16))) var_r7;
    u32 *var_r4;
    u32 __attribute__((aligned(16))) temp_r3;
    u32 __attribute__((aligned(16))) var_r0;
    u32 var_r9;
    u8 temp_r0;
    u8 __attribute__((aligned(16))) temp_r0_2;
    u8 var_r6;
    u32 var_ctr;
    u32 b0;

    var_r6 = 0;
    var_r4 = M2C_FIELD(&lbl_80386220, u32 **, 0);
    if ((var_r4 != NULL) && ((u32) *var_r4 == (u32) M2C_FIELD(&lbl_80386220, u32 *, 4))) {
        var_r6 = 1;
    }
    if (var_r6) {
        var_r7 = 0;
        if ((var_r4 != NULL) && ((u32) *var_r4 == (u32) M2C_FIELD(&lbl_80386220, u32 *, 4))) {
            var_r7 = 1;
        }
        if (var_r7 != 0) {

        } else {
            var_r4 = (u32 *) 0;
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) var_r4);
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x370U);
    if (temp_r3 != 0) {
        var_r9 = temp_r3;
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float, float, float, float))(fn_800EA548);
        M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32, f32), 0x2C) = (unsigned int (*)(unsigned int, unsigned int, unsigned int, float))(fn_800EA3F4);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        for (var_ctr = 0; var_ctr < 5; var_ctr++) {
            M2C_FIELD(var_r9, f32 *, 0x44) = (f32) lbl_803897B8;
            M2C_FIELD(var_r9, s8 *, 0x54) = 0;
            M2C_FIELD(var_r9, s8 *, 0x55) = 0;
            M2C_FIELD(var_r9, u8 *, 0x56) = 0U;
            temp_r0 = M2C_FIELD(var_r9, u8 *, 0x56);
            if ((s8) temp_r0) {
                if (((s8) temp_r0 >= 0) && ((s8) temp_r0 < 4)) {
                    M2C_FIELD(var_r9, f32 *, 0x40) = (f32) lbl_803897DC;
                }
            } else {
                M2C_FIELD(var_r9, f32 *, 0x40) = (f32) lbl_803897DC;
            }
            M2C_FIELD(var_r9, f32 *, 0x94) = (f32) lbl_803897B8;
            M2C_FIELD(var_r9, s8 *, 0xA4) = 0;
            M2C_FIELD(var_r9, s8 *, 0xA5) = 0;
            M2C_FIELD(var_r9, u8 *, 0xA6) = 0U;
            temp_r0_2 = M2C_FIELD(var_r9, u8 *, 0xA6);
            if ((s8) temp_r0_2) {
                if (((s8) temp_r0_2 >= 0) && ((s8) temp_r0_2 < 4)) {
                    M2C_FIELD(var_r9, f32 *, 0x90) = (f32) lbl_803897DC;
                }
            } else {
                M2C_FIELD(var_r9, f32 *, 0x90) = (f32) lbl_803897DC;
            }
            var_r9 += 0xA0;
        }
        M2C_FIELD(&lbl_80386220, u32 **, 0) = (u32 *) temp_r3;
        if (temp_r3 != 0) {
            var_r0 = M2C_FIELD(temp_r3, u32 *, 0);
        } else {
            var_r0 = -1U;
        }
        M2C_FIELD(&lbl_80386220, u32 *, 4) = var_r0;
    }
    return temp_r3;
}
