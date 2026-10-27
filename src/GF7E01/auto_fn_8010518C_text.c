#include "types.h"

s16 fn_80091020(s16, f32);                          /* extern */
extern const f32 lbl_80389F50;

void fn_8010518C(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x200) = fn_80091020(M2C_FIELD(arg0, s16 *, 0x200), lbl_80389F50);
}
