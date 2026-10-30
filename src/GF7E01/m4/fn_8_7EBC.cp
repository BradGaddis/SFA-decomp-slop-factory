#include "types.h"

struct C {
    u8 pad[0xC];
    u32* pC;
};

struct B {
    u8 pad[0x94];
    s32 w94;
};

struct S {
    void* f0;
    u8 pad[0x14];
    void (*f18)(void*, s32, s32, s32);
};

extern "C" void fn_8_7EBC(S* self, s32 a, B* b, C* c) {
    void (*h)(void*, s32, s32, s32) = self->f18;
    if (h == 0) {
        return;
    }
    h(self->f0, a, !b ? -1 : b->w94, !c ? -1 : (s32)c->pC[0]);
}
