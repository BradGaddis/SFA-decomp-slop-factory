#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D2878;

void fn_800D6D7C(s32 unused, s32 arg1, s32 arg2) {
    M2C_FIELD(((u8 *)&lbl_802D2878 + (M2C_FIELD(&lbl_802D2878, s32 *, 4) * 8)), s32 *, 8) = arg1;
    M2C_FIELD(((u8 *)&lbl_802D2878 + (M2C_FIELD(&lbl_802D2878, s32 *, 4) * 8)), s32 *, 0xC) = arg2;
    M2C_FIELD(&lbl_802D2878, s32 *, 4) = (s32) (M2C_FIELD(&lbl_802D2878, s32 *, 4) + 1);
}

void fn_800D6DB4(void) {
    M2C_FIELD(&lbl_802D2878, s32 *, 0) = 0;
    M2C_FIELD(&lbl_802D2878, s32 *, 4) = 0;
}

u8 fn_800D6DC8(void *arg0) {
    u32 var_r3;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 4);
    var_r3 = 0;
    if (!(M2C_FIELD(temp_r4, u8 *, 0x46) & 4) && !(M2C_FIELD(temp_r4, u16 *, 0x44) & 0x4000)) {
        var_r3 = 1;
    }
    return (u8) var_r3;
}
