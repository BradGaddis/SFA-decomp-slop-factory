#include "types.h"

extern "C" {

extern "C" u32 fn_801251C4();
extern "C" u32 fn_8002010C(unsigned int, unsigned int, unsigned int);
extern "C" u32 fn_8003D1D4(unsigned int, unsigned int, unsigned int, unsigned int);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_80125138(u32 arg0, u32 arg1) {
    u32 temp_r3;
    u32 temp_ret;

    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x110U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, 26U);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFC);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (u32 (*)(u32)) fn_801251C4;
        M2C_FIELD(temp_r3, s16 *, 0x100) = (s16) M2C_FIELD(arg1, s16 *, 0x2C);
        M2C_FIELD(temp_r3, s32 *, 0x104) = (s32) M2C_FIELD(arg1, s32 *, 0x30);
    }
    return temp_r3;
}

}
