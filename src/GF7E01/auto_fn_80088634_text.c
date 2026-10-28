#include "types.h"

u32 fn_80088334(s32);
void fn_80088324(void *);

__declspec(section ".data") extern M2C_UNK lbl_8020B348;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385CC0;
extern const f32 lbl_8038839C;

void fn_80088634(u32 arg0, u32 arg1) {
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x110;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B348;
        M2C_FIELD(temp_r3, u32 (**)(s32), 0x20) = fn_80088334;
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = fn_80088324;
        M2C_FIELD(temp_r3, u32 *, 0x38) = arg0;
        M2C_FIELD(temp_r3, s16 *, 0x50) = (s16) arg1;
        M2C_FIELD(temp_r3, s16 *, 0x52) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x54) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x64) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x68) = (s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA);
        M2C_FIELD(temp_r3, s32 *, 0x6C) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x56) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x58) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x5A) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x5C) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x5E) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x5F) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x60) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x61) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x70) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0x74) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0x78) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0x7C) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, s32 *, 0x88) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x80) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x98) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, s16 *, 0xA0) = 0;
        M2C_FIELD(temp_r3, s16 *, 0xA2) = 0;
        M2C_FIELD(temp_r3, s16 *, 0xA4) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x8C) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0x90) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0x94) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, s16 *, 0xA6) = 0;
        M2C_FIELD(temp_r3, f32 *, 0xA8) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xAC) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xB0) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xB4) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xB8) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, s16 *, 0xBC) = 0;
        M2C_FIELD(temp_r3, s8 *, 0xBE) = 0;
        M2C_FIELD(temp_r3, s8 *, 0xBF) = 0;
        M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, s16 *, 0xD4) = 0;
        M2C_FIELD(temp_r3, s8 *, 0xD6) = 0;
        M2C_FIELD(temp_r3, s8 *, 0xD7) = 0;
        M2C_FIELD(temp_r3, f32 *, 0xD8) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xDC) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xE0) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xE4) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xE8) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, s16 *, 0xEC) = 0;
        M2C_FIELD(temp_r3, s8 *, 0xEE) = 0;
        M2C_FIELD(temp_r3, s8 *, 0xEF) = 0;
        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xF4) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xF8) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0xFC) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) lbl_8038839C;
        M2C_FIELD(temp_r3, s16 *, 0x104) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x106) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x107) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x108) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x109) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x10A) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x10B) = 0;
        M2C_FIELD(temp_r3, u8 *, 0x10C) = (u8) *((u8 *)&lbl_80385CC0 + (s8) M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x38), u8 *, 0x1FA));
        M2C_FIELD(temp_r3, s8 *, 0x10D) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x10E) = 0;
    }
}
