#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_801BC320(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r6;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_r10;
    s32 var_r4;
    u32 var_f1;
    u32 var_r5;
    u8 *var_r9;

    var_r5 = arg2;
    var_r9 = (unsigned char *)(arg1 + 4);
    var_r10 = 0;
    M2C_ERROR(/* unknown instruction: ps_merge11 $f8, $f8, $f8 */);
    do {
        var_r4 = M2C_FIELD(var_r9, s32 *, 0);
        temp_r6 = M2C_FIELD(var_r9, s32 *, 4);
        var_r9 += 8;
        if ((s32) var_r5 >= 0) {
            if (!(var_r4 & 0x1F)) {
                var_ctr = 4;
                do {
                    M2C_DCACHE_BLOCK_SETZERO(var_r4);
                    M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f8 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f8 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f8 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f8 */);
                    temp_r4 = temp_r6 + var_r4;
                    M2C_DCACHE_BLOCK_SETZERO(temp_r4);
                    M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f8 */);
                    var_f1 = M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f8 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f8 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f8 */);
                    var_r4 = temp_r6 + temp_r4;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            } else {
                var_ctr_2 = 4;
                do {
                    M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f8 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f8 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f8 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f8 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f8 */);
                    var_f1 = M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f8 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f8 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f8 */);
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        } else if (!(var_r4 & 0x1F)) {
            var_ctr_3 = 4;
            do {
                M2C_DCACHE_BLOCK_SETZERO(var_r4);
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                temp_r4_2 = var_r4 + temp_r6;
                M2C_DCACHE_BLOCK_SETZERO(temp_r4_2);
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                var_f1 = M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                var_r4 = temp_r4_2 + temp_r6;
                var_ctr_3 -= 1;
            } while (var_ctr_3 != 0);
        } else {
            var_ctr_4 = 4;
            do {
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f8 */);
                M2C_ERROR(/* unknown instruction: ps_add $f0, $f0, $f4 */);
                var_f1 = M2C_ERROR(/* unknown instruction: ps_add $f1, $f1, $f5 */);
                M2C_ERROR(/* unknown instruction: ps_add $f2, $f2, $f6 */);
                M2C_ERROR(/* unknown instruction: ps_add $f3, $f3, $f7 */);
                var_ctr_4 -= 1;
            } while (var_ctr_4 != 0);
        }
        var_r10 += 1;
        var_r5 *= 2;
    } while (var_r10 < 6);
    return var_f1;
}
