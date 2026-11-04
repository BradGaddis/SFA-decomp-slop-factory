#include "types.h"

s32 fn_801DFC70(u8 *self) {
    u8 *p = self + (*(s32 *) (self + 0xBC) % 8) * 0x14;
    s32 v;
    s32 r;

    v = *(s32 *) (p + 0xC4);
    if (v == 0) {
        v = 0x11;
    } else {
        v = *(s32 *) (p + 0xD4);
    }
    r = v;
    if (v == 0x51 || v == 0x61) {
        r = 0x41;
    }
    return r;
}
