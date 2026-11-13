#include "types.h"

typedef struct S_fn_8_4A440_0 {
    s32 f_000;
    s32 f_004;
    u8 * f_008;
} S_fn_8_4A440_0;
typedef struct S_fn_8_4A440_1 {
    u8 * f_000;
} S_fn_8_4A440_1;
extern s32 fn_8_8C24(s32, s32, s32, s32);

void fn_8_4A440(S_fn_8_4A440_0 * __restrict arg0, S_fn_8_4A440_1 *__restrict arg1) {
    S_fn_8_4A440_0 *self = arg0;
    u8 *sp10;
    u8 *spC;
    void *sp8;
    s32 *temp_r31;
    u32 temp_r4;
    u8 *var_r6;
    void *var_r3;

    temp_r31 = &self->f_004;
    var_r6 = self->f_008;
loop_8:
    if ((void *)var_r6 != (void *)temp_r31) {
        temp_r4 = *arg1->f_000;
        if (temp_r4 == (u32) M2C_FIELD(var_r6, u32 *, 8)) {
            var_r3 = M2C_FIELD(var_r6, void **, 4);
loop_5:
            if (var_r3 != temp_r31) {
                if (temp_r4 == (u32) M2C_FIELD(var_r3, u32 *, 8)) {
                    var_r3 = M2C_FIELD(var_r3, void **, 4);
                    goto loop_5;
                }
            }
            sp8 = var_r3;
            spC = var_r6;
            fn_8_8C24((s32) &sp10, (s32) self, (s32) &spC, (s32) &sp8);
            var_r6 = sp10;
            if ((void *)var_r6 != (void *)temp_r31) {
                goto block_7;
            }
        } else {
block_7:
            var_r6 = M2C_FIELD(var_r6, u8 **, 4);
            goto loop_8;
        }
    }
}
