#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f64 lbl_80387480;
extern const f32 lbl_80387488;
extern f32 lbl_8038748C;
extern f32 lbl_80387490;

extern f32 fn_80020510(void *a, void *b);
extern f32 fn_80061F84(u32 a, void *b, void *c, u32 d, u32 e, f32 f, f32 g);
extern u8 *fn_8003C9F8(u8 *p);

u32 fn_8003ACC4(u32 arg0, f32 farg0) {
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x00))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x20))

    f32 temp_f1;
    u8 *var_r30;
    f32 var_f31;
    f64 var_f0;
    s32 var_r0;
    s32 var_r28;
    u16 temp_r29;
    f32 temp_f30;
    u8 *var_r31;

    if ((void *) M2C_FIELD(&lbl_802A2B60, void **, 0x188) == NULL) {
        return 0U;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
        return 0U;
    }
    var_f31 = farg0;
    temp_r29 = M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x188), u16 *, 8);
    var_r31 = M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x188), void **, 0x18);
    var_r30 = NULL;
    for (var_r28 = 0; var_r28 < (s32) temp_r29; var_r28++) {
        if (M2C_FIELD(var_r31, u8 *, 5) & 0x10) {
            if ((u8) M2C_FIELD(var_r31, u8 *, 0xE6) >= 4U) {
                if ((u16) M2C_FIELD(var_r31, u16 *, 0xEA) != 0) {
                    if ((u8) M2C_FIELD(var_r31, u8 *, 0xF8) == 0) {
                        if ((u8) M2C_FIELD(var_r31, u8 *, 0xF9) == 0) {
                            var_r0 = 1;
                        } else {
                            goto block_11;
                        }
                    } else {
                        goto block_11;
                    }
                } else {
                    goto block_11;
                }
            } else {
block_11:
                var_r0 = 0;
            }
            if (var_r0) {
                fn_8015E8A8(&arg_sp20, var_r31 + 0x80, (void *) arg0);
                temp_f1 = (arg_sp28 * arg_sp28) + ((lbl_80387488 * (arg_sp24 * arg_sp24)) + (arg_sp20 * arg_sp20));
                if (lbl_8038748C == temp_f1) {
                    var_f0 = lbl_80387480;
                } else {
                    var_f0 = (f64) temp_f1 * __frsqrte(temp_f1);
                }
                temp_f30 = (f32) var_f0;
                if (var_f31 > temp_f30) {
                    if (fn_80061F84(arg0, &arg_sp10, &arg_sp30, 0U, 0x10U, lbl_80387490, fn_80020510(&arg_sp10, &arg_sp20)) < lbl_8038748C) {
                        var_f31 = temp_f30;
                        var_r30 = var_r31;
                    }
                }
            }
        }
        /* add `extern f32 fn_8003C9F8(s32);` at file scope if retail shows a bare `bl` with no conversion */
        /* add `extern f32 fn_8003C9F8(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r31 = fn_8003C9F8(var_r31);
    }
    return (u32) var_r30;
}
