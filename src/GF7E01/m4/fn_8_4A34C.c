#include "types.h"

typedef struct S_fn_8_4A34C_0 {
    u32 f_000;
    u32 pad_004;
    u8 * f_008;
} S_fn_8_4A34C_0;
extern s32 memcmp(void *, void *, s32);
extern void abort(void);
extern void fn_801F7510(void *, ...);
extern u8 __files[];
extern u8 lbl_8_rodata_E1C[];

s32 fn_8_4A34C(S_fn_8_4A34C_0 *arg0, u32 arg1, u32 arg2, u8 *arg3, u32 arg4) {
    u32 sp14;
    u32 sp10;
    u32 spC;
    u32 sp8;
    s32 var_r3;
    u32 *var_r3_2;
    u32 *var_r3_3;
    u32 temp_r4;
    u32 temp_r4_2;

    sp8 = arg2;
    spC = arg4;
    if ((u32) arg1 > (u32) arg0->f_000) {
        fn_801F7510(__files + 0xA0, lbl_8_rodata_E1C);
        abort();
    }
    var_r3_2 = &sp10;
    temp_r4 = arg0->f_000 - arg1;
    sp10 = temp_r4;
    if ((u32) sp8 < temp_r4) {
        var_r3_2 = &sp8;
    }
    temp_r4_2 = *var_r3_2;
    var_r3_3 = &sp14;
    sp14 = temp_r4_2;
    if ((u32) spC < temp_r4_2) {
        var_r3_3 = &spC;
    }
    var_r3 = memcmp(arg0->f_008 + arg1, arg3, *var_r3_3);
    if (var_r3 == 0) {
        if (sp14 < (u32) spC) {
            var_r3 = -1;
        } else {
            var_r3 = sp14 != spC;
        }
    }
    return var_r3;
}
