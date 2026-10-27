#include "types.h"

void *fn_8005751C();                                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80387AE8;
extern f32 lbl_80387AEC;
extern f32 lbl_80387AF0;

void fn_800591F4(void) {
    void *temp_r3;

    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 5) && (temp_r3 = fn_8005751C(), ((temp_r3 == NULL) == 0))) {
        switch ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C)) { /* irregular */
        default:
            M2C_FIELD(temp_r3, f32 *, 8) = (f32) lbl_80387AE8;
            return;
        case 25:
            M2C_FIELD(temp_r3, f32 *, 8) = (f32) lbl_80387AEC;
            return;
        case 26:
            M2C_FIELD(temp_r3, f32 *, 8) = (f32) lbl_80387AF0;
            break;
        }
    }
}
