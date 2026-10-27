#include "types.h"

extern void *lbl_80385EC0;
extern const f32 lbl_80388448;

f32 fn_80089F7C(void) {
    if (((void *) lbl_80385EC0 != NULL) && ((s8) M2C_FIELD(lbl_80385EC0, u8 *, 0x180) != 0)) {
        return M2C_FIELD(lbl_80385EC0, f32 *, 0x4C);
    }
    return lbl_80388448;
}

void fn_80089FA4(void *arg0) {
    if (((void *) lbl_80385EC0 != NULL) && ((s8) M2C_FIELD(lbl_80385EC0, u8 *, 0x180) != 0)) {
        M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(lbl_80385EC0, f32 *, 0x38) * M2C_FIELD(lbl_80385EC0, f32 *, 0x4C));
        M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(lbl_80385EC0, f32 *, 0x3C) * M2C_FIELD(lbl_80385EC0, f32 *, 0x4C));
        M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(lbl_80385EC0, f32 *, 0x40) * M2C_FIELD(lbl_80385EC0, f32 *, 0x4C));
        return;
    }
    M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_80388448;
    M2C_FIELD(arg0, f32 *, 4) = (f32) lbl_80388448;
    M2C_FIELD(arg0, f32 *, 8) = (f32) lbl_80388448;
}

void fn_8008A00C(s8 arg0) {
    if ((void *) lbl_80385EC0 != NULL) {
        M2C_FIELD(lbl_80385EC0, s8 *, 0x180) = arg0;
    }
}
