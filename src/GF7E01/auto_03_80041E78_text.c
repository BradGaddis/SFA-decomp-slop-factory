#include "types.h"
extern u32 fn_80041E90();

extern const f32 lbl_803875E8;

void fn_80041E78(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_803875E8;
    M2C_FIELD(arg0, u32 (**)(u32), 0x20) = fn_80041E90;
}
