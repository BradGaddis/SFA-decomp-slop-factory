#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
    s16 h;
} Gap;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Aligned4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    void *p;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    u8 b;
} CbArg;

extern Gap lbl_802A65A0;
extern Vec3 lbl_80223480;
extern const f32 lbl_80387088;
extern const f32 lbl_803870A0;

extern f32 fn_8015E8A8(void *, void *, void *);
extern f32 fn_8015ECE4(void *);

u32 fn_80025494(u32 arg0, f32 farg0) {
    f32 v[4];
    Aligned4 tmp __attribute__((aligned(16)));
    CbArg sp;
    u32 count;
    s32 i;
    u8 *p;
    s16 n;
    void *obj;
    f32 f;
    f32 (*cb)(void *, void *, CbArg *);

    count = 0;
    i = 0;
    sp.p = 0;
    sp.f0 = lbl_80387088;
    p = (u8 *) lbl_802A65A0.w0;
    n = lbl_802A65A0.h;
    for (i = 0; i < n; i++, p += 0xA0) {
        obj = *(void **) p;
        if (obj == NULL) {
            continue;
        }
        if (*(u32 *) obj != *(u32 *) (p + 4)) {
            continue;
        }
        if (*(u32 *) arg0 == (u32) obj) {
            continue;
        }
        if ((*(u32 *) (arg0 + 0x24) & *(u16 *) ((u8 *) obj + 0xC8)) == 0) {
            continue;
        }
        v[0] = *(f32 *) (p + 0x40);
        v[1] = *(f32 *) (p + 0x44);
        v[2] = *(f32 *) (p + 0x48);
        f = fn_8015E8A8(&tmp, &v, (void *) (arg0 + 4));
        f = fn_8015ECE4(&tmp);
        if (!(f < *(f32 *) (arg0 + 0x10))) {
            continue;
        }
        count++;
        sp.p = *(void **) p;
        sp.f0 = lbl_803870A0;
        sp.f1 = v[0];
        sp.f2 = v[1];
        sp.f3 = v[2];
        sp.f4 = lbl_80223480.x;
        sp.f5 = lbl_80223480.y;
        sp.f6 = lbl_80223480.z;
        sp.b = *(u8 *) ((u8 *) obj + 0xCC);
        if (sp.p == NULL) {
            continue;
        }
        if ((*(u8 *) ((u8 *) sp.p + 5) & 2) == 0) {
            continue;
        }
        if ((u32) (*(u32 *) sp.p + 0x10000) == 0xFFFF) {
            continue;
        }
        cb = *(f32 (**)(void *, void *, CbArg *)) ((u8 *) sp.p + 0xC4);
        if (cb == NULL) {
            continue;
        }
        if (*(u16 *) (arg0 + 0x28) >= 0xA8) {
            continue;
        }
        f = cb(sp.p, (void *) arg0, &sp);
    }
    return count;
}
