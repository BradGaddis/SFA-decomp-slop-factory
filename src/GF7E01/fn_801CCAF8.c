#include "types.h"

extern s32 fn_801CEB3C();

s32 fn_801CCAF8(u8 *self, s32 idx, u32 *out) {
    u8 *p = self + idx * 0x74;

    *out = 0;
    if (*(s32 *)(p + 0x130C) == 0) {
        return fn_801CEB3C(self, 0xFF000401);
    }
    *out = *(u32 *)(p + 0x131C);
    return 0;
}
