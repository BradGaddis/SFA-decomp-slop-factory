extern "C" {
#include "types.h"

extern M2C_UNK lbl_80385760;
extern "C" u32 fn_8001295C(u32, u32, u32);

u32 fn_80123974(u32 arg0, u32 arg1, u32 arg2) {
    s16 sp8[3];

    sp8[0] = (s16) M2C_FIELD(arg1, s32 *, 0);
    sp8[1] = (s16) M2C_FIELD(arg1, s32 *, 4);
    sp8[2] = (s16) M2C_FIELD(arg1, s32 *, 8);
    return fn_8001295C(arg0, (u32) sp8, (u32) *((u8 *) &lbl_80385760 + (u8) arg2));
}
}
