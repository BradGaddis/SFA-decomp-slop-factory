#include "types.h"
void fn_8015EF74(f32* dst, const f32* a, const f32* b, f32 t) {
    f32 omt = 1.0f - t;
    dst[0] = a[0] * omt + b[0] * t;
    dst[1] = a[1] * omt + b[1] * t;
    dst[2] = a[2] * omt + b[2] * t;
    dst[3] = a[3] * omt + b[3] * t;
}
