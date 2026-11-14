#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct { f32 x; f32 y; f32 z; } Vec3;

typedef struct {
    u8 pad000[0x20];
    f32 f20;
    u8 pad024[0x2C - 0x24];
    f32 m[16];
    u8 pad06C[0x94 - 0x6C];
    f32 f98;
    f32 f94;
} GObj;

extern "C" GObj *lbl_80385190;
extern "C" f32 lbl_80385DD4;
extern "C" const f32 lbl_80387DE8;
extern "C" const f32 lbl_80387DEC;
extern "C" const f32 lbl_80387E48;
extern "C" const f64 lbl_80387E50;
extern "C" f64 __fabs(f64);
extern "C" f32 __fres(f32);
extern "C" void fn_80013160(Vec3 *, Vec3 *);

extern "C" f32 fn_80068C7C(Vec3 *p, f32 a, f32 b, s32 flag) {
    Vec3 v;
    f32 h;
    f32 r;
    f32 d2;

    if ((b <= lbl_80387DEC) != 0) {
        h = a;
        r = lbl_80385DD4;
        if (flag == 0) {
            r = r + a;
        }
        if (a < lbl_80387DEC) {
            h = -a;
        }
        v.x = p->x - lbl_80385190->m[9];
        v.y = p->y - lbl_80385190->m[10];
        v.z = p->z - lbl_80385190->m[11];
        fn_80013160((Vec3 *)(&v),(Vec3 *)(&v));
        if (v.z > h) {
            return lbl_80387E48;
        }
        if (lbl_80385190->f98 * __fabs(v.x)
                > lbl_80385190->f94 * __fabs(v.z) + h
            || lbl_80385190->f98 * __fabs(v.y)
                > lbl_80385190->f94 * __fabs(v.z) * lbl_80385190->f20 + h) {
            return lbl_80387E48;
        }
        d2 = v.z * v.z + (v.x * v.x + v.y * v.y);
        if (d2 > r * r) {
            return lbl_80387DE8;
        }
        if (v.z >= lbl_80387DEC) {
            return lbl_80387DEC;
        }
        return (f32) (__fres(r) * ((lbl_80387DEC == d2) ? lbl_80387E50
                                    : (f64) d2 * __frsqrte(d2)));
    }
    h = b;
    if (flag == 0) {
        h = h + a;
    }
    if (a < lbl_80387DEC) {
        a = -a;
    }
    v.x = p->x - lbl_80385190->m[9];
    v.y = p->y - (*lbl_80385190).m[10];
    v.z = p->z - lbl_80385190->m[11];
    d2 = v.z * v.z + (v.x * v.x + v.y * v.y);
    if (d2 > h * h) {
        return lbl_80387E48;
    }
    fn_80013160((Vec3 *)(&v),(Vec3 *)(&v));
    if (v.z > a) {
        return lbl_80387E48;
    }
    if (lbl_80385190->f98 * __fabs(v.x)
            > lbl_80385190->f94 * __fabs(v.z) + a
        || lbl_80385190->f98 * __fabs(v.y)
            > lbl_80385190->f94 * __fabs(v.z) * lbl_80385190->f20 + a) {
        return lbl_80387E48;
    }
    if (v.z >= lbl_80387DEC) {
        return lbl_80387DEC;
    }
    return (f32) (__fres(h) * ((lbl_80387DEC == d2) ? lbl_80387E50
                                : (f64) d2 * __frsqrte(d2)));
}
