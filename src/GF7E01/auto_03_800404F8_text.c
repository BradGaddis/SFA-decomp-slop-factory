#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern const f32 lbl_80387540;
extern const f32 lbl_80387544;

void fn_800404F8(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 2);
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_80387544;
    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) lbl_80387544;
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x90) == 1) {
        M2C_FIELD(arg0, f32 *, 0xA8) = (f32) lbl_80387540;
        M2C_FIELD(arg0, f32 *, 0xAC) = (f32) lbl_80387540;
        M2C_FIELD(arg0, f32 *, 0xB0) = (f32) lbl_80387544;
        M2C_FIELD(arg0, f32 *, 0xB4) = (f32) lbl_80387540;
        M2C_FIELD(arg0, f32 *, 0xB8) = (f32) lbl_80387544;
        M2C_FIELD(arg0, f32 *, 0xBC) = (f32) lbl_80387544;
        return;
    }
    M2C_FIELD(arg0, f32 *, 0xA8) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0xAC) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0xB0) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0xB4) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0xB8) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0xBC) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
}
