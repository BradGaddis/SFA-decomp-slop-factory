#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad0[0x80];
    Vec3 f80;       /* 0x80 */
    u8 pad1[0x138];
    f32 f1c4;       /* 0x1c4 */
    f32 f1c8;       /* 0x1c8 */
    f32 f1cc;       /* 0x1cc */
    f32 f1d0;       /* 0x1d0 */
} Obj;

extern f32 lbl_80389F60;
extern f32 lbl_80389F64;
extern f32 lbl_80389F70;
extern f32 lbl_80389F80;
extern f32 lbl_80389F84;
extern void fn_800FA944(Vec3 *out, Vec3 *p0, Vec3 *p1, Vec3 *p2, Vec3 *p3, f32 t);
extern void fn_8015E8A8(Vec3 *out, Vec3 *a, Vec3 *b);
extern f32 fn_8015ECE4(Vec3 *v);

f32 fn_80106868(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *d, Obj *o)
{
    Vec3 p __attribute__((aligned(16)));
    Vec3 cur __attribute__((aligned(16)));
    Vec3 diff __attribute__((aligned(16)));
    f32 t;
    f32 limit = lbl_80389F64;
    f32 len;
    f32 step = lbl_80389F80;
    f32 v = o->f1d0;

    t = v;
    if (lbl_80389F70 == v) {
        cur.x = a->x;
        cur.y = a->y;
        cur.z = a->z;
        len = lbl_80389F70;
    } else {
        cur.x = o->f80.x;
        cur.y = o->f80.y;
        cur.z = o->f80.z;
        len = o->f1cc;
    }
    while (t < limit) {
        f32 prev_t = t;
        f32 prev_len;

        t = t + step;
        prev_len = len;
        fn_800FA944(&p, a, b, c, d, t);
        fn_8015E8A8(&diff, &p, &cur);
        len = len + fn_8015ECE4(&diff);
        if (len >= o->f1cc + o->f1c4) {
            if (lbl_80389F84 == step) {
                break;
            }
            len = prev_len;
            t = prev_t;
            step = step * lbl_80389F60;
        }
        if (len >= o->f1c8) {
            len = o->f1c8;
            t = limit;
            break;
        }
        cur.x = p.x;
        cur.y = p.y;
        cur.z = p.z;
    }
    o->f1cc = len;
    return t;
}
