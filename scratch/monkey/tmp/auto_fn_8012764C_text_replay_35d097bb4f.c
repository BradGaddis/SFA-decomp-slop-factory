#include "types.h"
extern u32 saved_reg_lr;

extern f32 lbl_80385768;
extern s32 *lbl_80386460;
extern const f32 lbl_8038A918;

u32 fn_8012764C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f31;
    s32 *temp_r3_2;
    s32 *temp_r6;
    s32 *var_r29;
    s32 *var_r30;
    s32 *var_r5;
    s32 temp_r4;
    u32 temp_r3;
    u32 var_r3;
    u8 (*temp_r12)(s32 *, s32 *, s32 *);
    u8 (*temp_r12_2)(s32 *, s32 *, s32 *);
    u8 (*temp_r12_3)(s32 *, s32 *, s32 *);
    u8 (*temp_r12_4)(s32 *, s32 *, s32 *);
    u8 var_r3_2;

    var_r3 = arg0;
    var_r30 = lbl_80386460;
    var_r29 = NULL;
loop_31:
    if (var_r30 != NULL) {
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(var_r30, f32 *, 0xC) == lbl_80385768) {
            M2C_FIELD(var_r30, s8 *, 0x10) = 1;
            temp_r3 = fn_80127C90(M2C_FIELD(var_r30, u32 *, 8));
            if (temp_r3 != 0) {
                if (M2C_FIELD(var_r30, f32 *, 0xC) > lbl_80385768) {
                    temp_r3_2 = (int *)(fn_801F1ACC(0x18));
                    M2C_FIELD(temp_r3_2, s32 *, 0) = M2C_FIELD(var_r30, s32 *, 0);
                    M2C_FIELD(temp_r3_2, u32 *, 8) = (u32) M2C_FIELD(var_r30, u32 *, 8);
                    M2C_FIELD(temp_r3_2, u32 *, 4) = (u32) M2C_FIELD(var_r30, u32 *, 4);
                    M2C_FIELD(temp_r3_2, f32 *, 0xC) = (f32) M2C_FIELD(var_r30, f32 *, 0xC);
                    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 0;
                    M2C_FIELD(temp_r3_2, s8 *, 0x10) = 0;
                    var_r5 = lbl_80386460;
                    if (var_r5 != NULL) {
loop_11:
                        temp_r6 = M2C_FIELD(var_r5, s32 **, 0x14);
                        if (temp_r6 == NULL) {
                            M2C_FIELD(var_r5, s32 **, 0x14) = temp_r3_2;
                        } else if (((u8) M2C_FIELD(var_r5, u8 *, 0x10) != 0) || ((s32) M2C_FIELD(var_r5, s32 *, 0) != (s32) M2C_FIELD(temp_r3_2, s32 *, 0)) || ((u32) M2C_FIELD(var_r5, u32 *, 8) != (u32) M2C_FIELD(temp_r3_2, u32 *, 8)) || ((u32) M2C_FIELD(var_r5, u32 *, 4) != (u32) M2C_FIELD(temp_r3_2, u32 *, 4))) {
                            var_r5 = temp_r6;
                            goto loop_11;
                        }
                    } else {
                        lbl_80386460 = temp_r3_2;
                    }
                } else {
                    temp_r12 = M2C_FIELD(temp_r3, u8 (**)(s32 *, s32 *, s32 *), 0x14);
                    if (temp_r12 == NULL) {
                        var_r3_2 = 0;
                    } else {
                        var_r3_2 = temp_r12(var_r30);
                    }
                    if (var_r3_2 == 0) {
                        temp_r12_2 = M2C_FIELD(temp_r3, u8 (**)(s32 *, s32 *, s32 *), 0x14);
                        if (temp_r12_2 != NULL) {
                            temp_r12_2((s32 *) temp_r3, NULL, var_r30);
                        }
                    }
                    temp_f31 = lbl_8038A918;
loop_25:
                    if ((u8) M2C_FIELD(temp_r3, u8 *, 0xC) != 0) {
                        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
                        sp10 = temp_r4;
                        spC = temp_r4;
                        sp14 = temp_f31;
                        M2C_FIELD(temp_r3, u8 *, 0xC) = 0U;
                        sp8 = 2;
                        temp_r12_3 = M2C_FIELD(temp_r3, u8 (**)(s32 *, s32 *, s32 *), 0x14);
                        if (temp_r12_3 != NULL) {
                            temp_r12_3((s32 *) temp_r3, M2C_FIELD(temp_r3, s32 **, 4), &sp8);
                        }
                        M2C_FIELD(temp_r3, s32 **, 4) = (s32 *) M2C_FIELD(temp_r3, s32 **, 8);
                        sp8 = 1;
                        temp_r12_4 = M2C_FIELD(temp_r3, u8 (**)(s32 *, s32 *, s32 *), 0x14);
                        if (temp_r12_4 != NULL) {
                            temp_r12_4((s32 *) temp_r3, &sp8);
                        }
                        goto loop_25;
                    }
                }
            }
            if (var_r29 != NULL) {
                M2C_FIELD(var_r29, s32 **, 0x14) = (s32 *) M2C_FIELD(var_r30, s32 **, 0x14);
                var_r3 = fn_801F1A5C((s32) var_r30);
                var_r30 = M2C_FIELD(var_r29, s32 **, 0x14);
            } else {
                lbl_80386460 = M2C_FIELD(var_r30, s32 **, 0x14);
                var_r3 = fn_801F1A5C((s32) var_r30);
                var_r30 = lbl_80386460;
            }
        } else if (var_r30 != NULL) {
            var_r29 = var_r30;
            var_r30 = M2C_FIELD(var_r30, s32 **, 0x14);
        }
        goto loop_31;
    }
    return var_r3;
}
