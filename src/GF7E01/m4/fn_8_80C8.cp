#include "types.h"

struct Table {
    u8 pad0[0x34];
    u32 off34;  // 0x34
};

struct Outer {
    u8 pad0[0x8];
    u8 *base8;    // 0x8
    Table *tblC;  // 0xC
};

struct Arg {
    u8 pad0[0x20];
    u32 idx20;  // 0x20
};

struct Info {
    u32 a;  // 0x0
    s32 b;  // 0x4
    s32 c;  // 0x8
    s32 d;  // 0xC
    u32 e;  // 0x10
    u32 f;  // 0x14
    u32 g;  // 0x18
};

struct Entry {
    u8 pad0[4];
    s16 b;  // 0x4
    s16 c;  // 0x6
    s8 d;   // 0x8
};

struct Self {
    Outer *p0;  // 0x0
    u8 pad[0xC];
    void (*cb)(Outer *, Info *);  // 0x10
};

extern "C" void fn_8_80C8(Self *self, Arg *arg, u32 c, u32 d) {
    if (self->cb != 0) {
        Outer *o = self->p0;
        u32 idx = arg->idx20;
        Entry *e = (Entry *)(o->base8 + o->tblC->off34 + idx * 0xC);
        Info info;
        info.a = idx;
        info.b = e->b;
        info.c = e->c;
        info.d = e->d;
        info.e = d;
        info.f = d + 0x10;
        info.g = c;
        self->cb(o, &info);
    }
}
