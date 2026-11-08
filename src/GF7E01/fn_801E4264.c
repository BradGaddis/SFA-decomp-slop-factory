#include "types.h"

__declspec(section ".data") extern f64 lbl_8021BA50;

u32 fn_801E4264(u32 arg0, u32 arg1) {
    return fn_801E5268((s32) arg0, (s32) (lbl_8021BA50 * (f64) M2C_FIELD(arg0, s32 *, 0x1DC)));
}
