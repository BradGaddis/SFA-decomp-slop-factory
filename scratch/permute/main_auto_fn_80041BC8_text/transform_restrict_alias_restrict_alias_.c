#include "types.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 x, y, z; u8 pad[24]; } VecA;
typedef struct { f32 x, y, z; u8 pad[24]; } VecB;
typedef struct { s32 f00; s32 f04; f32 f08; } Pack;
typedef struct { s16 f00; s16 f02; s16 f04; } Shorts;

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
    u8 pad84[0x4];
    u8* f88;
    u8 pad8C[0x84];
    Vec3 m110;
    u32 f11C;
    u32 f120;
    f32 f124;
    f32 f128;
    f32 f12C;
    u8 pad130[0x4C];
    u8 m17C[0x13C];
    Vec3 m2B8;
} Obj;

extern u32 fn_80040EE0(Obj* o);
extern void fn_80013454(void* d, void* s, void* m);
extern void fn_80040BC0(void* p, u32 v);
extern void fn_8004059C(void* p, u32 v);
extern void fn_8001295C(void* d, void* s, u32 n);
extern void fn_80012900(void* d, void* s, u32 n);
extern void fn_800131C4(void* d, void* a, void* b);
extern void fn_80040898(void* a, void* b, void* c, void* d);
extern void fn_8003C754(void* a, void* b);

extern u8 lbl_8022696C[];
extern const f64 lbl_80387600;
extern const f32 lbl_80387608;
extern const f32 lbl_8038760C;

void fn_80041BC8(Obj* __restrict o) {
    Obj *self = o;
    VecA a;
    VecB b;
    Vec3 c;
    Vec3 d;
    Vec3 e;
    Vec3 f;
    Pack h;
    Shorts g;
    u8* p;
    f32 t0;
    f32 t1;
    f32 t2;
    f32 t3;
    f32 q0;
    f32 q1;
    s32 n0;
    s32 n1;
    s16 s;

    if (fn_80040EE0(self) == 0) {
        return;
    }
    p = self->f80;
    s = (s16)(*(s16*)(p + 0x158) + *(s16*)(p + 0x1EA));
    fn_80013454(&c, lbl_8022696C, (void*)(*(u32*)(p + 0x32C) + 0x858));
    fn_80013454(&c, &c, p + 0x2A4);
    t0 = (f32)*(s16*)(p + 0x1E8);
    t1 = (f32)*(s16*)(p + 0x156);
    t0 = lbl_8038760C * t0 + t1;
    t2 = (f32)*(s16*)(p + 0x1E6);
    t3 = (f32)*(s16*)(p + 0x154);
    t2 = lbl_80387608 * t2 + t3;
    n0 = (s32)t0;
    n1 = (s32)t2;
    g.f00 = 0;
    g.f02 = (s16)(n0 + 0x8000);
    g.f04 = 0;
    if (self->f74 != 0) {
        self->m2B8.x = c.x;
        self->m2B8.y = c.y;
        self->m2B8.z = c.z;
        self->f74 = 0;
    }
    fn_80040BC0(&self->m110, 0);
    fn_8004059C(self->m17C, 0);
    fn_8001295C(&a, &g, 4);
    fn_80012900(&b, &g, 4);
    fn_800131C4(&d, &self->m2B8, &b);
    fn_800131C4(&e, &c, &b);
    fn_80040898(&e, &d, &e, self->m17C);
    fn_800131C4(&self->m2B8, &e, &a);
    fn_800131C4(&f, &self->m110, &a);
    h.f00 = g.f02 + self->f11C;
    h.f04 = (s16)n1 + self->f120;
    h.f08 = self->f124;
  q1 = self->m2B8.y + f.y;
     q0 = self->m2B8.x + f.x;
    t0 = self->m2B8.z + f.z;
    fn_8003C754(&f, &h);
    self->f40 = q0 + f.x;
    self->f44 = q1 + f.y;
    self->f48 = t0 + f.z;
    self->f50 = -h.f04;
    self->f54 = h.f00;
    self->f58 = s;
    self->f5C = self->f128;
    self->f60 = (*self).f12C;
}
