#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D1D60;
__declspec(section ".data") extern M2C_UNK lbl_802D1E88;
extern s32 lbl_8038605C;
extern s32 lbl_80386060;
extern s32 lbl_80386064;

u32 fn_800A96F4(u32 arg0, u32 arg1, u32 arg2) {
    u32 sp40;
    M2C_UNK sp8;
    s32 temp_r5;
    s32 temp_r6;
    u32 var_r31;
    u8 *temp_r7;
    void *temp_r8;

    if ((s32) lbl_8038605C <= 0) {
        return -1U;
    }
    var_r31 = 0;
    fn_8001A598((s32) arg0, &sp8);
    if (!(sp40 == 3)) {
        return var_r31;
    }
        temp_r6 = lbl_80386060 + 1;
        temp_r8 = (u8 *)&lbl_802D1E88 + (lbl_80386060 * 0x14);
        temp_r7 = (u8 *)&lbl_802D1D60 + 4;
        temp_r5 = M2C_FIELD(temp_r8, s32 *, 0) * 8;
        *((u8 *)&lbl_802D1D60 + temp_r5) = M2C_FIELD(temp_r8, s32 *, 8);
        *(temp_r7 + temp_r5) = M2C_FIELD(temp_r8, s32 *, 0xC);
        lbl_80386060 = temp_r6;
        fn_8001B220(*((u8 *)&lbl_802D1D60 + temp_r5), M2C_FIELD(temp_r8, s32 *, 4), *(temp_r7 + temp_r5), temp_r6, (s32) temp_r7, (s32) temp_r8, 0);
        } else {
        var_r31 = -1U;
        lbl_80386064 |= 0x80;
}
