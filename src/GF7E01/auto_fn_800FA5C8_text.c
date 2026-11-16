#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

extern f32 lbl_80389BE4;
extern f32 lbl_80389C00;
extern f32 lbl_80389C04;
extern f32 lbl_80389C14;
extern void fn_8015E8A8(Vec3 *out, Vec3 *a, Vec3 *b);
extern f32 fn_8015ECE4(Vec3 *v);

f32 fn_800FA5C8(Vec3 *o, Vec3 *p1, Vec3 *p2, Vec3 *p3)
{
    f32 three = lbl_80389C04;
    f32 len = lbl_80389BE4;
    f32 t = len;
    f32 step = lbl_80389C14;
    f32 one = lbl_80389C00;
    Vec3 p __attribute__((aligned(16)));
    Vec3 cur __attribute__((aligned(16)));
    Vec3 d __attribute__((aligned(16)));

    cur.x = o->x;
    cur.y = o->y;
    cur.z = o->z;
    do {
        f32 u = one - t;
        f32 u2 = u * u;
        f32 u3 = u2 * u;
        f32 tu = three * u;
        f32 tu2 = three * u2;
        f32 t2 = t * t;
        f32 t3 = t2 * t;

        p.x = u3 * o->x + tu2 * t * p1->x + tu * t2 * p2->x + t3 * p3->x;
        p.y = u3 * o->y + tu2 * t * p1->y + tu * t2 * p2->y + t3 * p3->y;
        p.z = u3 * o->z + tu2 * t * p1->z + tu * t2 * p2->z + t3 * p3->z;
        fn_8015E8A8(&d, &p, &cur);
        len += fn_8015ECE4(&d);
        cur.x = p.x;
        cur.y = p.y;
        cur.z = p.z;
        if (t >= one) {
            break;
        }
        t += step;
    } while (1);
    return len;
}
