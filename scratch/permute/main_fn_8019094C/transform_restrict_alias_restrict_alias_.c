#include "types.h"

typedef struct S_fn_8019094C_1 {
    u8 f_000;
} S_fn_8019094C_1;
typedef struct S_fn_8019094C_3 {
    u8 f_000;
} S_fn_8019094C_3;

s32 fn_8019094C(s32 arg0, void * __restrict arg1, s32 arg2, void * __restrict arg3) {
    void *self = arg1;
    s32 var_ctr;
    s32 var_r7;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3;
    u8 *var_r4;
    u8 *var_r6;

    var_r4 = self;
    var_r6 = arg3;
    *var_r6 = 0;
    var_r7 = 0;
    var_ctr = arg2 + 1;
    if (arg2 >= 0) {
loop_1:
loop_7:
        temp_r3 = *var_r4;
        if (((s8) temp_r3 != 9) && ((s8) temp_r3 != 0x20) && ((s8) temp_r3 != 0x2C) && ((s8) temp_r3 != 0xA) && ((s8) temp_r3 != 0xD) && ((s8) temp_r3 != 0x2F)) {
loop_17:
            temp_r0 = *var_r4;
            if (((s8) temp_r0 != 9) && ((s8) temp_r0 != 0x20) && ((s8) temp_r0 != 0x2C) && ((s8) temp_r0 != 0xD) && ((s8) temp_r0 != 0xA)) {
                if (var_r7 == arg2) {
                    temp_r0_2 = *var_r4;
                    var_r4 += 1;
                    *var_r6 = temp_r0_2;
                    var_r6 += 1;
                } else {
                    var_r4 += 1;
                }
                goto loop_17;
            }
            if (var_r7 == arg2) {
                *var_r6 = 0U;
                return 1;
            }
            var_r7 += 1;
            var_ctr -= 1;
            if (var_ctr == 0) {
                /* Duplicate return node #25. Try simplifying control flow for better match */
                return 0;
            }
            goto loop_1;
        }
        if (((s8) temp_r3 == 0xA) || ((s8) temp_r3 == 0xD) || ((s8) temp_r3 == 0x2F)) {
            return 0;
        }
        var_r4 += 1;
        goto loop_7;
    }
    return 0;
}
