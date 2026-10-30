#include "types.h"

struct Rec {
    u32 a;
    u32 off;
};

struct Sub {
    u8 *base;       /* 0x0 */
    u8 pad[0x1C];   /* 0x4 */
    Rec *recs;      /* 0x20 */
    u8 pad2[0x2C];  /* 0x24 */
    u32 *tbl;       /* 0x50 */
};

class Base {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05(void *, void *, void *, int, int);
};

struct Obj {
    u8 pad0[0x10];
    Base *unk10;    /* 0x10 */
    u8 pad14[0xC];
    Sub *unk20;     /* 0x20 */
};

extern "C" void fn_8_4E060(Obj *o, u32 i) {
    Sub *s = o->unk20;
    u32 idx = s->tbl[i];
    o->unk10->v05(o, s, s->base + ((u32 *)s->recs)[idx * 2 + 1], -1, 1);

}
