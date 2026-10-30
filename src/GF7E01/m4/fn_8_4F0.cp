#include "types.h"

struct Iface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(s32);
};

struct S {
    u8 pad[0xC];
    Iface* iface;
    u32 f10;
    u8* cur;
};

extern "C" void fn_8_4F0(S* self) {
    s8 v = *self->cur;
    self->cur = self->cur + 1;
    self->iface->v13(v);
}
