#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

asm f32 PSQUATDotProduct(const register Vec *a, const register Vec *b) {
    psq_l f2, 0x4(a), 0, 0
    psq_l f3, 0x4(b), 0, 0
    ps_mul f2, f2, f3
    psq_l f5, 0x0(a), 0, 0
    psq_l f4, 0x0(b), 0, 0
    ps_madd f3, f5, f4, f2
    ps_sum0 f1, f3, f2, f2
}
