#include "types.h"

typedef struct S_fn_801905F4_0 {
    u8 f_000;
    u8 pad_001[0x1F];
    u8 * f_020;
} S_fn_801905F4_0;
typedef struct S_fn_801905F4_1 {
    u8 f_000;
} S_fn_801905F4_1;
extern s32 fn_8019094C(s32);
extern s32 fn_801FBB0C(s32, s32);
extern void * fn_80190764(u32, u32);

s32 fn_801905F4(S_fn_801905F4_0 * __restrict arg0, S_fn_801905F4_1 * __restrict arg1, s32 arg2) {
    S_fn_801905F4_0 *self = arg0;
    u8 *var_r4;
    u8 *var_r3_2;
    u8 *var_r4_2;
    u8 temp_r0;
    u8 temp_r0_2;
    void *temp_r3;
    void *temp_ret;
    void *var_r3;

    temp_ret = fn_80190764((u32) self, (u32) arg1);
    temp_r3 = temp_ret;
    var_r4 = (unsigned char *) ((u32) (u64) temp_ret);
    if (temp_r3 == NULL) {
        var_r3 = NULL;
    } else {
        if (arg2 == -1) {
            var_r4_2 = M2C_FIELD(temp_r3, u8 **, 0x20);
            var_r3_2 = (unsigned char *) (self + 0x1400);
loop_5:
            if ((s32) *var_r4_2 != 0x3D) {
                var_r4_2 += 1;
                goto loop_5;
            }
            var_r4 = (unsigned char *) ((u32) (var_r4_2 + 1));
loop_8:
            temp_r0 = *var_r4;
            if (((s8) temp_r0 != 0xD) && ((s8) temp_r0 != 0xA)) {
                temp_r0_2 = *var_r4;
                var_r4 += 1;
                *var_r3_2 = temp_r0_2;
                var_r3_2 += 1;
                goto loop_8;
            }
            *var_r3_2 = 0;
        } else {
            var_r4 = (unsigned char *) ((u32) (u64) fn_8019094C((s32) self));
        }
        var_r3 = self + 0x1400;
    }
    if (var_r3 == NULL) {
        return 0;
    }
    return fn_801FBB0C((s32) var_r3, (s32) var_r4);
}
