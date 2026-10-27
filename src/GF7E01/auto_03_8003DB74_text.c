#include "types.h"

extern const f32 lbl_80387500;
extern const f32 lbl_80387504;
extern const f32 lbl_80387508;
extern const f32 lbl_8038750C;
extern const f32 lbl_80387510;
extern const f32 lbl_80387514;
extern const f32 lbl_80387518;

void fn_8003DB74(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_80387500;
    M2C_FIELD(arg0, f32 *, 4) = (f32) lbl_80387500;
    M2C_FIELD(arg0, f32 *, 8) = (f32) lbl_80387500;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80387504;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) lbl_80387508;
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) lbl_80387508;
    M2C_FIELD(arg0, s8 *, 0x28) = 4;
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_80387500;
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) lbl_80387500;
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) lbl_8038750C;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) lbl_80387510;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_80387514;
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) lbl_80387518;
}

s32 fn_8003DBDC(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 0xC0);
    }
    return 1;
}
