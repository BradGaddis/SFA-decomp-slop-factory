#include "types.h"

s16 fn_80091020(s16, f32);                          /* extern */
extern const f32 lbl_8038A2E0;

void fn_8010E968(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x290) = fn_80091020(M2C_FIELD(arg0, s16 *, 0x290), lbl_8038A2E0);
}
