#include "types.h"
extern u32 fn_801510A0();

__declspec(section ".data") extern M2C_UNK lbl_802F9820;

u32 fn_80151188(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 temp_r5;
    void *temp_r8;

    temp_r8 = (u8 *)&lbl_802F9820 + (arg0 * 0x110);
    if ((s32) M2C_FIELD(temp_r8, s32 *, 0) == 0) {
        return -3U;
    }
    M2C_FIELD(temp_r8, u32 *, 0xD4) = arg4;
    temp_r5 = (s32) arg2 / (s32) M2C_FIELD(temp_r8, u16 *, 0xA);
    M2C_FIELD(temp_r8, s32 *, 0xAC) = temp_r5;
    M2C_FIELD(temp_r8, u32 *, 0xB0) = arg1;
    M2C_FIELD(temp_r8, u32 *, 0xB4) = arg3;
    return fn_8014F628(arg0, (u32) fn_801510A0, (u32) temp_r5);
}
