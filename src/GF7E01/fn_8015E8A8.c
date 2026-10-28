#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

void fn_8015E8A8(Vec *out, const Vec *a, const Vec *b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}
