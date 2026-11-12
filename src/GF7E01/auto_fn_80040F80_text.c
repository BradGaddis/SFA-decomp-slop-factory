#include "types.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 x, y, z; u8 pad[24]; } VecA;
typedef struct { s32 f00; s32 f04; f32 f08; } Pack;
typedef struct { s16 f00; s16 f02; s16 f04; } Shorts;
typedef struct { u32 f00; u32 f04; u32 f08; } Tbl;

typedef struct Obj {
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
    u8 pad78[0x8];
    u8* f80;
    u8* f84;
    Tbl* f88;
    u8 pad8C[0x84];
    Vec3 m110;
    u32 f11C;
    u32 f120;
    f32 f124;
    f32 f128;
    f32 f12C;
    u8 pad130[0x4C];
    u8 m17C[0x13C];
    s16 f2B8;
    u8 pad2BA[0x2];
    f32 f2BC;
    Vec3 m2C0;
    u8 pad2CC[0x4];
} Obj;

extern u32 fn_80040EE0(Obj* o);
extern void fn_80013454(void* d, void* s, void* m);
extern void fn_80040C8C(void* a, void* b, s32 c, f32 f);
extern void fn_800406C8(void* a, void* b, s32 c, f32 f);
extern void fn_80040BC0(void* p, u32 v);
extern void fn_8004059C(void* p, u32 v);
extern void fn_8001295C(void* d, void* s, u32 n);
extern void fn_800131C4(void* d, void* a, void* b);
extern void fn_80040898(void* a, void* b, void* c, void* d);
extern void fn_8003C754(void* a, void* b);
extern void fn_80040D80(void* a, void* b, void* c);
extern void fn_80040028(Obj* o, u32 v);

extern u8 lbl_80226960[];
extern s32 lbl_80385AFC;
extern const f32 lbl_803875C0;
extern const f32 lbl_803875C4;
extern const f32 lbl_803875C8;
extern const f32 lbl_80385B00;

void fn_80040F80(Obj* o) {
    VecA a;
    Vec3 c;
    Vec3 d;
    Pack f;
    Shorts g;
    u8 h[0x10] __attribute__((aligned(16)));
    u8* p;
    u8* base;
    f32 t;
    f32 t0;
    f32 t1;
    f32 t2;

    base = lbl_80226960;
    if (fn_80040EE0(o) == 0) {
        return;
    }
    p = o->f80;
    fn_80013454(&c, base + 0x2B8, (void*)(*(u32*)(p + 0x32C) + 0x7F8));
    fn_80013454(&c, &c, p + 0x2A4);
    if (o->f74 != 0) {
        fn_80040C8C(&o->m110, base + 0x2C4, 0, lbl_803875C0);
        fn_800406C8(o->m17C, base + 0x2E4, 0, lbl_803875C0);
        o->f2B8 = 0;
        o->f2BC = lbl_803875C0;
        o->m2C0.x = c.x;
        o->m2C0.y = c.y;
        o->m2C0.z = c.z;
        o->f74 = 0;
        o->f2B8 = (s16)(o->f2B8 + ((lbl_80385AFC * 0x30) >> 8));
        o->f2BC = o->f2BC + lbl_803875C4 * lbl_80385B00;
        t = o->f2BC;
        o->f2BC = t > lbl_803875C8 ? lbl_803875C8 : t;
    }
    fn_80040BC0(&o->m110, 0);
    fn_8004059C(o->m17C, 0);
    fn_80040898(&o->m2C0, &o->m2C0, &c, o->m17C);
    g.f00 = 0;
    g.f02 = (s16)(o->f88->f04 + o->f2B8 + 0x8000);
    g.f04 = 0;
    fn_8001295C(&a, &g, 4);
    fn_800131C4(&d, &o->m110, &a);
    f.f00 = g.f02 + o->f11C;
    f.f04 = o->f120;
    f.f08 = o->f124 + o->f2BC;
    t0 = o->m2C0.x + d.x;
    t1 = o->m2C0.y + d.y;
    t2 = o->m2C0.z + d.z;
    fn_8003C754(&d, &f);
    o->f40 = t0 + d.x;
    o->f44 = t1 + d.y;
    o->f48 = t2 + d.z;
    fn_80040D80(&h, &o->f40, &o->m2C0);
    o->f50 = *(u32*)(h + 0);
    o->f54 = *(u32*)(h + 4);
    o->f58 = 0;
    o->f5C = o->f128;
    o->f60 = o->f12C;
    fn_80040028(o, 0);
}
