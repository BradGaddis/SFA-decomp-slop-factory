#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern const f32 lbl_80386EF8;

u32 fn_8001F928(u32 arg0, u32 arg1, u32 arg2) {
    u32 temp_r3;
    u32 b0;

    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        return 0U;
    }
    if ((u16) M2C_FIELD(arg1, u16 *, 0x28) >= 0x27U) {
        return 0U;
    }
    if (((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) != 0) && (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x40)) {
        return 0U;
    }
    temp_r3 = fn_8001EEC0(arg1, (u32) (u64) fn_800EB088(arg2 + 8, (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U));
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_80386EF8;
    M2C_FIELD(arg0, u16 *, 0xE2) = (u16) (M2C_FIELD(arg0, u16 *, 0xE2) + temp_r3);
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) - temp_r3);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
        fn_80020FD4(arg0);
        return 1U;
    }
    return 0U;
}
