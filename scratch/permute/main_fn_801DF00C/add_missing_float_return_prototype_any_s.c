#include "types.h"

typedef struct S_fn_801DF00C_0 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
    s32 f_00C;
} S_fn_801DF00C_0;
typedef struct S_fn_801DF00C_1 {
    s32 f_000;
} S_fn_801DF00C_1;
extern s32 memcmp();
extern s32 memset();
extern void * fn_801FA628();
extern void memcpy();
extern u8 lbl_8021A994[];
extern u8 lbl_8021A99C[];

s32 fn_801DF00C(S_fn_801DF00C_0 *arg0, S_fn_801DF00C_1 *arg1) {
    s8 sp8;
    s32 temp_r0;
    s32 temp_r30;
    s32 temp_r31;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 var_r3;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 temp_r30_2;
    u8 temp_r31_2;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 var_r26;
    u8 var_r27;
    u8 var_r28;
    u8 var_r29;
    u8 *temp_r3;

    arg1->f_000 = 0;
    if ((s32) (arg0->f_000 == 0) == 1) {
        return 0;
    }
    if ((u32) arg0->f_008 < 0x800U) {
        arg0->f_000 = -1;
        return 0;
    }
    if (memcmp(arg0->f_004 + 0x20, lbl_8021A99C, 0x18) != 0) {
        arg0->f_000 = -1;
        return 0;
    }
    var_r3 = 0;
    arg0->f_000 = 2;
    var_r27 = 0;
    var_r26 = 0;
    temp_r31 = arg0->f_004;
    sp8 = 0;
    temp_r30 = temp_r31 + 0x60;
    temp_r0 = arg0->f_000;
    if (temp_r0 < 2) {
        if (temp_r0 < -1) {
            goto block_10;
        }
    } else {
block_10:
        var_r3 = 1;
    }
    if (var_r3 == 0) {
        var_r0 = 0;
    } else {
        memset((s32) &sp8, 0, 0x21);
        memcpy((s32) &sp8, temp_r30, 0x20);
        var_r0 = 1;
    }
    if (var_r0 == 0) {
        var_r0_2 = 0;
    } else {
        temp_r30_2 = M2C_FIELD(temp_r31, u8 *, 0x38);
        temp_r31_2 = M2C_FIELD(temp_r31, u8 *, 0x39);
        /* add `extern f32 fn_801FA628(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_801FA628(&sp8, (s8 *) lbl_8021A994);
        if (temp_r3 == NULL) {
            var_r0_3 = 0;
        } else {
            var_r4 = temp_r3 + 4;
            var_r29 = 0;
loop_19:
            temp_r3_2 = *var_r4;
            if (((s8) temp_r3_2 != 0x2E) && ((s8) temp_r3_2 != 0x20) && ((s8) temp_r3_2 != 0)) {
                var_r0_4 = 0;
                if (((s8) temp_r3_2 >= 0x30) && ((s8) temp_r3_2 <= 0x39)) {
                    var_r0_4 = 1;
                }
                if (var_r0_4 != 0) {
                    var_r4 += 1;
                    var_r29 = ((s8) temp_r3_2 + (var_r29 * 0xA)) - 0x30;
                    goto loop_19;
                }
            }
            var_r4_2 = var_r4 + 1;
            var_r28 = 0;
loop_28:
            temp_r3_3 = *var_r4_2;
            if (((s8) temp_r3_3 != 0x2E) && ((s8) temp_r3_3 != 0x20) && ((s8) temp_r3_3 != 0)) {
                var_r0_5 = 0;
                if (((s8) temp_r3_3 >= 0x30) && ((s8) temp_r3_3 <= 0x39)) {
                    var_r0_5 = 1;
                }
                if (var_r0_5 != 0) {
                    var_r4_2 += 1;
                    var_r28 = ((s8) temp_r3_3 + (var_r28 * 0xA)) - 0x30;
                    goto loop_28;
                }
            }
            var_r0_3 = 1;
        }
        if (var_r0_3 == 0) {
            var_r0_2 = 0;
        } else {
            if ((s32) (temp_r31_2 + (temp_r30_2 * 0x64)) >= (s32) (var_r28 + (var_r29 * 0x64))) {
                var_r27 = temp_r30_2;
                var_r26 = temp_r31_2;
            } else {
                var_r27 = var_r29;
                var_r26 = var_r28;
            }
            var_r0_2 = 1;
        }
    }
    if (var_r0_2 == 0) {
        return 0;
    }
    arg0->f_00C = var_r26 + (var_r27 * 0x64);
    arg1->f_000 = 1;
    return 1;
}
