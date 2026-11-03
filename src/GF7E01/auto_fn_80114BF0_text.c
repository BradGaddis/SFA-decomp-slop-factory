#include "types.h"
extern u32 fn_80114E00();
extern u32 fn_80114E0C();

M2C_UNK fn_8011542C();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80386420;
extern u32 lbl_80386424;

u32 fn_80114BF0(u32 arg0, u32 arg1) {
    u32 temp_r31;
    u32 temp_r3;
    u32 *temp_r3_2;

    if ((u32) lbl_80386420 != 0) {
        return lbl_80386420;
    }
    if (fn_8001EE00(arg1) != 0) {
        return 0U;
    }
    if (fn_80123E80() < 0) {
        return 0U;
    }
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x2D0U);
    lbl_80386420 = temp_r3;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 *, 0x20) = (u32) fn_80114E0C;
        M2C_FIELD(lbl_80386420, u32 *, 0x28) = (u32) fn_80114E00;
        temp_r31 = lbl_80386420;
        M2C_FIELD(temp_r31, u32 *, 0x2C0) = fn_80121ABC(temp_r31);
        temp_r3_2 = (unsigned int *)(M2C_FIELD(temp_r31, u32 *, 0x2C0));
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r31, s32 *, 0x2C4) = (s32) *temp_r3_2;
        }
        if ((u32) lbl_80386424 != 0U) {
            fn_8011542C();
        }
        return lbl_80386420;
    }
    return 0U;
}
