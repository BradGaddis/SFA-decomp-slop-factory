#include "types.h"

struct Mat {
    u8 pad0[8];
    f32 a8;   // 0x8
    f32 aC;   // 0xC
    f32 a10;  // 0x10
    f32 a14;  // 0x14
    f32 a18;  // 0x18
    f32 a1C;  // 0x1C
};

struct Vec {
    f32 b0;   // 0x0
    f32 b4;   // 0x4
    f32 b8;   // 0x8
    f32 bC;   // 0xC
    f32 b10;  // 0x10
    f32 b14;  // 0x14
};

struct Out {
    f32 m0;  // 0x0
    f32 m1;  // 0x4
    f32 m2;  // 0x8
    f32 m3;  // 0xC
    f32 m4;  // 0x10
    f32 m5;  // 0x14
};

struct Iface {
    u32 d0;  // 0x0
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void fn(Mat *, Out *);  // slot 0x18
};

struct Self {
    u8 pad0[0xF4];
    Iface *f4;  // 0xF4
};

extern "C" void fn_8_513BC(Self *self, Mat *a, Vec *b) {
    Out r;
    f32 p0 = b->b4 * a->a1C;
    f32 p1 = b->b4 * a->a10;
    f32 p2 = b->bC * a->a1C;
    f32 p3 = b->b4 * a->a14;
    f32 p4 = b->bC * a->a10;
    f32 p5 = b->bC * a->a14;
    r.m0 = b->b0 * a->a8 + p1;
    r.m1 = b->b0 * a->aC + p3;
    r.m2 = b->b8 * a->a8 + p4;
    r.m3 = b->b8 * a->aC + p5;
    r.m4 = b->b10 + (b->b0 * a->a18 + p0);
    r.m5 = b->b14 + (b->b8 * a->a18 + p2);
    self->f4->fn(a, &r);
}
