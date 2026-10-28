#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;

s32 fn_8018AF44(void *arg0) {
    s32 temp_r31;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0);
    if ((temp_r31 < 0) || (temp_r31 >= 0x100)) {
        return 0x80000000;
    }
    if (((u32 *)&lbl_80301848)[temp_r31] == 0U) {
        return 0x80000000;
    }
    if (temp_r31 != fn_8018CCF4(M2C_FIELD(arg0, u32 *, 8))) {
        return 0x80000014;
    }
    return *((u8 *)&lbl_802FD048 + (temp_r31 * 0x48)) == 5;
}
