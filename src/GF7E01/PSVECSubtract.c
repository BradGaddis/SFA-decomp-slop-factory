#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

asm void PSVECSubtract(const register Vec *a, const register Vec *b,
                     register Vec *out) {
    psq_l f2, 0x0(a), 0, 0
    psq_l f4, 0x0(b), 0, 0
    ps_sub f6, f2, f4
    psq_st f6, 0x0(out), 0, 0
    psq_l f3, 0x8(a), 1, 0
    psq_l f5, 0x8(b), 1, 0
    ps_sub f7, f3, f5
    psq_st f7, 0x8(out), 1, 0
}
