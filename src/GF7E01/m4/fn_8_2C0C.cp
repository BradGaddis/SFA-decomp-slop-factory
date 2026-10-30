#include "types.h"

struct Base { u32 f0; };
struct I : Base {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
};
struct S { u8 flag0; u8 pad[0xd3]; I* p; u8 pad2[8]; u32 fE0; u32 fE4; };

extern "C" void fn_8_51F58(void*, void*, void*);

extern "C" void fn_8_2C0C(S* self) {
    if (!self->flag0 && self->p) {
        self->p->v2();
        fn_8_51F58((void*)self->fE4, self->p, (void*)self->fE0);
        self->p->v6();
    }
}
