#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 fn_8003D1D4(u32, u32, s32, u32);
extern void fn_800308B4(u32, u32, u32);

u32 fn_8002C0E8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1, 0x400);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) (s16) arg2;
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        fn_800308B4(temp_r3, arg1, arg3);
    }
    return temp_r3;
}
