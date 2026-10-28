#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

void fn_8015E8DC(Vec *out, const Vec *v, f32 scale) {
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}
