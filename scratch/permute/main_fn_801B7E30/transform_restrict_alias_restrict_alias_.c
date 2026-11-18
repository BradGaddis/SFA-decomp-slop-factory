#include "types.h"

typedef struct {
    u8 pad00[0x18];
    u32 *out;
    u8 pad1C[4];
    s32 stride;
    u8 *a;
    u8 *b;
} S;

void fn_801B7E30(S * __restrict p) {
    S *self = p;
    s32 stride = self->stride;
    u8 *a = self->a;
    u8 *b = self->b;
    u32 *out = self->out;
    s32 i;

    for (i = 0; i < 8; i++) {
        u32 c0, c1, c2, c3, c4, c5, c6, c7;
        __dcbt(b + stride, 0);
        c0 = (a[1] + b[0] + b[1] + 2) + a[0];
        c1 = (a[2] + b[1] + b[2] + 2) + a[1];
        c2 = (a[3] + b[2] + b[3] + 2) + a[2];
        c3 = (a[4] + b[3] + b[4] + 2) + a[3];
  c5 = (a[6] + b[5] + b[6] + 2) + a[5];
         c4 = (a[5] + b[4] + b[5] + 2) + a[4];
        c6 = (a[7] + b[6] + b[7] + 2) + a[6];
        c7 = (a[8] + b[7] + b[8] + 2) + a[7];
        out[0] = (((c0 >> 2) & 0xFF) << 24) | (((c1 >> 2) & 0xFF) << 16)
               | (((c2 >> 2) & 0xFF) << 8) | ((c3 >> 2) & 0xFF);
        out[1] = (((c4 >> 2) & 0xFF) << 24) | (((c5 >> 2) & 0xFF) << 16)
               | ((c7 >> 2) & 0xFF) | (((c6 >> 2) & 0xFF) << 8);
        a += stride;
        b += stride;
        out += 2;
    }
}
