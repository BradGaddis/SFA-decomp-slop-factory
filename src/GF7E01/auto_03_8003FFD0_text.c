#include "types.h"

extern f32 lbl_80385B00;
extern const f32 lbl_80387544;
extern const f32 lbl_803875AC;

void fn_8003FFD0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80387544;
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80387544;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) lbl_80387544;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80387544;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80387544;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_80387544;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_80387544;
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) lbl_80387544;
    M2C_FIELD(arg0, f32 *, 8) = (f32) lbl_80387544;
    M2C_FIELD(arg0, f32 *, 4) = (f32) lbl_80387544;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (lbl_803875AC * lbl_80385B00);
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) lbl_80387544;
    M2C_FIELD(arg0, s16 *, 0x3A) = 0;
    M2C_FIELD(arg0, s16 *, 0x38) = 0;
}
