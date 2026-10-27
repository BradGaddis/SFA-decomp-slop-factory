#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029E460;
extern s32 lbl_80385C80;
extern s32 lbl_80385C84;

u32 fn_8001C7CC(u32 arg0) {
    s32 var_r30;
    u32 var_r29;

    if (fn_801FA6C0(arg0, lbl_80385C84 + 0x1B4, 0x10U) != 0) {
        goto block_2;
    }
    return -2U;
block_2:
    var_r29 = 0;
    var_r30 = 0;
    goto loop_6;
block_3:
    if (fn_801FA6C0(arg0, lbl_80385C80 + var_r30, 0x10U) != 0) {
        goto block_5;
    }
    return var_r29;
block_5:
    var_r30 += 0x1B4;
    var_r29 += 1;
loop_6:
    if (var_r29 < (u32) M2C_FIELD(&lbl_8029E460, u32 *, 0x88)) {
        goto block_3;
    }
    return -2U;
}
