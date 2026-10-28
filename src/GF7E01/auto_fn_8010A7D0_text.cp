#include "types.h"

extern "C" __declspec(section ".data") M2C_UNK lbl_802B2900;
extern "C" u32 lbl_803863C0;

extern "C" u32 fn_8003D1D4(u32, u32, s32, u32);
extern "C" void fn_80020288(u32, u32);
extern "C" void fn_8010AE28();
extern "C" void fn_8010A850();
extern "C" void fn_8010A85C();

extern "C" void fn_8010A7D0(u32 arg0) {
    u32 temp_r31;

    temp_r31 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1, 0x400U);
    if (temp_r31 != 0) {
        fn_80020288(temp_r31, 0U);
        M2C_FIELD(temp_r31, void (**)(), 0x20) = fn_8010AE28;
        M2C_FIELD(temp_r31, void (**)(), 0x2C) = fn_8010A85C;
        M2C_FIELD(temp_r31, void (**)(), 0x28) = fn_8010A850;
        M2C_FIELD(temp_r31, u16 *, 6) = M2C_FIELD(temp_r31, u16 *, 6) | 1;
        lbl_803863C0 = temp_r31;
    }
}
