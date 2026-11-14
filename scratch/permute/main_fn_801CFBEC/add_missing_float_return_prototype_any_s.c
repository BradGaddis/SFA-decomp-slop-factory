#include "types.h"

u32 fn_801CFBEC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    M2C_UNK sp8;
    s32 temp_r21;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r22;
    s32 var_r23;
    s32 var_r31;
    s32 var_r3;
    u32 var_r0;
    u8 temp_r0;
    u32 b0;
    void *temp_r20;
    void *temp_r30;

    u8 *sp14;
    u8 *sp10;
    if (fn_801D946C((void *) arg0, 5) == 0) {
        return 1U;
    }
    temp_r30 = M2C_FIELD(arg0, void **, 0x1F74);
    if ((s32) M2C_FIELD(temp_r30, s32 *, 0x34) == -1) {
        temp_r3 = fn_801D946C((void *) arg0, 0x3B);
        switch (temp_r3) {                          /* irregular */
        case 1:
            var_r0 = arg1;
            break;
        case 2:
            temp_r20 = M2C_FIELD(arg0, void **, 0x1F74);
            var_r22 = 0;
            var_r23 = 0;
            temp_r21 = M2C_FIELD(temp_r20, s32 *, 0);
            var_r31 = 0;
            do {
                fn_801B209C(temp_r21, &sp8, var_r31);
                var_r0_2 = (int) (sp10);
                if (var_r22 > var_r0_2) {
                    var_r0_2 = var_r22;
                }
                var_r3 = (int) (sp14);
                var_r22 = var_r0_2;
                if (var_r23 > var_r3) {
                    var_r3 = var_r23;
                }
                var_r31 += 1;
                var_r23 = var_r3;
            } while (var_r31 < 3);
            M2C_FIELD(temp_r20, s32 *, 8) = var_r22;
            M2C_FIELD(temp_r20, s32 *, 4) = var_r3;
            if ((s32) M2C_FIELD(temp_r20, s32 *, 4) >= 2) {
                var_r0 = 2;
            } else {
                var_r0 = arg1;
            }
            break;
        default:
            var_r0 = arg1;
            break;
        }
        M2C_FIELD(temp_r30, s32 *, 0x34) = (s32) var_r0;
    }
    if ((s32) M2C_FIELD(temp_r30, s32 *, 0x2C) == -1) {
        M2C_FIELD(temp_r30, s32 *, 0x2C) = (s32) arg1;
    }
    /* add `extern f32 fn_801D946C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_801D946C((void *) arg0, 0x1D);
    if (temp_r3_2 != -1) {
        if (fn_801D946C((void *) arg0, 0x37) != 0) {
            var_r0_3 = (s32) arg1 < M2C_FIELD(temp_r30, s32 *, 0x24);
        } else {
            var_r0_3 = arg1 == M2C_FIELD(temp_r30, s32 *, 0x2C);
        }
        if ((var_r0_3 != 0) && ((s32) M2C_FIELD(temp_r30, s32 *, 0x34) != temp_r3_2)) {
            if ((s32) arg3 < 4) {
                var_r0_4 = 0;
            } else if ((u8) M2C_FIELD(arg2, u8 *, 0) != 0) {
                var_r0_4 = 0;
            } else if ((u8) M2C_FIELD(arg2, u8 *, 1) != 0) {
                var_r0_4 = 0;
            } else if ((u8) M2C_FIELD(arg2, u8 *, 2) != 1) {
                var_r0_4 = 0;
            } else {
                temp_r0 = M2C_FIELD(arg2, u8 *, 3);
                if (temp_r0 == 0xB3) {
                    var_r0_4 = 1;
                } else {
                    var_r0_4 = temp_r0 == 0xB8;
                }
            }
            if (var_r0_4 != 0) {
                M2C_FIELD(temp_r30, s32 *, 0x34) = temp_r3_2;
            }
        }
    }
    M2C_FIELD(temp_r30, s32 *, 0x24) = (s32) arg1;
    if ((s32) M2C_FIELD(temp_r30, s32 *, 0x34) != (s32) arg1) {
        return 1U;
    }
    return fn_801CF6F0(arg0, M2C_FIELD(arg0, u32 *, 0x1F80), arg2, arg3, arg4, arg5);
}
