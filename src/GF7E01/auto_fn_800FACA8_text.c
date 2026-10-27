#include "types.h"

f32 fn_8015F068(s32);                               /* extern */
extern const f32 lbl_80389BE4;

void fn_800FACA8(void *arg0, void *arg1, void *arg2, void *arg3) {
    M2C_FIELD(arg2, s32 *, 0) = (s32) (M2C_FIELD(arg2, s32 *, 0) + M2C_FIELD(arg3, s32 *, 0));
    M2C_FIELD(arg2, s32 *, 4) = (s32) (M2C_FIELD(arg2, s32 *, 4) + M2C_FIELD(arg3, s32 *, 4));
    M2C_FIELD(arg2, s32 *, 8) = (s32) (M2C_FIELD(arg2, s32 *, 8) + M2C_FIELD(arg3, s32 *, 8));
    if (M2C_FIELD(arg1, f32 *, 0) > lbl_80389BE4) {
        M2C_FIELD(arg0, f32 *, 0) = (f32) ((M2C_FIELD(arg1, f32 *, 0) * fn_8015F068(M2C_FIELD(arg2, s32 *, 0))) + M2C_FIELD(arg0, f32 *, 0));
    }
    if (M2C_FIELD(arg1, f32 *, 4) > lbl_80389BE4) {
        M2C_FIELD(arg0, f32 *, 4) = (f32) ((M2C_FIELD(arg1, f32 *, 4) * fn_8015F068(M2C_FIELD(arg2, s32 *, 4))) + M2C_FIELD(arg0, f32 *, 4));
    }
    if (M2C_FIELD(arg1, f32 *, 8) > lbl_80389BE4) {
        M2C_FIELD(arg0, f32 *, 8) = (f32) ((M2C_FIELD(arg1, f32 *, 8) * fn_8015F068(M2C_FIELD(arg2, s32 *, 8))) + M2C_FIELD(arg0, f32 *, 8));
    }
}
