#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223480;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
extern const f32 lbl_80386F38;
extern const f32 lbl_80386F70;

void fn_80020BC4(void *__restrict arg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) lbl_80386F38;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_80386F38;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_80386F70;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80386F38;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 8);
    M2C_FIELD(arg0, s32 *, 0x2C) = 0x2000;
    M2C_FIELD(arg0, s32 *, 0x30) = 0x200;
    M2C_FIELD(arg0, s32 *, 0x34) = 0x10;
    M2C_FIELD(arg0, s32 *, 0x38) = 0x2000;
    M2C_FIELD(arg0, s32 *, 0x3C) = -0x2000;
    M2C_FIELD(arg0, s16 *, 0x40) = 0x64;
}
