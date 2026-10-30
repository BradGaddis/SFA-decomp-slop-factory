#include "types.h"

typedef struct {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
    /* 0xC */ f32 w;
} Vec4;

void fn_8015E63C(Vec4* out, Vec4* in, f32 scale) {
    f32 x = in->x * scale;
    f32 y = in->y * scale;
    f32 z = in->z * scale;
    f32 w = in->w * scale;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
