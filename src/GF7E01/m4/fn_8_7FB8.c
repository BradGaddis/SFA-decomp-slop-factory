#include "types.h"

typedef struct Obj Obj;
struct Obj {
    void *f0;
    u8 pad[0x1C];
    void (*f20)(void *, void *, void *, u32, u32, u32, u32);
};

typedef struct {
    u8 pad[0x94];
    u32 f94;
} Obj2;

void fn_8_7FB8(Obj *o, u32 p1, Obj2 *p2, u32 p3, u32 p4, u32 p5, u32 p6) {
    struct {
        u32 a;
        u32 b;
        u32 c;
        u32 d;
        u32 e;
        u32 f;
    } s;

    if (o->f20 == 0) {
        return;
    }
    s.c = (p2 == 0) ? 0xFFFFFFFF : p2->f94;
    s.a = p3;
    s.b = p4;
    s.d = p6;
    s.e = p6 + 0x10;
    s.f = p5;
    o->f20(o->f0, &s, p2, p3, p4, p5, p6);
}
