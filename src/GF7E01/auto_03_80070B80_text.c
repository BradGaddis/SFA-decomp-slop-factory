#include "types.h"

typedef struct { f32 x; f32 y; f32 z; } Vec3;
typedef struct { u8 pad[0x50]; f32 x; f32 y; f32 z; } GObj;

extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387E14;
extern const f32 lbl_80387E18;
extern const f32 lbl_80387E48;
extern const f64 lbl_80387E50;
extern GObj *lbl_80385190;

f32 fn_80070B80(f32 x) {
    f32 v;
    v = (x < lbl_80387DEC) ? lbl_80387DEC
      : (x >= lbl_80387DE8) ? lbl_80387DEC
      : (x >= lbl_80387E14) ? lbl_80387E18 * (lbl_80387DE8 - x) : lbl_80387DE8;
    return v;
}

f32 fn_80070BD0(Vec3 *p, f32 a, f32 b) {
    f32 r, rr, dx, dy, dz, d2, v;
    f64 s;
    r = lbl_80385DD4 * b;
    if (b > lbl_80387DE8) r += lbl_80385DD8;
    v = lbl_80387DEC;
    if (r <= v) {
        v = lbl_80387DEC;
    } else {
        rr = r + a;
        dx = p->x - lbl_80385190->x;
        dy = p->y - lbl_80385190->y;
        dz = p->z - lbl_80385190->z;
        d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > rr * rr) v = lbl_80387E48;
        else {
            v = __fres(rr) * ((lbl_80387DEC == d2) ? 0.0 : (f64) d2 * __frsqrte(d2));
        }
    }
    return v;
}
