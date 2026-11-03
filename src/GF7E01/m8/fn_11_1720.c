#include "types.h"

extern void fn_11_18A4();
__declspec(section ".data") extern M2C_UNK lbl_11_data_28;
extern M2C_UNK lbl_802B2900;

void fn_11_1720(u32 arg0) {
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x48U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0x44) = &lbl_11_data_28;
        M2C_FIELD(temp_r3, s32 *, 0x38) = (s32) M2C_FIELD(M2C_FIELD(temp_r3, M2C_UNK **, 0x44), u16 *, 2);
        M2C_FIELD(temp_r3, s32 *, 0x3C) = (s32) (s8) M2C_FIELD(M2C_FIELD(temp_r3, M2C_UNK **, 0x44), u8 *, 4);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_11_18A4);
    }
    temp_r3_2 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x48U);
    if (temp_r3_2 != 0) {
        M2C_FIELD(temp_r3_2, void **, 0x44) = (void *) ((u8 *)&lbl_11_data_28 + 0x14);
        M2C_FIELD(temp_r3_2, s32 *, 0x38) = (s32) M2C_FIELD(M2C_FIELD(temp_r3_2, void **, 0x44), u16 *, 2);
        M2C_FIELD(temp_r3_2, s32 *, 0x3C) = (s32) (s8) M2C_FIELD(M2C_FIELD(temp_r3_2, void **, 0x44), u8 *, 4);
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *)(&fn_11_18A4);
    }
    temp_r3_3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x48U);
    if (temp_r3_3 != 0) {
        M2C_FIELD(temp_r3_3, void **, 0x44) = (void *) ((u8 *)&lbl_11_data_28 + 0x28);
        M2C_FIELD(temp_r3_3, s32 *, 0x38) = (s32) M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 0x44), u16 *, 2);
        M2C_FIELD(temp_r3_3, s32 *, 0x3C) = (s32) (s8) M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 0x44), u8 *, 4);
        M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *)(&fn_11_18A4);
    }
    temp_r3_4 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x48U);
    if (temp_r3_4 != 0) {
        M2C_FIELD(temp_r3_4, void **, 0x44) = (void *) ((u8 *)&lbl_11_data_28 + 0x3C);
        M2C_FIELD(temp_r3_4, s32 *, 0x38) = (s32) M2C_FIELD(M2C_FIELD(temp_r3_4, void **, 0x44), u16 *, 2);
        M2C_FIELD(temp_r3_4, s32 *, 0x3C) = (s32) (s8) M2C_FIELD(M2C_FIELD(temp_r3_4, void **, 0x44), u8 *, 4);
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0x20) = (int *)(&fn_11_18A4);
    }
}
