#include "types.h"

extern const f32 lbl_803894E8;

void fn_800D8FC8(void *arg0, s16 arg1, f32 farg0) {
    M2C_FIELD(arg0, s16 *, 0x22) = arg1;
    M2C_FIELD(arg0, s16 *, 0x24) = (s16) (lbl_803894E8 * farg0);
}
