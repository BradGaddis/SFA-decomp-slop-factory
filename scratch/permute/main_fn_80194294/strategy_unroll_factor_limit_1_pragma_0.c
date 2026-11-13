#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void *lbl_80386B48;

void fn_80194294(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r7;
    s32 temp_r6;
    s32 temp_r0;
    s32 var_ctr;
    s32 var_r4;
    s32 var_r5;
    void *temp_r4;

    if ((u32) M2C_FIELD(arg0, u32 *, 0x18) != 0U) {
        var_r4 = 0;
        var_r5 = 0;
        temp_r0 = M2C_FIELD(lbl_80386B48, s32 *, 4);
        var_ctr = temp_r0;
        if (temp_r0 > 0) {
loop_2:
            temp_r6 = M2C_FIELD(lbl_80386B48, s32 *, 0);
            if ((s32) M2C_FIELD(temp_r6 + var_r5, M2C_UNK *, 0) == -1) {
                temp_r7 = var_r4 * 0x28;
                temp_r4 = (void *) (temp_r6 + temp_r7);
                M2C_FIELD(temp_r4, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 0);
                M2C_FIELD(temp_r4, u16 *, 4) = (u16) M2C_FIELD(arg0, u16 *, 4);
                M2C_FIELD(temp_r4, u16 *, 6) = (u16) M2C_FIELD(arg0, u16 *, 6);
                M2C_FIELD(temp_r4, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 8);
                M2C_FIELD(temp_r4, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0xC);
                M2C_FIELD(temp_r4, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0x10);
                M2C_FIELD(temp_r4, s16 *, 0x14) = (s16) M2C_FIELD(arg0, s16 *, 0x14);
                M2C_FIELD(temp_r4, u32 *, 0x18) = (u32) M2C_FIELD(arg0, u32 *, 0x18);
                M2C_FIELD(temp_r4, s16 *, 0x1C) = (s16) M2C_FIELD(arg0, s16 *, 0x1C);
                M2C_FIELD(temp_r4, s16 *, 0x1E) = (s16) M2C_FIELD(arg0, s16 *, 0x1E);
                M2C_FIELD(temp_r4, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
                *(M2C_FIELD(lbl_80386B48, u8 ***, 0) + temp_r7) = 0;
                M2C_FIELD((M2C_FIELD(lbl_80386B48, s32 *, 0) + temp_r7), s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 8);
            } else {
                var_r5 += 0x28;
                var_r4 += 1;
                var_ctr -= 1;
                if (var_ctr == 0) {

                } else {
                    goto loop_2;
                }
            }
        }
    }
}
