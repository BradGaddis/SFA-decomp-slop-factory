#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_801B48A8();                                  /* extern */

u32 fn_801B5A58(u32 arg0, u32 arg1, u32 arg2) {
    u32 sp10;
    u32 sp8;
    u32 temp_r3;
    u32 var_r30;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;
    void *temp_r6_5;

    u8 *sp14;
loop_1:
    M2C_FIELD(M2C_FIELD(arg0, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *), 0x18)(arg0, 1, 0x7FFFFFFF, &sp10);
    if ((int) (u32) sp14 < 4) {
        temp_r6 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
        M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg0, 1, &sp10, temp_r6);
        var_r30 = 0;
    } else {
        temp_r3 = fn_801B46BC(sp10, (u32) sp14, -1U);
        if (temp_r3 == 0) {
            fn_801AA83C(&sp10, sp14 - 3, &sp10, &sp8);
            temp_r6_2 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
            M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg0, 0, &sp10, temp_r6_2);
            temp_r6_3 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
            M2C_FIELD(temp_r6_3, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg0, 1, &sp8, temp_r6_3);
            goto loop_1;
        }
        /* add `extern f32 fn_801B48A8(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r30 = fn_801B48A8();
        fn_801AA83C(&sp10, temp_r3 - sp10, &sp10, &sp8);
        temp_r6_4 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
        M2C_FIELD(temp_r6_4, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg0, 0, &sp10, temp_r6_4);
        temp_r6_5 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
        M2C_FIELD(temp_r6_5, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg0, 1, &sp8, temp_r6_5);
    }
    return var_r30;
}
