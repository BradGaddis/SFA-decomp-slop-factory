#include "types.h"

typedef struct S_fn_801944B8_0 {
    u8 pad_000[0x8];
    s32 f_008;
    u8 pad_00C[0x4];
    f32 f_010;
    s16 f_014;
    u8 pad_016[0x6];
    u16 f_01C;
} S_fn_801944B8_0;
extern s32 lbl_80386B48;

void fn_801944B8(void const * __restrict arg0) {
    void const *self = arg0;
    s32 temp_r0;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 var_ctr;
    s32 var_r5;
    void *temp_r7;
    s32 var_r6;

    var_r5 = 0;
    var_r6 = 0;
    temp_r0 = M2C_FIELD(lbl_80386B48, s32 *, 4);
    var_ctr = temp_r0;
    if (temp_r0 > 0) {
loop_1:
        temp_r8 = M2C_FIELD(lbl_80386B48, s32 *, 0);
        temp_r7 = (void *)(temp_r8 + var_r6);
        if (((s32) M2C_FIELD(temp_r7, s32 *, 0) == 0) && ((u32) M2C_FIELD(self, u32 *, 8) == (u32) M2C_FIELD(temp_r7, u32 *, 0x24))) {
            temp_r7_2 = var_r5 * 0x28;
            M2C_FIELD((temp_r8 + temp_r7_2), f32 *, 0x10) = (f32) M2C_FIELD(self, f32 *, 0x10);
            M2C_FIELD((M2C_FIELD(lbl_80386B48, s32 *, 0) + temp_r7_2), s16 *, 0x14) = (s16) M2C_FIELD(self, s16 *, 0x14);
            M2C_FIELD((M2C_FIELD(lbl_80386B48, s32 *, 0) + temp_r7_2), s16 *, 0x1C) = (s16) M2C_FIELD(self, s16 *, 0x1C);
        } else {
            var_r6 += 0x28;
            var_r5 += 1;
            var_ctr -= 1;
            if (var_ctr == 0) {

            } else {
                goto loop_1;
            }
        }
    }
}
