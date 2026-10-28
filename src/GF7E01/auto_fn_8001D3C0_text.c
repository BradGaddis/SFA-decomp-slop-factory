#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_80386EC8;

void fn_8001D3C0(u32 arg0, u32 *arg1, u32 arg2) {
    u8 *temp_r5;

    if (arg0 < 4U) {
        temp_r5 = (u8 *)&lbl_802A2B60 + (arg0 * 0x48);
        M2C_FIELD(temp_r5, u32 *, 0) = (u32) arg1;
        if (arg1 != 0) {
            M2C_FIELD(temp_r5, s32 *, 4) = (s32) *arg1;
        }
        M2C_FIELD(temp_r5, s16 *, 8) = -1;
        M2C_FIELD(temp_r5, s8 *, 0xA) = 0;
        M2C_FIELD(temp_r5, s8 *, 0xB) = 0;
        M2C_FIELD(temp_r5, s8 *, 0xC) = 0;
        M2C_FIELD(temp_r5, s8 *, 0xF) = 0;
        M2C_FIELD(temp_r5, s8 *, 0x10) = 0x3C;
        M2C_FIELD(temp_r5, s8 *, 0x11) = 0;
        M2C_FIELD(temp_r5, s8 *, 0x13) = 0;
        M2C_FIELD(temp_r5, s8 *, 0x14) = 0;
        M2C_FIELD(temp_r5, s16 *, 0x18) = 0;
        M2C_FIELD(temp_r5, s16 *, 0x1A) = 0;
        M2C_FIELD(temp_r5, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_r5, s16 *, 0x1E) = 0;
        M2C_FIELD(temp_r5, f32 *, 0x20) = (f32) lbl_80386EC8;
        fn_8002187C(temp_r5 + 0x2C);
    }
}
