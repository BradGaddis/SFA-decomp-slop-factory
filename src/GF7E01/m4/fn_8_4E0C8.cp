#include "types.h"

struct Res {
    u32 f0;        /* 0x0 */
    u32 f4;        /* 0x4 */
    u8 pad[0xF4];  /* 0x8 */
    u32 fFC;       /* 0xFC */
    u32 f100;      /* 0x100 */
    u32 f104;      /* 0x104 */
    u32 f108;      /* 0x108 */
    u32 f10C;      /* 0x10C */
};

class Base {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual Res *v05(void *, void *, void *, int, int);
};

struct Obj {
    u32 f0;        /* 0x0 */
    u32 f4;        /* 0x4 */
    u8 pad[0x8];
    Base *unk10;   /* 0x10 */
    u8 pad14[0xC];
    void *unk20;   /* 0x20 */
    void *unk24;   /* 0x24 */
    u8 pad28[0xD4];
    u32 fFC;
    u32 f100;
    u32 f104;
    u32 f108;
    u32 f10C;
};

extern "C" Res *fn_8_4E0C8(Obj *o, void *p) {
    Res *r = o->unk10->v05(p, o->unk20, o->unk24, -1, 1);
    u32 t = o->f4;
    r->f0 = o->f0;
    r->f4 = t;
    r->fFC = o->fFC;
    r->f100 = o->f100;
    r->f104 = o->f104;
    r->f108 = o->f108;
    r->f10C = o->f10C;
    return r;
}
