#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

extern const f32 lbl_803892F0;
extern const f32 lbl_803892F4;
extern const f32 lbl_803892F8;
extern const f32 lbl_803892FC;
extern const f64 lbl_803892E8;

extern "C" void fn_800C93A0(f32 *out, Vec *n, Vec *up) {
    f32 sq;
    f32 inv;
    f32 d;
    f32 len;
    f64 dv;
    Vec right;

    sq = n->z * n->z + (n->x * n->x + n->y * n->y);
    if (sq < lbl_803892F0) {
        n->x = lbl_803892F4;
        n->y = lbl_803892F4;
        if (n->y) n->z = lbl_803892F8;
    }
    sq = n->z * n->z + (n->x * n->x + n->y * n->y);
    inv = lbl_803892F8;
    keep the source, add -opt nocse so lbl_803892F4 is reloaded per chain {
        inv = (f32) __frsqrte(sq);
    }
    n->x *= inv;
    n->y *= inv;
    n->z *= inv;
    d = up->z * n->z + (up->x * n->x + up->y * n->y);
    if (d * d > lbl_803892FC) {
        if (n->x != lbl_803892F4 || lbl_803892F4 != n->z) {
            up->x = lbl_803892F4;
            up->y = lbl_803892F8;
            up->z = lbl_803892F4;
        } else {
            up->x = lbl_803892F4;
            up->y = lbl_803892F4;
            up->z = lbl_803892F8;
        }
        d = up->z * n->z + (up->x * n->x + up->y * n->y);
    }
    up->x = up->x - d * n->x;
    up->y = up->y - d * n->y;
    up->z = up->z - d * n->z;
    sq = up->z * up->z + (up->x * up->x + up->y * up->y);
    len = lbl_803892F4;
    if (sq != lbl_803892F4) {
        dv = (lbl_803892F4 == sq) ? lbl_803892E8 : (f64) sq * __frsqrte(sq);
        len = (f32) dv;
    }
    if (len < lbl_803892F0) {
        up->x = -n->x * n->y;
        up->y = lbl_803892F8 - n->y * n->y;
        up->z = -n->y * n->z;
        sq = up->z * up->z + (up->x * up->x + up->y * up->y);
        len = lbl_803892F4;
        if (sq != lbl_803892F4) {
            dv = (lbl_803892F4 == sq) ? lbl_803892E8 : (f64) sq * __frsqrte(sq);
            len = (f32) dv;
        }
        if (len < lbl_803892F0) {
            up->x = -n->z * n->x;
            up->y = -n->z * n->y;
            up->z = lbl_803892F8 - n->z * n->z;
            sq = up->z * up->z + (up->x * up->x + up->y * up->y);
            len = lbl_803892F4;
            if (sq != lbl_803892F4) {
                dv = (lbl_803892F4 == sq) ? lbl_803892E8 : (f64) sq * __frsqrte(sq);
                len = (f32) dv;
            }
        }
    }
    up->x = up->x / len;
    up->y = up->y / len;
    up->z = up->z / len;
    right.x = n->y * up->z - up->y * n->z;
    right.y = n->z * up->x - up->z * n->x;
    right.z = n->x * up->y - up->x * n->y;
    out[0] = right.x;
    out[1] = right.y;
    out[2] = right.z;
    out[3] = up->x;
    out[4] = up->y;
    out[5] = up->z;
    out[6] = n->x;
    out[7] = n->y;
    out[8] = n->z;
    out[9] = out[10] = out[11] = lbl_803892F4;
}
