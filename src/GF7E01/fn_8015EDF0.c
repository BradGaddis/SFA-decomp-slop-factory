#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

void fn_8015EDF0(Vec *out, const Vec *a, const Vec *b, f32 t) {
    out->x = a->x + (b->x - a->x) * t;
    out->y = a->y + (b->y - a->y) * t;
    out->z = a->z + (b->z - a->z) * t;
}
