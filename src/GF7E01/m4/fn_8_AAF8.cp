#include "types.h"

struct A {
    u32 a;
    u32 b;
    u8 c;
    u8 pad[3];
};

struct B {
    u32 a;
    u32 b;
    u32* p;
};

extern "C" void fn_8_AAF8(A* __restrict self, u8* __restrict src) {
    self->a = 0;
    self->b = 0;
    self->c = *src;
    ((B*)self)->p = (u32*)((u8*)self + 4);
}
