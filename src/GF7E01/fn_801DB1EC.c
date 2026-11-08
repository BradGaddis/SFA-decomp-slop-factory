#include "types.h"

s32 fn_801DB1EC(u8 *self, s32 idx) {
    s32 i;
    u8 *p = self + 0x1F28;
    s32 r = 0;
    for (i = 0; i < 9; i++, p += 0x44) {
        u32 *tbl = *(u32 **)(p + 0xC);
        if (tbl != 0) {
            r = ((s32 (*)(u8 *, s32, s32, s32))tbl[idx])(self, 0, 0, 0);
            if (r != 0) break;
        }
    }
    return r;
}
