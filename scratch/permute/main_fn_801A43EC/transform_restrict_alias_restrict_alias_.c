#include "types.h"

typedef struct S_fn_801A43EC_0 {
    u8 pad_000[0x4];
    s32 f_004;
    u8 pad_008[0x4];
    s32 f_00C;
    u8 pad_010[0x32];
    s16 f_042;
    s16 f_044;
} S_fn_801A43EC_0;
extern s32 fn_80197F5C();
extern s32 fn_8019815C();
extern void fn_801A550C();

void fn_801A43EC(S_fn_801A43EC_0 * __restrict arg0) {
    S_fn_801A43EC_0 *self = arg0;
    u32 spC;
    s32 sp8;
    s16 temp_r5;
    s16 temp_r5_2;
    s16 temp_r5_3;
    s32 *var_r29;
    s32 temp_r30;
    s32 temp_r3;
    u32 var_r28;

    temp_r30 = fn_8019815C((void *) self->f_004);
    var_r29 = &sp8;
    var_r28 = 0;
    do {
        temp_r3 = fn_80197F5C((u32) self->f_004, var_r28);
        var_r28 += 1;
        *var_r29 = (s32) (s16) temp_r3;
        var_r29 += 4;
    } while ((s32) var_r28 < 2);
    if (temp_r30 == 1) {
        temp_r5 = self->f_042;
        if ((temp_r5 == -0x80) && (sp8 == -0x80)) {
            fn_801A550C((u32) self->f_00C, 0U, 0U);
            return;
        }
        if ((temp_r5 != -0x80) && (sp8 == -0x80)) {
            fn_801A550C((u32) self->f_00C, 0U);
            return;
        }
        if ((temp_r5 == -0x80) && (sp8 != -0x80)) {
            fn_801A550C((u32) self->f_00C, 0U, (u32) sp8);
            return;
        }
        fn_801A550C((u32) self->f_00C, 0U, temp_r5 + sp8);
        return;
    }
    temp_r5_2 = self->f_042;
    if ((temp_r5_2 == -0x80) && (sp8 == -0x80)) {
        fn_801A550C((u32) self->f_00C, 0U, -0xFU);
    } else if ((temp_r5_2 != -0x80) && (sp8 == -0x80)) {
        fn_801A550C((u32) self->f_00C, 0U);
    } else if ((temp_r5_2 == -0x80) && (sp8 != -0x80)) {
        fn_801A550C((u32) self->f_00C, 0U, (u32) sp8);
    } else {
        fn_801A550C((u32) self->f_00C, 0U, temp_r5_2 + sp8);
    }
    temp_r5_3 = self->f_044;
    if ((temp_r5_3 == -0x80) && (spC == -0x80)) {
        fn_801A550C((u32) self->f_00C, 1U, 0xFU);
        return;
    }
    if ((temp_r5_3 != -0x80) && (spC == -0x80)) {
        fn_801A550C((u32) self->f_00C, 1U);
        return;
    }
    if ((temp_r5_3 == -0x80) && (spC != -0x80)) {
        fn_801A550C((u32) self->f_00C, 1U, (u32) spC);
        return;
    }
    fn_801A550C((u32) self->f_00C, 1U, temp_r5_3 + spC);
}
