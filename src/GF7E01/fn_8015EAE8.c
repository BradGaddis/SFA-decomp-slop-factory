#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern f32 lbl_802FA0B0[16];

void fn_8015EAE8(Vec *out, Vec *in) {
    f32 a;
    f32 b;
    f32 c;

    a = lbl_802FA0B0[0] * in->x + lbl_802FA0B0[4] * in->y + lbl_802FA0B0[8] * in->z;
    b = lbl_802FA0B0[1] * in->x + lbl_802FA0B0[5] * in->y + lbl_802FA0B0[9] * in->z;
    c = lbl_802FA0B0[2] * in->x + lbl_802FA0B0[6] * in->y + lbl_802FA0B0[10] * in->z;
    out->x = a;
    out->y = b;
    out->z = c;
}
