#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8006F160(M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);

extern "C" s32 lbl_80385728;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A798;
extern "C" f32 lbl_8038A79C;
extern "C" const f32 lbl_8038A7A0;

extern "C" u32 fn_8011F00C(u32 arg0) {
    s32 sp8;
    f32 temp_f30;
    f32 temp_f31;
    s32 *var_r30;
    s32 temp_r0;
    s32 var_r3;
    s32 var_r5;
    u32 var_r28;
    u32 var_r4;
    u8 *var_r29;

    var_r29 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xC0));
    M2C_FIELD(arg0, s32 *, 0xE8) = (s32) ((lbl_8038A798 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0xE8));
    temp_f30 = fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0xE8));
    temp_f31 = fn_8015F068(M2C_FIELD(arg0, s32 *, 0xE8));
    var_r28 = 0U;
    var_r30 = &lbl_80385728;
    do {
        var_r3 = fn_8006F160(*var_r30);
        *((s32 *) &var_r4) = arg0;
        sp8 = var_r3 + 1;
        var_r5 = 0;
loop_9:
        if (var_r5 < sp8) {
            temp_r0 = *var_r30;
            switch (temp_r0) {                      /* irregular */
            case 4:
                var_r3 = M2C_FIELD(var_r29, s32 *, 0x94);
                M2C_FIELD(var_r29, s32 *, 0x94) = (s32) ((lbl_8038A79C * lbl_80385B08) + (f32) var_r3);
                M2C_FIELD(var_r29, f32 *, 0x80) = (f32) ((M2C_FIELD(var_r4, f32 *, 0xD0) * temp_f30) - (M2C_FIELD(var_r4, f32 *, 0xD8) * temp_f31));
                M2C_FIELD(var_r29, f32 *, 0x88) = (f32) ((M2C_FIELD(var_r4, f32 *, 0xD0) * temp_f31) + (M2C_FIELD(var_r4, f32 *, 0xD8) * temp_f30));
                break;
            case 5:
                var_r3 = M2C_FIELD(var_r29, s32 *, 0x90);
                M2C_FIELD(var_r29, s32 *, 0x90) = (s32) ((lbl_8038A7A0 * lbl_80385B08) + (f32) var_r3);
                break;
            }
            var_r4 += 0xC;
            var_r5 += 1;
            var_r29 += 0xC0;
            goto loop_9;
        }
        var_r28 += 1;
        var_r30 += 4;
    } while (var_r28 < 2U);
    return (u32) var_r3;
}
