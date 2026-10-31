#include "types.h"

extern u8 lbl_802F9A40[];
extern s32 fn_801F6ED0();

s32 fn_80153A9C(u8 *self, u8 *b) {
    u8 *p = *(u8 **)(self + 0x10C);

    if (b[0] == 0xFF) {
        return -4;
    }
    if (p == lbl_802F9A40 ||
        (fn_801F6ED0(b, p, 4) == 0 && fn_801F6ED0(b + 4, p + 4, 2) == 0)) {
        return 0;
    }
    return -0xA;
}
