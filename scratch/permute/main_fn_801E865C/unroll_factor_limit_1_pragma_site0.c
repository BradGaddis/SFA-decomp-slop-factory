#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_8021C020;

void fn_801E865C(f32 *m, f32 *out) {
    f32 p0 = m[0];
    f32 p1 = m[1];
    f32 p2 = m[2];
    f32 p3 = m[3];
    f32 p4 = m[4];
    f32 p5 = m[5];
    f32 p6 = m[6];
    f32 p7 = m[7];
    f32 p8 = m[8];
    f32 det;
    f32 scale = lbl_8021C020;

    det = (p6 * p1 * p5 + p8 * p0 * p4 + p7 * p2 * p3)
        - (p7 * p0 * p5 + p8 * p1 * p3 + p6 * p2 * p4);

    out[0] = scale * ((p5 * p7 - p4 * p8) / det);
    out[1] = scale * ((p2 * p7 - p1 * p8) / det);
    out[2] = scale * ((p1 * p5 - p2 * p4) / det);
    out[3] = scale * ((p5 * p6 - p3 * p8) / det);

    out[4] = scale * ((p2 * p6 - p0 * p8) / det);
    out[5] = scale * ((p2 * p3 - p0 * p5) / det);
    out[6] = scale * ((p4 * p6 - p3 * p7) / det);
    out[7] = scale * ((p1 * p6 - p0 * p7) / det);
    out[8] = scale * ((p0 * p4 - p1 * p3) / det);
}
