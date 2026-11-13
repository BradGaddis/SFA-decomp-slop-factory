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
    var_r9 = (unsigned char *) (arg1 + 4);
    var_r10 = 0;
    ((s32)0);
loop_1:
    var_r4 = M2C_FIELD(var_r9, s32 *, 0);
    temp_r6 = M2C_FIELD(var_r9, s32 *, 4);
    var_r9 += 8;
    if ((s32) var_r5 < 0) {
        goto block_9;
    }
    if (var_r4 & 0x1F) {
        goto block_6;
    }
    var_ctr = 4;
loop_4:
    M2C_DCACHE_BLOCK_SETZERO(var_r4);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    temp_r4 = var_r4 + temp_r6;
    M2C_DCACHE_BLOCK_SETZERO(temp_r4);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    var_f1 = ((s32)0);
    ((s32)0);
    ((s32)0);
    var_r4 = temp_r4 + temp_r6;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_4;
    }
    goto block_15;
block_6:
    var_ctr_2 = 4;
loop_7:
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    var_f1 = ((s32)0);
    ((s32)0);
    ((s32)0);
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_7;
    }
    goto block_15;
block_9:
    if (var_r4 & 0x1F) {
        goto block_13;
    }
    var_ctr_3 = 4;
loop_11:
    M2C_DCACHE_BLOCK_SETZERO(var_r4);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    temp_r4_2 = var_r4 + temp_r6;
    M2C_DCACHE_BLOCK_SETZERO(temp_r4_2);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    var_f1 = ((s32)0);
    ((s32)0);
    ((s32)0);
    var_r4 = temp_r4_2 + temp_r6;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_11;
    }
    goto block_15;
block_13:
    var_ctr_4 = 4;
loop_14:
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    var_f1 = ((s32)0);
    ((s32)0);
    ((s32)0);
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_14;
    }
block_15:
    var_r10 += 1;
    var_r5 *= 2;
    if (var_r10 < 6) {
        goto loop_1;
    }
    return var_f1;
}
