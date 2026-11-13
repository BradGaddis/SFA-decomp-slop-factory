#include "types.h"

typedef struct S_fn_801AE134_0 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
    s32 f_00C;
    s32 f_010;
    u8 f_014;
    u8 f_015;
    u8 f_016;
} S_fn_801AE134_0;
extern u8 lbl_80365B90[];

void *fn_801AE134(S_fn_801AE134_0 *arg0) {
    u16 s0;
    s32 var_ctr;
    u8 *var_r3;

    var_r3 = lbl_80365B90 + 8;
    var_ctr = M2C_FIELD(lbl_80365B90, s32 *, 4);
    if ((s32) M2C_FIELD(lbl_80365B90, s32 *, 4) > 0) {
loop_1:
        if ((s32) *var_r3 == 0) {

        } else {
            var_r3 += 0x18;
            var_ctr -= 1;
            if (var_ctr == 0) {
                goto block_4;
            }
            goto loop_1;
        }
    } else {
block_4:
        var_r3 = NULL;
    }
    if (var_r3 != NULL) {
        M2C_FIELD(var_r3, s32 *, 8) = 0;
        M2C_FIELD(var_r3, s32 *, 0xC) = 0x1F;
        M2C_FIELD(var_r3, s32 *, 0x10) = 0x64;
        M2C_FIELD(var_r3, s32 *, 4) = 1;
        M2C_FIELD(var_r3, s8 *, 0x14) = 0;
        M2C_FIELD(var_r3, s8 *, 0x15) = 0x7F;
        M2C_FIELD(var_r3, s8 *, 0x16) = 0xFF;
        M2C_FIELD(lbl_80365B90, s32 *, 0) = (s32) (M2C_FIELD(lbl_80365B90, s32 *, 0) + 1);
        M2C_FIELD(var_r3, s32 *, 0) = 1;
        return var_r3;
    }
    return var_r3;
}
