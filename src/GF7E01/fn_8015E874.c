#include "types.h"

typedef struct {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3;

void fn_8015E874(Vec3* out, Vec3* a, Vec3* b) {
    f32 x = a->x + b->x;
    f32 y = a->y + b->y;
    f32 z = a->z + b->z;

    out->x = x;
    out->y = y;
    out->z = z;
}
