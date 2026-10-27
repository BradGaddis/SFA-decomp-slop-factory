#include "types.h"

s16 fn_80091020(s16, f32);                          /* extern */
extern const f32 lbl_80389BA8;

void fn_800F78DC(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x2A0) = fn_80091020(M2C_FIELD(arg0, s16 *, 0x2A0), lbl_80389BA8);
}
