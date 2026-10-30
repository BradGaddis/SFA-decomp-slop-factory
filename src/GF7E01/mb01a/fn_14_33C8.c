#include "types.h"

s32 fn_14_33C8(u8 *self) {
    u8 *p;

    p = *(u8 **)(self + 0x10);
    *(u8 *)(*(u8 **)(*(u8 **)(p + 0x10) + 0x10) + 0x112) = 1;
    return 0;
}
