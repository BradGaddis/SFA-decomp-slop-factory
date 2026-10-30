#include "types.h"

extern void memcpy(void *, void *, u32);

void fn_5_10E0(u8 *self, void *src) {
    memcpy(self + 0x7C, src, 0x1C);
    if (*(s32 *)(self + 0x84) != 0xF && *(s32 *)(self + 0x84) != 9) {
        *(u32 *)(self + 0x78) = 0;
    }
}
