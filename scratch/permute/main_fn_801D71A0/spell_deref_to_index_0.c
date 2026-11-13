#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

u32 fn_801D71A0(u32 arg0) {
    s32 temp_r0;
    u32 temp_r3;
    u32 var_r3;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    void __restrict[0] temp_r5_6;

    if (fn_801CEA44((s32) arg0) != 0) {
        return fn_801CEB3C(0, -0xFFFECF);
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_r0 != 1) {
        if ((temp_r0 == 4) && (var_r3 = fn_801DB198(arg0, 7U, 7U, 0U, 0U), (((s32) var_r3 == 0) == 0))) {

        } else {
            var_r3 = 0;
            M2C_FIELD(arg0, s32 *, 0x48) = 1;
            M2C_FIELD(arg0, s32 *, 0x4C) = 1;
        }
        if ((s32) var_r3 == 0) {
            M2C_FIELD(arg0, s32 *, 0x4C) = 0;
            M2C_FIELD(arg0, s32 *, 0x48) = 0;
            M2C_FIELD(&lbl_8036C3E8, s32 *, 0x1FC) = 1;
            fn_801D6C4C(arg0, 0U);
            M2C_FIELD(&lbl_8036C3E8, s32 *, 0x1FC) = 0;
        }
    }
    fn_801CE988(arg0 + 0x78);
    fn_801CD4F8(arg0);
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    temp_r3 = fn_801DB1EC(arg0, 4U);
    if ((u32) M2C_FIELD(&lbl_8036C3E8, u32 *, 0x204) == arg0) {
        M2C_FIELD(&lbl_8036C3E8, u32 *, 0x204) = 0U;
    }
    temp_r5 = (u8 *)&lbl_8036C3E8 + 0x208;
    if ((u32) M2C_FIELD(&lbl_8036C3E8, u32 *, 0x208) == arg0) {
        M2C_FIELD(&lbl_8036C3E8, u32 *, 0x208) = 0U;
    }
    temp_r5_2 = temp_r5 + 4;
    if ((u32) M2C_FIELD(temp_r5, u32 *, 4) == arg0) {
        M2C_FIELD(temp_r5, u32 *, 4) = 0U;
    }
    temp_r5_3 = temp_r5_2 + 4;
    if ((u32) M2C_FIELD(temp_r5_2, u32 *, 4) == arg0) {
        M2C_FIELD(temp_r5_2, u32 *, 4) = 0U;
    }
    temp_r5_4 = temp_r5_3 + 4;
    if ((u32) M2C_FIELD(temp_r5_3, u32 *, 4) == arg0) {
        M2C_FIELD(temp_r5_3, u32 *, 4) = 0U;
    }
    temp_r5_5 = temp_r5_4 + 4;
    if ((u32) M2C_FIELD(temp_r5_4, u32 *, 4) == arg0) {
        M2C_FIELD(temp_r5_4, u32 *, 4) = 0U;
    }
    temp_r5_6 = temp_r5_5 + 4;
    if ((u32) M2C_FIELD(temp_r5_5, u32 *, 4) == arg0) {
        M2C_FIELD(temp_r5_5, u32 *, 4) = 0U;
    }
    if ((u32) M2C_FIELD(temp_r5_6, u32 *, 4) == arg0) {
        M2C_FIELD(temp_r5_6, u32 *, 4) = 0U;
    }
    return temp_r3;
}
