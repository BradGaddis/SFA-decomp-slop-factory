#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802166F8;
__declspec(section ".data") extern M2C_UNK lbl_80216720;
extern M2C_UNK (*lbl_80386B68)(s32, M2C_UNK *, M2C_UNK);
extern s32 lbl_80386B6C;
u32 fn_80195CA8(u32 arg0) {
    s32 temp_r3;
    u32 temp_ret;

    if (arg0 == 0) {
        if (lbl_80386B68 != NULL) {
            lbl_80386B68(lbl_80386B6C, &lbl_802166F8, 0);
        }
        return 0U;
    }
    temp_r3 = fn_80194654(arg0, 1U, 0U, 1U, 0U);
    if (temp_r3 == -1) {
        if (lbl_80386B68 != NULL) {
            lbl_80386B68(lbl_80386B6C, &lbl_80216720, 0);
        }
        return 0U;
    }
    temp_ret = fn_801952E4((u32) temp_r3);
    fn_80194930((u32) temp_r3);
    return temp_ret;
}
