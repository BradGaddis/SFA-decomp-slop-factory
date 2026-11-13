#include "types.h"

extern f32 lbl_80385768;
extern s32 *lbl_80386460;
extern const f32 lbl_8038A918;

u32 fn_801278A0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 sp24;
    void *sp20;
    void *sp1C;
    s32 sp18;
    f32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f31;
    s32 *(*temp_r12)(s32 *);
    s32 *(*temp_r12_2)(s32 *, s32 *, s32 *);
    s32 *(*temp_r12_3)(s32 *, s32 *, s32 *);
    s32 *(*temp_r12_4)(s32 *, s32 *, s32 *);
    s32 *temp_r31;
    s32 *temp_r6;
    s32 *var_r3;
    s32 *var_r5;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = (void *)(fn_80127C90((void *) arg0));
    M2C_FIELD(temp_r3, s8 *, 0xC) = 0;
    M2C_FIELD(temp_r3, s32 *, 4) = 0;
    M2C_FIELD(temp_r3, s32 *, 8) = 0;
    sp18 = 1;
    temp_r3_2 = M2C_FIELD(temp_r3, void **, 0);
    sp1C = temp_r3_2;
    sp20 = temp_r3_2;
    sp24 = lbl_8038A918;
    var_r3 = (int *)(fn_80127C90(temp_r3_2));
    temp_r31 = var_r3;
    if (temp_r31 != NULL) {
        if (sp24 > lbl_80385768) {
            var_r3 = (int *)(malloc(0x18));
            M2C_FIELD(var_r3, s32 *, 0) = sp18;
            M2C_FIELD(var_r3, void **, 8) = sp20;
            M2C_FIELD(var_r3, void **, 4) = sp1C;
            M2C_FIELD(var_r3, f32 *, 0xC) = sp24;
            M2C_FIELD(var_r3, s32 *, 0x14) = 0;
            M2C_FIELD(var_r3, s8 *, 0x10) = 0;
            var_r5 = lbl_80386460;
            if (var_r5 != NULL) {
loop_9:
                temp_r6 = M2C_FIELD(var_r5, s32 **, 0x14);
                if (temp_r6 == NULL) {
                    M2C_FIELD(var_r5, s32 **, 0x14) = var_r3;
                    return (u32) var_r3;
                }
                if (((u8) M2C_FIELD(var_r5, u8 *, 0x10) != 0) || ((s32) M2C_FIELD(var_r5, s32 *, 0) != (s32) M2C_FIELD(var_r3, s32 *, 0)) || ((u32) M2C_FIELD(var_r5, u32 *, 8) != (void *) M2C_FIELD(var_r3, void **, 8)) || ((u32) M2C_FIELD(var_r5, u32 *, 4) != (void *) M2C_FIELD(var_r3, void **, 4))) {
                    var_r5 = temp_r6;
                    goto loop_9;
                }
                /* Duplicate return node #26. Try simplifying control flow for better match */
                return (u32) var_r3;
            }
            lbl_80386460 = var_r3;
            return (u32) var_r3;
        }
        temp_r12 = M2C_FIELD(temp_r31, s32 *(**)(s32 *), 0x14);
        if (temp_r12 == NULL) {
            var_r3 = NULL;
        } else {
            var_r3 = temp_r12(&sp18);
        }
        if ((u8) var_r3 == 0) {
            temp_r12_2 = M2C_FIELD(temp_r31, s32 *(**)(s32 *, s32 *, s32 *), 0x14);
            if (temp_r12_2 != NULL) {
                var_r3 = temp_r12_2(temp_r31, NULL, &sp18);
            }
        }
        temp_f31 = lbl_8038A918;
loop_23:
        if ((u8) M2C_FIELD(temp_r31, u8 *, 0xC) != 0) {
            temp_r4 = M2C_FIELD(temp_r31, s32 *, 0);
            sp10 = temp_r4;
            spC = temp_r4;
            sp14 = temp_f31;
            M2C_FIELD(temp_r31, u8 *, 0xC) = 0U;
            sp8 = 2;
            temp_r12_3 = M2C_FIELD(temp_r31, s32 *(**)(s32 *, s32 *, s32 *), 0x14);
            if (temp_r12_3 != NULL) {
                temp_r12_3(temp_r31, M2C_FIELD(temp_r31, s32 **, 4), &sp8);
            }
            var_r3 = M2C_FIELD(temp_r31, s32 **, 8);
            M2C_FIELD(temp_r31, s32 **, 4) = var_r3;
            sp8 = 1;
            temp_r12_4 = M2C_FIELD(temp_r31, s32 *(**)(s32 *, s32 *, s32 *), 0x14);
            if (temp_r12_4 != NULL) {
                var_r3 = temp_r12_4(temp_r31, &sp8);
            }
            goto loop_23;
        }
        /* Duplicate return node #26. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
