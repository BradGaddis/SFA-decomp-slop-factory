#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct S_fn_8_3AFC0_0 {
    u8 pad_000[0x4];
    u8 * f_004;
} S_fn_8_3AFC0_0;
typedef struct S_fn_8_3AFC0_1 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
    u8 * f_00C;
} S_fn_8_3AFC0_1;
typedef struct T_fn_8_3AFC0 {
    s32 a;
    s32 b;
    s32 c;
    u8 *d;
    s32 e;
} T_fn_8_3AFC0;
#define T T_fn_8_3AFC0
extern s32 fn_8_4D73C(s32, s32, s32, s32, s32, s32, s32, s32);

u32 fn_8_3AFC0(S_fn_8_3AFC0_0 * __restrict arg0, S_fn_8_3AFC0_1 * __restrict arg1) {
    S_fn_8_3AFC0_0 *self = arg0;
    T sp;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r10_3;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 var_r5;
    s32 var_r6;
    u8 **var_r0;
    u8 *temp_r9_3;
    u8 *var_r11;
    u8 *var_r7;
    u8 var_r8;
    u8 var_r5_2;

    temp_r10 = arg1->f_004;
    var_r7 = NULL;
    var_r0 = &(*self).f_004;
    var_r5 = 1;
    var_r6 = 1;
    var_r11 = self->f_004;
    while (var_r11 != NULL) {
        var_r0 = (u8 **) var_r11;
        if ((temp_r10 != -1) && (temp_r9 = M2C_FIELD(var_r11, s32 *, 0x10), ((temp_r9 == -1) == 0))) {
            var_r5_2 = temp_r10 < temp_r9;
        } else if ((temp_r10 != -1) && ((s32) M2C_FIELD(var_r11, s32 *, 0x10) == -1)) {
            var_r5_2 = 1;
        } else if ((temp_r10 == -1) && ((s32) M2C_FIELD(var_r11, s32 *, 0x10) != -1)) {
            var_r5_2 = 0;
        } else {
            var_r5_2 = (u32) arg1->f_00C < (u32) M2C_FIELD(var_r11, u32 *, 0x18);
        }
        if (var_r5_2) {
            var_r11 = M2C_FIELD(var_r11, u8 **, 0);
            var_r5 = 1;
        } else {
            var_r7 = var_r11;
            var_r11 = M2C_FIELD(var_r11, u8 **, 4);
            var_r5 = 0;
            var_r6 = 0;
        }
    }
    if (var_r7 != NULL) {
        temp_r9_2 = M2C_FIELD(var_r7, s32 *, 0x10);
        if ((temp_r9_2 != -1) && (temp_r10_2 = M2C_FIELD(arg1, volatile s32 *, 0x4), ((temp_r10_2 == -1) == 0))) {
            var_r8 = temp_r9_2 < temp_r10_2;
        } else if ((temp_r9_2 != -1) && ((s32) M2C_FIELD(arg1, volatile s32 *, 0x4) == -1)) {
            var_r8 = 1;
        } else if ((temp_r9_2 == -1) && ((s32) M2C_FIELD(arg1, volatile s32 *, 0x4) != -1)) {
            var_r8 = 0;
        } else {
            var_r8 = (u32) M2C_FIELD(var_r7, u32 *, 0x18) < (u32) M2C_FIELD(arg1, volatile u32 *, 0xC);
        }
        if (var_r8 == 0) {
            return (u32) (var_r7 + 12);
        }
    }
    sp.a = arg1->f_000;
    sp.b = arg1->f_004;
    sp.c = arg1->f_008;
    sp.d = arg1->f_00C;
    sp.e = 0;
    return (u32) (fn_8_4D73C((s32) self, (s32) var_r0, var_r5, var_r6, (s32) &sp, 0,
                            (s32) arg1->f_00C, arg1->f_008) + 12);
}
