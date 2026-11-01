#include "types.h"

extern "C" {

typedef struct { f32 x, y, z; } Vec;

Vec fn_800E3300(const f32 (*m)[3], const Vec* v) {
    Vec t;

    t.x = v->x * m[0][0] + v->y * m[1][0] + v->z * m[2][0];
    t.y = v->x * m[0][1] + v->y * m[1][1] + v->z * m[2][1];
    t.z = v->x * m[0][2] + v->y * m[1][2] + v->z * m[2][2];
    return t;
}

}
