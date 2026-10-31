#include "types.h"

#define WG8 (*(volatile u8 *)0xCC008000)
#define WG32 (*(volatile u32 *)0xCC008000)

#define SET_REG_FIELD(reg, size, shift, val) \
    do { \
        (reg) = ((u32) __rlwimi((u32) (reg), (val), (shift), 32 - (shift) - (size), \
                                31 - (shift))); \
    } while (0)

extern u8 *__GXData;

void GXSetTevSwapMode(u32 idx, u32 a, u32 b) {
    u8 *gx = __GXData;
    u32 *reg = (u32 *) (gx + idx * 4 + 0x170);

    SET_REG_FIELD(*reg, 2, 0, a);
    SET_REG_FIELD(*reg, 2, 2, b);
    WG8 = 0x61;
    WG32 = *reg;
    *(u16 *) (gx + 2) = 0;
}
