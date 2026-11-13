#include "types.h"

extern void *lbl_80386450;
extern f32 lbl_8038A8F8;
extern const f32 lbl_8038A908;

u32 fn_801273B4(void *, void *, void *, s32);
f32 fn_8015ECE4(void *);
s32 fn_8001DA20(u32, void *);

u32 fn_80126B18(u32 arg0, s32 arg1) {
    f32 sp10[15] __attribute__((aligned(16)));
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f4;
    f32 limit;
    s32 temp_r0;
    s32 temp_r7;
    s32 var_ctr;
    s32 var_r5;
    u32 var_r0;
    u32 var_r4;
    u8 *var_r3;
    u8 *var_r6;
    u8 *var_r3_2;

    var_r4 = arg1;
    var_r6 = lbl_80386450;
    if (var_r6 == NULL) {
        return 0U;
    }
    if ((s32) var_r4 < 0) {
        var_r4 = (u32) -(s32) var_r4;
    }
    if ((s32) var_r4 < 0x2710) {
        if (fn_801273B4(&sp10[12], &sp10[1], &sp10, (s32) var_r4) == 0) {
            sp10[12] = lbl_8038A8F8;
            sp10[13] = lbl_8038A8F8;
            sp10[14] = lbl_8038A8F8;
            sp10[1] = lbl_8038A908;
            *sp10 = lbl_8038A908;
        }
    } else {
        var_r5 = 0;
loop_8:
        if (var_r6 != NULL) {
            if (8 <= var_r5) {
                var_r3 = NULL;
            } else if (((u32) (M2C_FIELD(var_r6, s32 *, 0) + 0x10000) != 0xFFFFU) && (var_r3 = M2C_FIELD(var_r6, u8 **, 4), ((var_r3 == NULL) == 0))) {

            } else {
                var_r3 = NULL;
            }
            if ((var_r3 != NULL) && (temp_r0 = M2C_FIELD(var_r3, s32 *, 0x14), ((temp_r0 == NULL) == 0)) && (temp_r7 = M2C_FIELD(var_r3, s32 *, 0x18), ((temp_r7 == 0) == 0)) && (var_r3_2 = var_r3 + temp_r0, var_ctr = temp_r7, ((temp_r7 > 0) != 0))) {
loop_19:
                if ((u32) M2C_FIELD(var_r3_2, u32 *, 0) == var_r4) {
                    sp10[12] = M2C_FIELD(var_r3_2, f32 *, 0xC);
                    sp10[13] = M2C_FIELD(var_r3_2, f32 *, 0x10);
                    sp10[14] = M2C_FIELD(var_r3_2, f32 *, 0x14);
                    if (&sp10[1] != NULL) {
                        sp10[1] = M2C_FIELD(var_r3_2, f32 *, 0x18);
                    }
                    if (&sp10 != NULL) {
                        sp10[0] = M2C_FIELD(var_r3_2, f32 *, 0x1C);
                    }
                } else {
                    var_r3_2 += 0x20;
                    var_ctr -= 1;
                    if (var_ctr == 0) {
                        goto block_25;
                    }
                    goto loop_19;
                }
            } else {
block_25:
                var_r5 += 1;
                var_r6 += 0x18;
                if (8 > var_r5) {
                    goto loop_8;
                }
            }
        }
    }
    if ((s32) arg0 < 0) {
        return 0U;
    }
    if (fn_8001DA20(arg0, &sp10[8]) == 0) {
        sp10[8] = lbl_8038A8F8;
        sp10[9] = lbl_8038A8F8;
        sp10[10] = lbl_8038A8F8;
    }
    var_f4 = sp10[0];
    limit = sp10[1];
    temp_f3 = sp10[8] - sp10[12];
    temp_f2 = sp10[9] - sp10[13];
    sp10[2] = temp_f3;
    sp10[3] = temp_f2;
    sp10[4] = sp10[10] - sp10[14];
    if (var_f4 < lbl_8038A8F8) {
        var_f4 = -var_f4;
    }
    temp_f1 = sp10[3];
    if (temp_f1 < -var_f4) {
        var_r0 = 0xA;
    } else if (temp_f1 > var_f4) {
        var_r0 = 0xB;
    } else {
        sp10[3] = lbl_8038A8F8;
        if (fn_8015ECE4(&sp10[2])  > limit) {
            var_r0 = 1;
        } else {
            var_r0 = -1U;
        }
    }
    return var_r0 >> 0x1FU;
}
