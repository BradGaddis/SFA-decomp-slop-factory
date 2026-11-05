#include "types.h"

s16 fn_80091020(s16, f32);                          /* extern */
extern const f32 lbl_80388628;

void fn_800924A4(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x38) = fn_80091020(M2C_FIELD(arg0, s16 *, 0x38), lbl_80388628);
}
