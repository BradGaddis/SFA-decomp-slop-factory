#include "types.h"
extern u32 fn_80127380();
extern u32 fn_80127258();

__declspec(section ".data") extern M2C_UNK lbl_80215B48;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80386458;
extern u32 lbl_8038645C;

u32 fn_801272AC(u32 arg0) {
    M2C_UNK *var_r3;
    void *temp_r3;

    fn_80127DE0();
    fn_80127C84();
    var_r3 = &lbl_802A2B60;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 2)) {
            return (u32) &lbl_802A2B60;
        }
        temp_r3 = (void *)(fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U));
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_80215B48;
        M2C_FIELD(temp_r3, u32 *, 0x20) = (u32) fn_80127258;
        M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x24) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x30) = 0;
        M2C_FIELD(temp_r3, u32 *, 0x28) = (u32) fn_80127380;
        M2C_FIELD(temp_r3, s32 *, 0x3C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x7C) = 0;
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x80;
        lbl_80386458 = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x38) = NULL;
        var_r3 = (int *)(fn_8015FFD4(0x360));
        lbl_8038645C = (u32) var_r3;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x38) = var_r3;
        /* Duplicate return node #5. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
