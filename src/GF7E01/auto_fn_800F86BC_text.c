#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad0[0x80];
    Vec3 f80;       /* 0x80 */
    u8 pad1[0x19c];
    f32 f228;       /* 0x228 */
    u8 pad2[4];
    f32 f230;       /* 0x230 */
    f32 f234;       /* 0x234 */
} Obj;

extern f32 lbl_80389BA8;
extern f32 lbl_80389BB4;
extern f32 lbl_80389BD4;
extern void fn_800FA944(Vec3 *out, Vec3 *p0, Vec3 *p1, Vec3 *p2, Vec3 *p3, f32 t);
extern void fn_8015E8A8(Vec3 *out, Vec3 *a, Vec3 *b);
extern f32 fn_8015ECE4(Vec3 *v);

f32 fn_800F86BC(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *d, Obj *o)
{
    Vec3 p __attribute__((aligned(16)));
    Vec3 cur __attribute__((aligned(16)));
    Vec3 diff __attribute__((aligned(16)));
    f32 limit = lbl_80389BB4;
    f32 step = lbl_80389BD4;
    f32 len;
    f32 v = o->f234;
    f32 t = v;
    u32 flag;

    if (lbl_80389BA8 == v) {
        cur.x = a->x;
        cur.y = a->y;
        cur.z = a->z;
        flag = 1;
        len = lbl_80389BA8;
    } else {
        cur.x = o->f80.x;
        cur.y = o->f80.y;
        cur.z = o->f80.z;
        flag = 0;
        len = o->f230;
    }
    while (t < limit) {
        t += step;
        fn_800FA944(&p, a, b, c, d, t);
        fn_8015E8A8(&diff, &p, &cur);
        len += fn_8015ECE4(&diff);
        cur.x = p.x;
        cur.y = p.y;
        cur.z = p.z;
        if (flag) {
            if (len >= o->f230) {
                break;
            }
        } else {
            if (len >= o->f230 + o->f228) {
                break;
            }
        }
    }
    o->f230 = len;
    return t;
}
