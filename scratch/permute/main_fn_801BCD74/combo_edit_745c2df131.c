#include "types.h"
extern u32 saved_reg_r31;
extern u32 saved_reg_lr;

u32 fn_801BCD74(f32 farg0, f32 farg1, f32 farg2) {
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r5;
    s32 var_r7;
    u8 *var_r4;

    var_r4 = (unsigned char *)(M2C_ERROR(/* Read from unset register $r4 */) + 4);
    var_r5 = (int)(6);
    do {
        var_r7 = M2C_FIELD(var_r4, s32 *, 0);
        temp_r6 = M2C_FIELD(var_r4, s32 *, 4);
        var_r4 += 8;
        if (!(var_r7 & 0x1F)) {
            var_ctr = 2;
            do {
                M2C_DCACHE_BLOCK_SETZERO(var_r7);
                temp_r7 = var_r7 + temp_r6;
                M2C_DCACHE_BLOCK_SETZERO(temp_r7);
                temp_r7_2 = temp_r7 + temp_r6;
                M2C_DCACHE_BLOCK_SETZERO(temp_r7_2);
                temp_r7_3 = temp_r7_2 + temp_r6;
                M2C_DCACHE_BLOCK_SETZERO(temp_r7_3);
                var_r7 = temp_r7_3 + temp_r6;
                var_r3 = M2C_ERROR(/* Read from unset register $r3 */) + 0x40;
                var_ctr -= 1;
            } while (var_ctr != 0);
        } else {
            var_ctr_2 = 2;
            do {
                var_r3 = M2C_ERROR(/* Read from unset register $r3 */) + 0x40;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
        var_r5 -= 1;
    } while (var_r5 > 0);
    return var_r3;
}
