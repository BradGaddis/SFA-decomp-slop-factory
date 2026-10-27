#include "types.h"

M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

void fn_8001D458(u32 arg0, u32 arg1, u32 arg2) {
    u8 *temp_r31;

    if (arg0 < 4U) {
        temp_r31 = (u8 *)&lbl_802A2B60 + (arg0 * 0x48);
        memset(temp_r31, 0, 0x48);
        M2C_FIELD(temp_r31, s16 *, 8) = -1;
        M2C_FIELD(temp_r31, s8 *, 0xB) = 0;
        M2C_FIELD(temp_r31, s8 *, 0x10) = 0x3C;
        fn_8002187C(temp_r31 + 0x2C);
    }
}
