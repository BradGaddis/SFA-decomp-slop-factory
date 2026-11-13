#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80387520;
extern "C" const f32 lbl_80387524;
extern "C" f32 lbl_80387528;
extern "C" const f32 lbl_80387534;

    extern M2C_UNK fn_8003E030;
extern "C" u32 fn_8003DEA8(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xD0);
    if (temp_r3 == 0) {
        goto block_2;
    }
    M2C_FIELD(temp_r3, void (**)(s32), 0x2C) = (void (*)(int)) (fn_8003E030);
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    M2C_FIELD(temp_r3, s32 *, 0x84) = 0x10000002;
    M2C_FIELD(temp_r3, f32 *, 0x40) = farg0;
    M2C_FIELD(temp_r3, f32 *, 0x44) = farg1;
    M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) lbl_80387524;
    M2C_FIELD(temp_r3, f32 *, 0x50) = (f32) lbl_80387520;
    M2C_FIELD(temp_r3, f32 *, 0x54) = (f32) lbl_80387520;
    M2C_FIELD(temp_r3, f32 *, 0x58) = (f32) lbl_80387528;
    M2C_FIELD(temp_r3, f32 *, 0x5C) = (f32) lbl_80387528;
    M2C_FIELD(temp_r3, f32 *, 0x60) = farg2;
    M2C_FIELD(temp_r3, f32 *, 0x64) = farg3;
    M2C_FIELD(temp_r3, s32 *, 0x68) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x6C) = 0;
    M2C_FIELD(temp_r3, f32 *, 0x70) = (f32) ((f32) (arg1 >> 0x18U) / lbl_80387534);
    M2C_FIELD(temp_r3, f32 *, 0x74) = (f32) ((f32) (u8) (arg1 >> 0x10U) / lbl_80387534);
    M2C_FIELD(temp_r3, f32 *, 0x78) = (f32) ((f32) (u8) (arg1 >> 8U) / lbl_80387534);
    M2C_FIELD(temp_r3, f32 *, 0x7C) = (f32) ((f32) (arg1 & 0xFF) / lbl_80387534);
    M2C_FIELD(temp_r3, s32 *, 0x80) = 0x01020004;
block_2:
    return temp_r3;
}
