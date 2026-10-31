#include "types.h"

extern u8 lbl_802F9A40[];
extern s32 memcmp();

s32 __CARDAccess(u8 *self, u8 *b) {
    u8 *p = *(u8 **)(self + 0x10C);

    if (b[0] == 0xFF) {
        return -4;
    }
    if (p == lbl_802F9A40 ||
        (memcmp(b, p, 4) == 0 && memcmp(b + 4, p + 4, 2) == 0)) {
        return 0;
    }
    return -0xA;
}
