#include "types.h"
#include "m2c_macros.h"
s32 hi(s32 a, s32 b) { return MULT_HI(a, b); }
u32 uhi(u32 a, u32 b) { return MULTU_HI(a, b); }
u32 clz(u32 x) { return CLZ(x); }
u32 rot(u32 x) { return ROTATE_RIGHT(x, 5); }
u32 bs(u32 x) { return BSWAP32(x); }
u32 rev(u32 x) { return REVERSE_BITS(x); }
