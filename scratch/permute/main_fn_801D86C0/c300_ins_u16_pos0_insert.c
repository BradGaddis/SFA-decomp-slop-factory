#include "types.h"

extern u8 lbl_8036C3E8[];

s32 fn_801D86C0(s32 arg0) {
    u16 s0;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    u8 *var_r4;
    void *temp_r6;
    void *temp_r6_2;

    var_r4 = lbl_8036C3E8 + 0x204;
    var_ctr = 4;
loop_1:
    temp_r6 = M2C_FIELD(var_r4, void **, 0);
    if (temp_r6 != NULL) {
        if ((u32) (M2C_FIELD(temp_r6, s32 *, 0x48) - 1) > 3U) {
            var_r0 = 1;
        } else if ((s32) M2C_FIELD(temp_r6, s32 *, 0x44) != 0) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
        if (var_r0 == 0) {
            return 0;
        }
        goto block_9;
    }
block_9:
    temp_r6_2 = M2C_FIELD(var_r4, void **, 4);
    if (temp_r6_2 != NULL) {
        if ((u32) (M2C_FIELD(temp_r6_2, s32 *, 0x48) - 1) > 3U) {
            var_r0_2 = 1;
        } else if ((s32) M2C_FIELD(temp_r6_2, s32 *, 0x44) != 0) {
            var_r0_2 = 0;
        } else {
            var_r0_2 = 1;
        }
        if (var_r0_2 == 0) {
            return 0;
        }
        goto block_17;
    }
block_17:
    var_r4 = var_r4 + 4 + 4;
    var_ctr -= 1;
    if (var_ctr == 0) {
        return 1;
    }
    goto loop_1;
}
