#include "types.h"

typedef struct S_fn_801B788C_0 {
    u8 pad_000[0x48];
    s32 f_048;
    u8 pad_04C[0x8];
    s32 f_054;
    u8 * f_058;
} S_fn_801B788C_0;
extern s32 fn_801B7670(s32, s32);
extern s32 fn_801BE2EC(void);
extern u8 lbl_8036AAAC[];

s32 fn_801B788C(S_fn_801B788C_0 * __restrict arg0) {
    S_fn_801B788C_0 *self = arg0;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 var_ctr;
    s32 var_ctr_2;
    u8 *var_r4;
    u32 b0;
    s32 var_r3;

    var_r4 = M2C_FIELD(lbl_8036AAAC, void **, 0x58);
    var_ctr = M2C_FIELD(lbl_8036AAAC, s32 *, 0x54);
    if ((s32) M2C_FIELD(lbl_8036AAAC, s32 *, 0x54) > 0) {
loop_1:
        if ((s32) M2C_FIELD(var_r4, s32 *, 0x188) == 1) {

        } else {
            var_r4 += 0x1380;
            var_ctr -= 1;
            if (var_ctr == 0) {
                goto block_4;
            }
            goto loop_1;
        }
    } else {
block_4:
        var_r4 = NULL;
    }
    if (var_r4 == NULL) {
        return 0;
    }
    if (M2C_FIELD(lbl_8036AAAC, s32 *, 0x48) & 0x10000000) {
        var_r3 = 0;
        var_ctr_2 = 0x1A;
        do {
            M2C_DCACHE_INVALIDATE(var_r4 + var_r3);
            M2C_DCACHE_BLOCK_SETZERO_LOCKED(var_r4 + var_r3);
            temp_r3 = var_r3 + 0x20;
            M2C_DCACHE_INVALIDATE(var_r4 + temp_r3);
            M2C_DCACHE_BLOCK_SETZERO_LOCKED(var_r4 + temp_r3);
            temp_r3_2 = temp_r3 + 0x20;
            M2C_DCACHE_INVALIDATE(var_r4 + temp_r3_2);
            M2C_DCACHE_BLOCK_SETZERO_LOCKED(var_r4 + temp_r3_2);
            temp_r3_3 = temp_r3_2 + 0x20;
            M2C_DCACHE_INVALIDATE(var_r4 + temp_r3_3);
            M2C_DCACHE_BLOCK_SETZERO_LOCKED(var_r4 + temp_r3_3);
            temp_r3_4 = temp_r3_3 + 0x20;
            M2C_DCACHE_INVALIDATE(var_r4 + temp_r3_4);
            M2C_DCACHE_BLOCK_SETZERO_LOCKED(var_r4 + temp_r3_4);
            temp_r3_5 = temp_r3_4 + 0x20;
            M2C_DCACHE_INVALIDATE(var_r4 + temp_r3_5);
            M2C_DCACHE_BLOCK_SETZERO_LOCKED(var_r4 + temp_r3_5);
            var_r3 = temp_r3_5 + 0x20;
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
    }
    temp_r31 = fn_801B7670((s32) var_r4, (s32) var_r4);
    M2C_FIELD(temp_r31, s32 *, 0x1330) = fn_801BE2EC();
    return temp_r31;
}
