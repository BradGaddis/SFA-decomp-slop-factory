#include "types.h"

typedef struct S_fn_801DCFD4_0 {
    s32 f_000;
    s32 f_004;
    u8 pad_008[0x4];
    s32 f_00C;
    u8 pad_010[0x10];
    u8 f_020;
    u8 pad_021[0x3];
    u8 f_024;
} S_fn_801DCFD4_0;
typedef struct S_fn_801DCFD4_2 {
    s32 f_000;
} S_fn_801DCFD4_2;
typedef struct S_fn_801DCFD4_5 {
    u8 pad_000[0x198];
    u8 f_198;
    u8 pad_199[0x3F];
    u8 f_1D8;
} S_fn_801DCFD4_5;

s32 fn_801DCFD4(S_fn_801DCFD4_0 *arg0, s32 arg1, S_fn_801DCFD4_2 *arg2, s32 arg3, s32 arg4, S_fn_801DCFD4_5 *arg5, s32 arg6) {
    s32 temp_r0;
    s32 temp_r3;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r6;
    s32 var_r8;
    u32 var_r0_3;
    u8 temp_r0_2;
    void *var_r3;

    var_r6 = 0;
    arg2->f_000 = 0;
    temp_r0 = arg0->f_000;
    var_r8 = arg0->f_004;
    if (temp_r0 < 2) {
        if (temp_r0 < -1) {
            goto block_4;
        }
    } else {
block_4:
        var_r6 = 1;
    }
    if (var_r6 == 0) {
        var_r0 = 0;
    } else {
        temp_r3 = arg0->f_00C;
        var_r0_2 = 0;
        if ((temp_r3 == 0x6B) || (temp_r3 >= 0x6E)) {
            var_r0_2 = 1;
        }
        if (var_r0_2 == 0) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
    }
    if (var_r0 == 0) {
        var_r3 = NULL;
    } else {
        var_r3 = NULL;
        var_ctr = 0xD;
loop_16:
        if ((u8) M2C_FIELD(var_r8, u8 *, 0x198) == (u8) arg1) {
            var_r3 = (void *)(var_r8 + 0x180);
        } else if ((u8) M2C_FIELD(var_r8, u8 *, 0x1D8) == (u8) arg1) {
            var_r3 = (void *)(var_r8 + 0x1C0);
        } else {
            var_r8 += 0x80;
            var_ctr -= 1;
            if (var_ctr != 0) {
                goto loop_16;
            }
        }
    }
    if (var_r3 == NULL) {
        return 0;
    }
    if (((u8) arg1 >= 0xC0U) && ((u8) arg1 <= 0xDFU)) {
        var_r0_3 = 0xC0U;
    } else if (((u8) arg1 >= 0xE0U) && ((u8) arg1 <= 0xEFU)) {
        var_r0_3 = 0xE0U;
    } else if (((u8) arg1 == 0xBD) || ((u8) arg1 == 0xBF)) {
        var_r0_3 = 0xBDU;
    } else {
        var_r0_3 = 0U;
    }
    if (var_r0_3 != 0xE0U) {
        var_r0_4 = 0;
    } else {
        temp_r0_2 = M2C_FIELD(var_r3, u8 *, 0x20);
        if (temp_r0_2 > 1U) {
            var_r0_4 = 0;
        } else if (temp_r0_2 == 0) {
            var_r0_4 = 0;
        } else {
            var_r0_4 = 1;
        }
    }
    if (var_r0_4 == 0) {
        return 0;
    }
    arg2->f_000 = (s32) M2C_FIELD(var_r3, u8 *, 0x24);
    return 1;
}
