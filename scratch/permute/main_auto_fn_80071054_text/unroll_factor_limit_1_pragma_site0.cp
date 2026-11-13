#pragma ppc_unroll_factor_limit 1
#include "types.h"



extern "C" M2C_UNK fabs(M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015F068(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
__declspec(section ".data") extern f32 lbl_802BD060;
__declspec(section ".data") extern f32 lbl_802BD080;
extern "C" s32 lbl_80385194;
extern "C" f32 lbl_80385B00;
extern "C" s32 lbl_80385C00;
extern "C" u8 *lbl_80385DD0;
extern "C" f32 lbl_80385DD4;
extern "C" f32 lbl_80385DD8;
extern "C" f32 lbl_80385DE0;
extern "C" const f32 lbl_80387DE8;
extern "C" const f32 lbl_80387DEC;
extern "C" const f32 lbl_80387DFC;
extern "C" const f32 lbl_80387E14;
extern "C" f32 lbl_80387E28;
extern "C" const f64 lbl_80387E30;
extern "C" const f64 lbl_80387E38;

extern "C" void fn_80071054(f32 farg0, f32 farg1) {
    M2C_UNK *var_r31;
    f32 temp_f30;
    f64 temp_f25;
    f32 temp_f23;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 *var_r29;
    f32 temp_f31;
    f32 var_f0;
    f64 temp_f24;
    f32 *var_r30;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r28;

    if ((void *) lbl_80385DD0 != NULL) {
        temp_f30 = lbl_80387E28;
        temp_f31 = lbl_80387DE8;
        var_r31 = &lbl_8029B2F0;
        temp_f24 = lbl_80387E38;
        var_r30 = &lbl_802BD060;
        temp_f25 = lbl_80387E30;
        var_r29 = &lbl_802BD080;
        temp_f26 = lbl_80387E14;
        var_r28 = 0;
        temp_f27 = lbl_80387DFC;
        temp_f28 = lbl_80387DEC;
        do {
            if ((var_r28 >= 0) && (var_r28 < 4)) {
                var_r0 = lbl_80385194 - 1;
            } else {
                var_r0 = 0;
            }
            temp_f29 = M2C_FIELD(lbl_80385DD0, f32 *, 0x2C) * *(lbl_80385DD0 + (((var_r0 * 4) & 0xC) + 0x40)) * ((temp_f30 * (lbl_80385B00 - temp_f31)) + temp_f31) * lbl_80385DE0;
            temp_f23 = __fres((f32) ((temp_f24 * fabs(fn_8015F068((s16) M2C_FIELD(var_r31, s16 *, 0x14) >> 1))) + temp_f25));
            *var_r30 = temp_f29 * (temp_f23 * ((temp_f26 * fn_8015F068(0xE38)) + temp_f27));
            if ((var_r28 >= 0) && (var_r28 < 4)) {
                var_r0_2 = lbl_80385194 - 1;
            } else {
                var_r0_2 = 0;
            }
            var_f0 = M2C_FIELD(var_r31, f32 *, 4) - M2C_FIELD(lbl_80385DD0, f32 *, 0x38);
            if (var_f0 < temp_f28) {
                var_f0 = temp_f28;
            }
            var_r28 += 1;
            var_r31 += 0xBC;
            var_r30 += 4;
            *var_r29 = var_f0 * M2C_FIELD(lbl_80385DD0, f32 *, 0x30) * *(lbl_80385DD0 + (((var_r0_2 * 4) & 0xC) + 0x40)) * lbl_80385DE0;
            var_r29 += 4;
        } while (var_r28 < 8);
        lbl_80385DD4 = (&lbl_802BD060)[lbl_80385C00];
        lbl_80385DD8 = (&lbl_802BD080)[lbl_80385C00];
    }
}
