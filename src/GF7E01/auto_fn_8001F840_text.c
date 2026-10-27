#include "types.h"

M2C_UNK fn_8005EC14(u32);                           /* extern */
M2C_UNK fn_8005EC44(u32);                           /* extern */
M2C_UNK fn_8005EC74(u32);                           /* extern */
extern void fn_8001F82C();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_8001F840(u32 arg0) {
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_8001F82C);
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 0) {
            fn_8002075C(0xEU, temp_r3, 0U);
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 3) {
            fn_8005EC74(temp_r3);
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 4) {
            fn_8005EC44(temp_r3);
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x12) {
            fn_8005EC14(temp_r3);
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1E) {
            fn_8005E944(temp_r3, 2U);
        }
    }
    M2C_FIELD(&lbl_802A2B60, u32 *, 0x180) = temp_r3;
    return temp_r3;
}
