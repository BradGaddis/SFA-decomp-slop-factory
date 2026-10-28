#include "types.h"
extern u32 fn_80042504();

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80387620;

u32 fn_80042160(u32 arg0) {
    u32 temp_r3;

    M2C_FIELD(arg0, f32 *, 0x2C0) = (f32) lbl_80387620;
    M2C_FIELD(arg0, f32 *, 0x2BC) = (f32) lbl_80387620;
    M2C_FIELD(arg0, f32 *, 0x2B8) = (f32) lbl_80387620;
    M2C_FIELD(arg0, s32 *, 0x2D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
    M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_80387620;
    M2C_FIELD(arg0, s8 *, 0x2EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x70) = 1;
    M2C_FIELD(arg0, u32 (**)(u32), 0x20) = fn_80042504;
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x174U);
    if (temp_r3 != 0) {
        M2C_FIELD(arg0, u32 *, 0x2E8) = temp_r3;
    }
    return temp_r3;
}
