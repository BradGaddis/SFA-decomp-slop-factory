#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80016560(M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" void *lbl_80385DD0;
extern "C" const f32 lbl_8038807C;
extern "C" f32 lbl_80388080;

extern "C" void fn_800727F0(u32 arg0) {
    s16 temp_r0;
    s16 temp_r7;
    s32 temp_r0_2;
    s32 var_r5;
    s32 var_r7;
    s8 var_r4;
    void *temp_r5;
    void *var_r6;

    if ((void *) lbl_80385DD0 != NULL) {
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x38);
        if (temp_r0 != 3) {
            if (temp_r0 < 3) {
                if (temp_r0 < 1) {
                    goto block_22;
                }
            } else {
block_22:
                fn_80016560(3U, 0U, -0x1000U);
            }
        } else {
            temp_r5 = (void *) (M2C_FIELD(lbl_80385DD0, s32 *, 8) + (M2C_FIELD(arg0, s16 *, 0x3A) * 0x30));
            if (M2C_FIELD(temp_r5, s16 *, 8) & 0x1000) {
                var_r6 = M2C_FIELD(arg0, void **, 0x18);
                var_r7 = 0;
loop_8:
                if (var_r7 < (s16) M2C_FIELD(temp_r5, s16 *, 0x12)) {
                    temp_r0_2 = var_r7 + 0x40;
                    var_r7 += 1;
                    M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0) = 0;
                    goto loop_8;
                }
                var_r5 = 0;
loop_20:
                if (var_r5 < (s32) M2C_FIELD(arg0, u16 *, 8)) {
                    temp_r7 = M2C_FIELD(var_r6, s16 *, 0xE2);
                    if ((temp_r7 >= 0) && (temp_r7 < 0x80)) {
                        if ((s16) M2C_FIELD(var_r6, s16 *, 0xE6) > 0) {
                            var_r4 = 0x80;
                        } else {
                            var_r4 = (s8) (lbl_8038807C * ((f32) (s8) M2C_FIELD(var_r6, u8 *, 0xEB) / lbl_80388080));
                        }
                        if ((var_r4 > 0) && ((s8) M2C_FIELD(var_r6, u8 *, 0xEA) != 0)) {
                            var_r4 = 0x81;
                        }
                        M2C_FIELD(arg0 + (temp_r7 + 0x40), M2C_UNK *, 0) = var_r4;
                    }
                    var_r6 = M2C_FIELD(var_r6, void **, 0x18);
                    var_r5 += 1;
                    goto loop_20;
                }
            }
        }
    }
}
