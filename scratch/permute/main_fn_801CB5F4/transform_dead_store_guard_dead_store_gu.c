#include "types.h"

extern M2C_UNK fn_801CB768;
u32 fn_801CB5F4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 spC;
    u32 var_r21;
    s32 __attribute__((aligned(16))) temp_r4;
    s32 var_r26;
    u32 var_r22;
    u32 temp_r23;
    u32 temp_r28;
    u32 var_ctr;
    M2C_UNK sp8;
    s32 var_r5;
    u32 var_r24;
    u32 var_r25;
    void *temp_r31;
    u32 var_r3;

    var_r3 = arg0;
    temp_r28 = var_r3;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    temp_r31 = M2C_FIELD(var_r3, void **, 0x1FFC);
    if ((s32) arg2 >= 0x120) {
        if (fn_801A21B4(arg1, arg2, (u32) &spC) != 0) {
            var_r5 = spC;
        } else if (fn_801CDFF0((void *) temp_r28) >= 0x6C) {
            var_r5 = 0;
        } else {
            var_r26 = 0;
            var_r21 = arg1;
            var_r25 = 0;
            temp_r23 = arg1 + arg2;
            var_r24 = 0;
loop_14:
            if (var_r21 < (u32) (arg1 + 0x24)) {
                var_r22 = var_r21;
                var_r26 = 0;
                var_ctr = (u32) ((temp_r23 + 0x11) - var_r21) / 18U;
                if (var_r21 < temp_r23) {
loop_7:
                    if ((s8) M2C_FIELD(var_r22, M2C_UNK *, 0) < 0) {
                        var_r26 = 1;
                        if ((fn_801A2184(var_r22, 0x12U) != 0) && (var_r25 < var_r22)) {
                            var_r25 = var_r22;
                            var_r24 = var_r21;
                        }
                    } else {
                        var_r22 += 0x12;
                        var_ctr -= 1;
                        if (var_ctr) {
                            goto loop_7;
                        }
                    }
                }
                if (var_r26 != 0) {
                    var_r21 += 2;
                    goto loop_14;
                }
            }
            if (var_r26 != 0) {
                if ((var_r24 == 0)) {
                    fn_801CEB3C((s32) temp_r28, -0xFFF3F6);
                    var_r21 = arg1;
                } else {
                    var_r21 = var_r24;
                }
            }
            var_r5 = var_r21 - arg1;
        }
        M2C_FIELD(temp_r31, u32 (**)(u32, u32, u32, u32), 0x3C) = (unsigned int (*)(unsigned int, unsigned int, unsigned int, unsigned int)) (fn_801CB768);
        M2C_FIELD(arg3, M2C_UNK *, 0) = var_r5;
        temp_r4 = M2C_FIELD(temp_r28, s32 *, 0x9C0);
        var_r3 = M2C_FIELD(temp_r28, s32 *, 0x9C4) + var_r5;
        M2C_FIELD(temp_r28, u32 *, 0x9C4) = var_r3;
        if (M2C_FIELD(temp_r28, u32 *, 0x9C4)) M2C_FIELD(temp_r28, s32 *, 0x9C0) = (s32) (temp_r4 + (var_r5 >> 0x1F) + M2C_CARRY);
    }
    return var_r3;
}
