#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802167D8;
extern M2C_UNK (*lbl_80386B68)(s32, M2C_UNK *, M2C_UNK);
extern s32 lbl_80386B6C;

u32 fn_8019600C(s32 *arg0, s32 arg1, s32 arg2) {
    s32 var_r0;
    s32 var_r4;
    if (arg0 == 0) {
        if (lbl_80386B68 != NULL) {
            lbl_80386B68(lbl_80386B6C, &lbl_802167D8, 0);
        }
        return 0U;
    }
    if (arg2 == 0) {
        arg0[6] = arg1;
    } else if (arg2 == 2) {
        arg0[6] = arg0[5] + arg1;
    } else if (arg2 == 1) {
        arg0[6] = arg0[6] + arg1;
    }
    var_r4 = arg0[5];
    if (arg0[6] < var_r4) {
        var_r4 = arg0[6];
    }
    arg0[6] = var_r4;
    arg0[6] = (arg0[6] > 0) ? arg0[6] : 0;
    return arg0[6];
}
