#include "types.h"

M2C_UNK fn_8001E508();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80223560;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;

u32 fn_8001D5B4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    s32 temp_r30;
    u32 var_r3;
    u8 temp_r3;
    u8 temp_r4;
    u8 temp_r7;
    u8 var_r6;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    void *__restrict temp_r7_4;
    void *__restrict temp_r9;

    var_r3 = arg0;
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) = (u8) var_r3;
    if ((u8) var_r3 >= 0x3BU) {
        var_r3 = 0;
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) = 0U;
    }
    temp_r30 = var_r3 * 0x14;
    temp_r9 = (u8 *)&lbl_80223560 + temp_r30;
    temp_r4 = M2C_FIELD(temp_r9, u8 *, 1);
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) = (u8) M2C_FIELD(temp_r9, u8 *, 2);
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) = (u8) *((u8 *)&lbl_80223560 + temp_r30);
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) = (u8) M2C_FIELD(temp_r9, u8 *, 4);
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) = (u8) M2C_FIELD(temp_r9, u8 *, 5);
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) = temp_r4;
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x14E) = (u8) M2C_FIELD(temp_r9, u8 *, 3);
    M2C_FIELD(&lbl_802A2B60, s16 *, 0x150) = (s16) M2C_FIELD(temp_r9, s16 *, 8);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x16) {
        M2C_FIELD(&lbl_802A2D0C, f32 *, 8) = M2C_BITWISE(f32, fn_8015EFD0(0x71CU, (u32) temp_r4, farg0));
    } else {
        M2C_FIELD(&lbl_802A2D0C, f32 *, 8) = M2C_BITWISE(f32, fn_8015EFD0(0x4FAU, (u32) temp_r4, farg0));
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        fn_8001E508();
    } else {
        var_r6 = 0;
        temp_r7 = M2C_FIELD(((u8 *)&lbl_80223560 + temp_r30), u8 *, 6);
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) = 1U;
        M2C_FIELD(&lbl_802A2B60, s8 *, 0x143) = 0;
        M2C_FIELD(&lbl_802A2B60, s8 *, 0x144) = 0;
        M2C_FIELD(&lbl_802A2B60, s8 *, 0x145) = 0;
        M2C_FIELD(&lbl_802A2B60, s8 *, 0x146) = 0;
        if (temp_r7 & (1 << 0)) {
            var_r6 = 0;
        } else if (temp_r7 & (1 * 2)) {
            var_r6 = 1;
        } else if (temp_r7 & (1 * 4)) {
            var_r6 = 2;
        }
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) = var_r6;
        switch ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C)) { /* irregular */
        case 10:
            break;
        case 20:
            M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) = 0U;
            break;
        default:
            M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) == 0);
            break;
        }
    }
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) = 0U;
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0)) {
        M2C_FIELD(&lbl_802A2B60, s8 *, 0x155) = 0;
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) + 1);
    } else {
        M2C_FIELD(&lbl_802A2B60, s8 *, 0x155) = 0;
    }
    temp_r7_2 = (u8 *)&lbl_802A2B60 + 1;
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2)) {
        M2C_FIELD(temp_r7_2, u8 *, 0x155) = (u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) + 1);
    } else {
        M2C_FIELD(temp_r7_2, u8 *, 0x155) = 0U;
    }
    temp_r7_3 = temp_r7_2 + 1;
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4)) {
        M2C_FIELD(temp_r7_3, u8 *, 0x155) = (u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) + 1);
    } else {
        M2C_FIELD(temp_r7_3, u8 *, 0x155) = 0U;
    }
    temp_r7_4 = temp_r7_3 + 1;
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8)) {
        M2C_FIELD(temp_r7_4, u8 *, 0x155) = (u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
        temp_r3 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) = (u8) (temp_r3 + 1);
        return (u32) temp_r3;
    }
    M2C_FIELD(temp_r7_4, u8 *, 0x155) = 0U;
    return (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x152);
}
