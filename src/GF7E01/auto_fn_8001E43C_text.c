#include "types.h"

extern u8 lbl_802A2E40[];

s32 fn_8001E43C(void) {
    s32 r;
    s32 a, b, c;
    s32 flags;

    r = fn_8001ED0C(1, lbl_802A2E40[0], lbl_802A2E40[6]);
    if (r < 0) {
        return -1;
    }
    a = fn_8001ECC4(r, 0);
    b = fn_8001ECC4(r, 2);
    c = fn_8001ECC4(r, 1);
    flags = lbl_802A2E40[6] & 0xF;
    if (b == 0) {
        flags &= ~0xC;
    }
    if (c == 0) {
        flags &= ~2;
    }
    if (a == 0) {
        flags &= ~1;
    }
    if (flags == 0) {
        return -1;
    }
    return r;
}
