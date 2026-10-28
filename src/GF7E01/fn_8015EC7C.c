#include "types.h"
typedef struct { f32 x, y, z; } Vec;
void fn_8015EC7C(Vec* out, Vec* a, Vec* b) {
    Vec t;
    t.x = a->y * b->z - a->z * b->y;
    t.y = a->z * b->x - a->x * b->z;
    t.z = a->x * b->y - a->y * b->x;
    out->x = t.x;
    out->y = t.y;
    out->z = t.z;
}
