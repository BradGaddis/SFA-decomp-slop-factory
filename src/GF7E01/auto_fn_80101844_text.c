#include "types.h"

M2C_UNK fn_800FE4A0(M2C_UNK, u16);
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D94D0;

void fn_80101844(void *arg0) {
    u16 *p;
    u16 flags;

    if ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1)) {
        p = (u16 *)&lbl_802D94D0;
        if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100)) {
            if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
                if ((s8) M2C_FIELD(arg0, u8 *, 0x150) == 0) {
                    M2C_FIELD(arg0, u16 *, 0x154) = p[12];
                    fn_800FE4A0(0, 1U);
                    M2C_FIELD(arg0, u8 *, 0x150) = 1U;
                }
            } else if ((s8) M2C_FIELD(arg0, u8 *, 0x150) == 1) {
                fn_800FE4A0(0, M2C_FIELD(arg0, u16 *, 0x154));
                M2C_FIELD(arg0, u8 *, 0x150) = 0U;
            }
        }
    }
}
