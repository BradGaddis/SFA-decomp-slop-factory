#include "types.h"

void fn_18_382C(u8 *self) {
    u8 *p;

    p = *(u8 **)(self + 0x100);
    if ((*(u32 *)(p + 0x114) | *(u32 *)(p + 0x110)) & 0x4000) {
        *(u8 *)(self + 0xCC) = 0x1E;
    } else {
        *(u8 *)(self + 0xCC) = 0x11;
    }
}
