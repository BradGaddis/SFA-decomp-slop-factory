#define f fn_800E33E0
#include "types.h"
void f(f32 *o, f32 *p, f32 t) {
    f32 a0 = p[0], a1 = p[1], a2 = p[2];
    f32 d[3];
    d[0] = (f32)(p[3] - a0);
    d[1] = (f32)(p[4] - a1);
    d[2] = (f32)(p[5] - a2);
    o[0] = a0 + d[0] * t;
    o[1] = a1 + d[1] * t;
    o[2] = a2 + d[2] * t;
}
