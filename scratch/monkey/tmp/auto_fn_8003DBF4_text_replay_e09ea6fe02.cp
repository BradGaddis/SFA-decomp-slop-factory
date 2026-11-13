#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_8003E030();
extern "C" u32 fn_8003DDEC();

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" const f32 lbl_80387520;
extern "C" const f32 lbl_80387524;
extern "C" f32 lbl_80387528;
extern "C" const f32 lbl_8038752C;
extern "C" const f32 lbl_80387530;
extern "C" const f32 lbl_80387534;

extern "C" u32 fn_8003DBF4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u32 b0;
    u32 temp_r3;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0xD0U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, void (**)(void *), 0x20) = (void (*)(void *))(fn_8003DDEC);
        M2C_FIELD(temp_r3, void (**)(s32), 0x2C) = (void (*)(int))(fn_8003E030);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, s32 *, 0x84) = 0x10000002;
        M2C_FIELD(temp_r3, f32 *, 0x40) = (f32) lbl_80387520;
        M2C_FIELD(temp_r3, f32 *, 0x44) = (f32) lbl_80387520;
        M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) lbl_80387524;
        M2C_FIELD(temp_r3, f32 *, 0x50) = (f32) lbl_80387520;
        M2C_FIELD(temp_r3, f32 *, 0x54) = (f32) lbl_80387520;
        M2C_FIELD(temp_r3, f32 *, 0x58) = (f32) lbl_80387528;
        M2C_FIELD(temp_r3, f32 *, 0x5C) = (f32) lbl_80387528;
        M2C_FIELD(temp_r3, f32 *, 0x60) = (f32) lbl_8038752C;
        M2C_FIELD(temp_r3, f32 *, 0x64) = (f32) lbl_80387530;
        M2C_FIELD(temp_r3, s32 *, 0x68) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x6C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x80) = 0x01020004;
        M2C_FIELD(temp_r3, u32 *, 0x90) = arg3;
        M2C_FIELD(temp_r3, f32 *, 0x94) = farg0;
        M2C_FIELD(temp_r3, f32 *, 0x98) = (f32) lbl_80387520;
        M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) ((f32) (arg1 >> 0x18U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) ((f32) (u8) (arg1 >> 0x10U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xA8) = (f32) ((f32) (u8) (arg1 >> 8U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xAC) = (f32) ((f32) (u8) arg1 / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xB0) = (f32) ((f32) (arg2 >> 0x18U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xB4) = (f32) ((f32) (u8) (arg2 >> 0x10U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xB8) = (f32) ((f32) (u8) (arg2 >> 8U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xBC) = (f32) ((f32) (u8) arg2 / lbl_80387534);
        M2C_FIELD(temp_r3, s32 *, 0xC0) = 0;
    }
    return temp_r3;
}
