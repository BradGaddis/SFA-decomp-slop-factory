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
extern void fn_80013454(void* cArr[1], void* s, void* m);
extern void fn_80040BC0(void* p, u32 v);
extern void fn_8004059C(void* p, u32 v);
extern void fn_8001295C(void* cArr[1], void* s, u32 n);
extern void fn_80012900(void* cArr[1], void* s, u32 n);
extern void fn_800131C4(void* cArr[1], void* a, void* b);
extern void fn_80040898(void* a, void* b, void* cArr[0], void* cArr[1]);
extern void fn_8003C754(void* a, void* b);

extern u8 lbl_8022696C[];
extern const f64 lbl_80387600;
extern const f32 lbl_80387608;
extern const f32 lbl_8038760C;

void fn_80041BC    Vec3 cArr[4];rr[0];
    Vec3 cArr[1];
    Vec3 cArr[2];
    Vec3 cArr[3];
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

    if (fn_80040EE0(o) == 0) {
        return;
    }
    p = o->f80;
    s = (s16)(*(s16*)(p + 0x158) + *(s16*)(p + 0x1EA));
    fn_80013454(&cArr[0], lbl_8022696C, (void*)(*(u32*)(p + 0x32C) + 0x858));
    fn_80013454(&cArr[0], &cArr[0], p + 0x2A4);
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
    if (o->f74 != 0) {
        o->m2B8.x = cArr[0].x;
        o->m2B8.y = cArr[0].y;
        o->m2B8.z = cArr[0].z;
        o->f74 = 0;
    }
    fn_80040BC0(&o->m110, 0);
    fn_8004059C(o->m17C, 0);
    fn_8001295C(&a, &g, 4);
    fn_80012900(&b, &g, 4);
    fn_800131C4(&cArr[1], &o->m2B8, &b);
    fn_800131C4(&cArr[2], &cArr[0], &b);
    fn_80040898(&cArr[2], &cArr[1], &cArr[2], o->m17C);
    fn_800131C4(&o->m2B8, &cArr[2], &a);
    fn_800131C4(&cArr[3], &o->m110, &a);
    h.f00 = g.f02 + o->f11C;
    h.f04 = (s16)n1 + o->f120;
    h.f08 = o->f124;
  q1 = o->m2B8.y + cArr[3].y;
     q0 = o->m2B8.x + cArr[3].x;
    t0 = o->m2B8.z + cArr[3].z;
    fn_8003C754(&cArr[3], &h);
    o->f40 = q0 + cArr[3].x;
    o->f44 = q1 + cArr[3].y;
    o->f48 = t0 + cArr[3].z;
    o->f50 = -h.f04;
    o->f54 = h.f00;
    o->f58 = s;
    o->f5C = o->f128;
    o->f60 = (*o).f12C;
}
