#include "types.h"

typedef struct S_fn_801E9D3C_0 {
    u8 f_000;
} S_fn_801E9D3C_0;
extern s32 fn_801EAEF4(void);
extern void OSReport(s32);
extern void fn_801EAEE8(s32);

s32 fn_801E9D3C(S_fn_801E9D3C_0 * __restrict arg0) {
    S_fn_801E9D3C_0 *self = arg0;
    s8 sp9;
    s8 sp8;
    S_fn_801E9D3C_0 *var_r29;
    s32 temp_r3;
    u8 temp_r0;

    var_r29 = self;
loop_2:
    if (0 == 0) {
        temp_r0 = var_r29->f_000;
        var_r29 += 1;
        if ((s8) temp_r0 != 0) {
            temp_r3 = fn_801EAEF4();
            sp8 = (s8) temp_r0;
            sp9 = 0;
            fn_801EAEE8(0);
            OSReport((s32) &sp8);
            fn_801EAEE8(temp_r3);
            goto loop_2;
        }
    }
    return 0;
}
