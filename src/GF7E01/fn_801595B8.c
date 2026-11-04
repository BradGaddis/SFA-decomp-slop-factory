#include "types.h"

void fn_801595B8(u8 *self, f32 x, f32 y, f32 z) {
    *(f32 *)(self + 0x28) = x;
    *(f32 *)(self + 0x2C) = y;
    *(f32 *)(self + 0x30) = z;
}
