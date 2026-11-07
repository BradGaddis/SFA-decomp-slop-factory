#include "types.h"

extern "C" {
s32 fn_8001EEC0(const u8 *);

s32 fn_8008A1DC(u8 *o, const u8 *p) {
    const u8 *pp = p;
    u8 t = pp[0x2A];
    s32 v;

    if (t >= 5) {
        return 0;
    }
    if (*(s16 *)(o + 0xE6) > 0 && *(u16 *)(o + 8) == 0) {
        v = fn_8001EEC0(pp);
        if (v >= *(s16 *)(o + 0xE8)) {
            *(s16 *)(o + 0xE6) -= v;
            if (*(s16 *)(o + 0xE6) <= 0) {
                *(u8 *)(o + 0xEB) = 0x3C;
                *(s16 *)(o + 0xE6) = 0;
            } else {
                *(u8 *)(o + 0xEA) = 4;
            }
        }
    }
    return 0;
}
}
