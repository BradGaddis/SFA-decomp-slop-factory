#include "types.h"

s32 fn_801FA6C0(s32, s32, M2C_UNK);                 /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
extern s32 lbl_80385C80;
extern s32 lbl_80385C84;

s32 fn_8001C87C(s32 arg0) {
    s32 var_r30;
    u32 var_r29;

    var_r30 = 0;
    var_r29 = 0U;
    goto loop_4;
block_1:
    if (fn_801FA6C0(arg0, lbl_80385C80 + var_r30, 0x10) != 0) {
        goto block_3;
    }
    return 1;
block_3:
    var_r30 += 0x1B4;
    var_r29 += 1;
loop_4:
    if (var_r29 < (u32) M2C_FIELD(&lbl_8029E460, u32 *, 0x88)) {
        goto block_1;
    }
    return fn_801FA6C0(arg0, lbl_80385C84 + 0x1B4, 0x10) == 0;
}
