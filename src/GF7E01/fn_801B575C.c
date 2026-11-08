#include "types.h"
typedef struct S { void **vt; } S;
int fn_801B575C(S *self, int a, int b, void *c) {
    u32 sp[2];
    int z;
    z = (a == 0);
    ((void (*)(S *, int, int, u32 *))self->vt[6])(self, a, b, sp);
    ((void (*)(S *, int, u32 *))self->vt[8])(self, z, sp);
    return sp[1];
}
