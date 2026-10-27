#include "types.h"

s16 fn_80091020(s16, f32);                          /* extern */
extern const f32 lbl_80389B70;

void fn_800F6180(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x230) = fn_80091020(M2C_FIELD(arg0, s16 *, 0x230), lbl_80389B70);
}
