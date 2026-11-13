#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern const f32 lbl_8038A690;

void fn_8011A950(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r3_2;
    u16 temp_r3;
    u8 temp_r4;
    u32 b0;

    if ((u8) M2C_FIELD(arg0, u8 *, 0xE0) == 0) {
        M2C_FIELD(arg0, u8 *, 0xE0) = 1U;
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg2, f32 *, 8);
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg2, f32 *, 0xC);
        M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg2, f32 *, 0x10);
        fn_8015EAE8(arg0 + 0x150, arg2 + 0x14);
        temp_r3 = M2C_FIELD(arg1, u16 *, 0x28);
        temp_r4 = M2C_FIELD(arg1, u8 *, 0x2A);
        M2C_FIELD(arg0, s8 *, 0x160) = (s8) temp_r3;
        M2C_FIELD(arg0, u8 *, 0x161) = temp_r4;
        M2C_FIELD(arg0, f32 *, 0x15C) = (f32) (M2C_FIELD(arg0, f32 *, 0x15C) + ((f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (temp_r3 * 0x28)), s16 *, 0xE) / lbl_8038A690));
        temp_r3_2 = fn_8001EEC0(arg1, (u32) (u64) fn_800EB088(arg2 + 8, (u32) temp_r4, 5U, 0U));
        if (temp_r3_2 > 0) {
            M2C_FIELD(arg0, s16 *, 0xE2) = (s16) (M2C_FIELD(arg0, s16 *, 0xE2) - temp_r3_2);
        }
    }
}