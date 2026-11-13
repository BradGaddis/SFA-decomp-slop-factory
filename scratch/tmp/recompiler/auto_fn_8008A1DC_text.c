#include "types.h"


extern "C" {
s32 fn_8001EEC0(u8 *);

s32 fn_8008A1DC(u8 *o, u8 *p) {
    s32 v;
    u8 t;

    t = p[0x2A];
    if (t >= 5) {
        return 0;
    }
    if (*(s16 *)(o + 0xE6) > 0 && *(u16 *)(o + 8) == 0) {
        v = fn_8001EEC0(p);
        if (v >= *(s16 *)(o + 0xE8)) {
            *(s16 *)(o + 0xE6) -= v;
            if (*(s16 *)(o + 0xE6) <= 0) {
                *(s8 *)(o + 0xEB) = 0x3C;
                *(s16 *)(o + 0xE6) = 0;
            } else {
                *(s8 *)(o + 0xEA) = 4;
            }
        }
    }
    return 0;
}
}
