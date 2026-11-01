#include "types.h"

extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern const f32 lbl_80387370;
extern const f32 lbl_803873A8;

s16 fn_80039138(void *arg0, void *arg1, s16 arg2, s16 arg3, s32 arg4) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) arg2;
    M2C_FIELD(arg0, f32 *, 4) = (f32) arg3;
    M2C_FIELD(arg0, f32 *, 8) = (f32) lbl_803873A8;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_80387370;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_80387370;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, s16 *, 4);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, s16 *, 6);
    if (arg4 == 0) {
        M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg1, f32 *, 8) * lbl_80385CE8);
        M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg1, f32 *, 8) * lbl_80385CEC);
    } else {
        M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 8);
    }
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x40) = 0x01020004;
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) M2C_FIELD(arg1, s32 *, 0);
    return M2C_FIELD(arg1, s16 *, 4);
}
