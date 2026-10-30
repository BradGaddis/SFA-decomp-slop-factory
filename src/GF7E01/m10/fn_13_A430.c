#include "types.h"

M2C_UNK fn_800C25B8();

s32 fn_13_A430(s32 unused, u8 *arg1) {
    s16 t = *(s16 *)(arg1 + 0x14);
    s32 v = t;
    if ((v >= 0) && (v < 0x642)) {
        fn_800C25B8(v);
    }
    return 0;
}
