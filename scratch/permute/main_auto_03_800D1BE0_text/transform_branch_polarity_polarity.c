#include "types.h"

u32 fn_800D1BE0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u32 *var_r10;
    u32 *var_r7_5;
    u32 *var_r8;
    u32 *var_r9;
    u8 var_r6;
    u8 var_r7;
    u8 var_r7_2;
    u8 var_r7_3;
    u8 var_r7_4;

    var_r9 = M2C_FIELD(arg0, u32 **, 0);
    var_r7 = 0;
    if ((var_r9 != NULL) && ((u32) *var_r9 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r7 = 1;
    }
    if (var_r7 != 0) {
        var_r7_2 = 0;
        if ((var_r9 != NULL) && ((u32) *var_r9 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r7_2 = 1;
        }
        if (var_r7_2 != 0) {

        } else {
            var_r9 = NULL;
        }
        var_r10 = M2C_FIELD(arg0, u32 **, 0);
        var_r7_3 = 0;
        M2C_FIELD(var_r9, u8 *, 0x158) = (u8) arg1;
        if ((var_r10 != NULL) && ((u32) *var_r10 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r7_3 = 1;
        }
        if (var_r7_3 != 0) {

        } else {
            var_r10 = NULL;
        }
        var_r8 = M2C_FIELD(arg0, u32 **, 0);
        var_r7_4 = 0;
        M2C_FIELD(var_r10, s8 *, 0x159) = (s8) arg1;
        if ((var_r8 != NULL) && ((u32) *var_r8 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r7_4 = 1;
        }
        if (var_r7_4 != 0) {

        } else {
            var_r8 = NULL;
        }
        var_r7_5 = M2C_FIELD(arg0, u32 **, 0);
        var_r6 = 0;
        M2C_FIELD(var_r8, s8 *, 0x15A) = (s8) arg1;
        if ((var_r7_5 != NULL) && ((u32) *var_r7_5 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r6 = 1;
        }
        if (var_r6 != 0) {

        } else {
            var_r7_5 = NULL;
        }
        M2C_FIELD(var_r7_5, s8 *, 0x15B) = (s8) arg2;
        return arg0;
    }
    return arg0;
}

void fn_800D1CF0(void *__restrict arg0, s8 arg1) {
    u32 *var_r7;
    u8 var_r6;
    u8 var_r6_2;

    var_r7 = M2C_FIELD(arg0, u32 **, 0);
    var_r6 = 0;
    if ((var_r7 != NULL) && ((u32) *var_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r6 = 1;
    }
    if (!(var_r6 != 0)) {
        return arg0;
    }
        var_r6_2 = 0;
        if ((var_r7 != NULL) && ((u32) *var_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r6_2 = 1;
        }
        if (var_r6_2 != 0) {
        } else {
        var_r7 = NULL;
        }
        M2C_FIELD(var_r7, s8 *, 0x4C) = arg1;
        }
        }
        u32 fn_800D1D54(u32 arg0, u32 arg1) {
        u32 *var_r7;
        u8 var_r6;
        u8 var_r6_2;
        var_r7 = M2C_FIELD(arg0, u32 **, 0);
        var_r6 = 0;
        if ((var_r7 != NULL) && ((u32) *var_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r6 = 1;
        }
        if (var_r6 != 0) {
        var_r6_2 = 0;
        if ((var_r7 != NULL) && ((u32) *var_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r6_2 = 1;
        }
        if (var_r6_2 != 0) {
        } else {
        var_r7 = NULL;
        }
        M2C_FIELD(var_r7, s16 *, 0x4A) = (s16) arg1;
        return arg0;
}
