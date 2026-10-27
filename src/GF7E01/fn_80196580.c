#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802168F4;
extern M2C_UNK (*lbl_80386B68)(s32, M2C_UNK *, M2C_UNK);
extern s32 lbl_80386B6C;

u32 fn_80196580(u32 arg0) {
    if (arg0 == 0) {
        if (((M2C_UNK (*)(s32, M2C_UNK *, M2C_UNK)) lbl_80386B68) != NULL) {
            lbl_80386B68(lbl_80386B6C, &lbl_802168F4, 0);
        }
        return 0U;
    }
    return M2C_FIELD(arg0, u32 *, 0x1C);
}
