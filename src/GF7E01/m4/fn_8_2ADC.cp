#include "types.h"

struct Iface {
    u32 type;
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};

struct S {
    u8 pad[0xE0];
    Iface* iface;
};

extern "C" void fn_8_2ADC(S* self) {
    if (self->iface != 0) {
        self->iface->v6();
    }
}
