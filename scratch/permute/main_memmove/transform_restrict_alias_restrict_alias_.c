#include "types.h"

typedef struct S_memmove_0 {
    u8 pad_000[0x1];
    u8 f_001;
} S_memmove_0;
typedef struct S_memmove_1 {
    u8 pad_000[0x1];
    u8 f_001;
} S_memmove_1;
extern s32 fn_801F7040(s32, s32, s32, s32);
extern s32 fn_801F70EC(s32, s32, s32, s32);
extern s32 fn_801F71AC(s32, s32, s32, s32);
extern s32 fn_801F7254(s32, s32, s32, s32);

s32 memmove(S_memmove_0 * __restrict arg0, S_memmove_1 * __restrict arg1, s32 arg2, s32 arg3, s32 arg4) {
    S_memmove_0 *self = arg0;
    u8 *var_r3_2;
    u8 *var_r4_2;
    u8 *var_r3;
    u8 *var_r4;
    s32 temp_r6;
    s32 temp_r7;
    s32 var_r5;
    s32 var_r5_2;
    u8 temp_r0;
    u8 temp_r0_2;

    temp_r6 = (s32) self ^ (s32) arg1;
    temp_r7 = (u32) arg1 < (u32) self;
    if ((u32) arg2 >= 0x20U) {
        if (temp_r6 & 3) {
            if (temp_r7 == 0) {
                fn_801F70EC((s32) self, (s32) arg1, arg2, temp_r6);
            } else {
                fn_801F7040((s32) self, (s32) arg1, arg2, temp_r6);
            }
        } else if (temp_r7 == 0) {
            fn_801F7254((s32) self, (s32) arg1, arg2, temp_r6);
        } else {
            fn_801F71AC((s32) self, (s32) arg1, arg2, temp_r6);
        }
        return (s32) self;
    }
    if (temp_r7 == 0) {
        var_r3 = (unsigned char *) (arg1 - 1);
        var_r4 = (unsigned char *) (self - 1);
        var_r5 = arg2 + 1;
loop_12:
        var_r5 -= 1;
        if (var_r5 != 0) {
            temp_r0 = M2C_FIELD(var_r3, u8 *, 1);
            var_r3 += 1;
            var_r4 += 1;
            M2C_FIELD(var_r4, u8 *, 1) = temp_r0;
            goto loop_12;
        }
    } else {
        var_r3_2 = &arg1->pad_000[arg2];
        var_r4_2 = &self->pad_000[arg2];
        var_r5_2 = arg2 + 1;
loop_16:
        var_r5_2 -= 1;
        if (var_r5_2 != 0) {
            temp_r0_2 = M2C_FIELD(var_r3_2, u8 *, -1);
            var_r3_2 -= 1;
            var_r4_2 -= 1;
            M2C_FIELD(var_r4_2, u8 *, -1) = temp_r0_2;
            goto loop_16;
        }
    }
    return (s32) self;
}
