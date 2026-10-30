#include "types.h"

struct H {
    u32 x;
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
};

struct S {
    u8 pad[0xE0];
    H* p;
};

extern "C" void fn_8_2B18(S* self) {
    if (self->p) self->p->v05();
}
