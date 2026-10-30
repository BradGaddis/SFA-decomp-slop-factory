#include "types.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 x, y, z; u8 pad[24]; } VecA;
typedef struct { f32 x, y, z; u8 pad[24]; } VecB;

typedef struct {
    u32 f00;
    u32 f04;
    f32 f08;
} Pack;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
} Shorts;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
} Tbl;

typedef struct Obj Obj;

struct Obj {
    u8 pad00[0x40];
    f32 f40;
    f32 f44;
    f32 f48;
    u8 pad4C[0x4];
    u32 f50;
    u32 f54;
    u32 f58;
    f32 f5C;
    f32 f60;
    u8 pad64[0x10];
    u32 f74;
    u8 pad78[0xC];
    Vec3 *f84;
    Tbl *f88;
    u8 pad8C[0x84];
    Vec3 m110;
    u32 f11C;
    u32 f120;
    f32 f124;
    f32 f128;
    f32 f12C;
    u8 pad130[0x4C];
    u8 m17C[0x13C];
    f32 f2B8;
    f32 f2BC;
    f32 f2C0;
    f32 f2C4;
    f32 f2C8;
    f32 f2CC;
};

extern u32 fn_80040EE0(Obj *o);
extern void fn_80040BC0(void *p, u32 v);
extern void fn_8004059C(void *p, u32 v);
extern void fn_8001295C(void *d, void *s, u32 n);
extern void fn_80012900(void *d, void *s, u32 n);
extern void fn_800131C4(void *d, void *a, void *b);
extern void fn_80040898(void *a, void *b, void *c, void *d);
extern void fn_8003C754(void *a, void *b);
extern void fn_80040028(Obj *o, u32 v);

void fn_80042F3C(Obj *o) {
    VecA a;
    VecB b;
    Vec3 c;
    Vec3 d;
    Vec3 e;
    Pack f;
    Shorts g;

    if (fn_80040EE0(o) == 0) {
        return;
    }
    if (o->f74 != 0) {
        o->f2B8 = o->f84->x;
        o->f2BC = o->f84->y;
        o->f2C0 = o->f84->z;
        o->f74 = 0;
    }
    fn_80040BC0(&o->m110, 0);
    fn_8004059C(o->m17C, 0);

    g.f00 = 0;
    g.f02 = (s16)(o->f88->f04 + 0x8000);
    g.f04 = 0;
    fn_8001295C(&a, &g, 4);
    fn_80012900(&b, &g, 4);
    fn_800131C4(&c, &o->f2B8, &b);

    d.x = o->f84->x;
    d.y = o->f84->y;
    d.z = o->f84->z;
    fn_800131C4(&d, &d, &b);
    fn_80040898(&d, &c, &d, o->m17C);
    fn_800131C4(&o->f2B8, &d, &a);
    fn_800131C4(&e, &o->m110, &a);

    o->f2C4 = o->f2B8 + e.x;
    o->f2C8 = o->f2BC + e.y;
    o->f2CC = o->f2C0 + e.z;

    f.f00 = g.f02 + o->f11C;
    f.f04 = o->f88->f00 + o->f120;
    f.f08 = o->f124;
    fn_8003C754(&e, &f);

    o->f40 = o->f2C4 + e.x;
    o->f44 = o->f2C8 + e.y;
    o->f48 = o->f2CC + e.z;
    o->f50 = -f.f04;
    o->f54 = f.f00;
    o->f58 = o->f88->f08;
    o->f5C = o->f128;
    o->f60 = o->f12C;
    fn_80040028(o, 0);
}
