#include "types.h"

extern "C" {
extern const f32 lbl_8038946C;
}

class CElem {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};

class COwner {
public:
    u8 _00[0x50];
    f32 f50;
    u8 _54[0x08];
    f32 f5c;
    u8 _60[0x14B];
    u8 b1ab;
    u8 _1ac[0x28];
    u16 n1d4;
    u8 n1d6;
    u8 _1d7;
    CElem *arr;
};

extern "C" void fn_800D56C4(COwner *o) {
    int i;

    o->f50 = lbl_8038946C;
    o->f5c = lbl_8038946C;
    o->b1ab = 0;
    for (i = 0; i < o->n1d6; i++) {
        CElem *e = (CElem *)((u8 *)o->arr + o->n1d4 * i);
        e->v6();
    }
}
