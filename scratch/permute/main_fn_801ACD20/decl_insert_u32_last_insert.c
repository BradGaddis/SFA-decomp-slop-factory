#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80364774;

void fn_801ACD20(u32 arg0) {
    M2C_UNK *var_r5;
    M2C_UNK *var_r6;
    s32 var_ctr;
    s32 var_r7;
    s32 var_r8;
    void *temp_r31;
    u32 b0;

    var_r7 = 0;
    var_r6 = &lbl_80364774;
loop_1:
    var_r5 = var_r6;
    var_r8 = 0;
    var_ctr = 2;
loop_2:
    if (arg0 == (u32) M2C_FIELD(var_r5, u32 *, 8)) {
        temp_r31 = (u8 *)&lbl_80364774 + (var_r7 * 0xE8) + (var_r8 * 4);
        fn_8014CB88(M2C_FIELD(temp_r31, void **, 8));
        M2C_FIELD(temp_r31, void **, 8) = NULL;
        return;
    }
    var_r5 += 4;
    var_r8 += 1;
    var_ctr -= 1;
    if (var_ctr == 0) {
        var_r7 += 1;
        var_r6 += 0xE8;
        if (var_r7 >= 0x10) {
            return;
        }
        goto loop_1;
    }
    goto loop_2;
}
