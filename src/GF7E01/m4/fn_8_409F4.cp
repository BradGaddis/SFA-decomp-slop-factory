#include "types.h"

struct A { u32 a0, a1; };
struct E : A {
    virtual void v00(int);
    virtual void v01(int);
    u8 pad[0x24];
};
struct S { u8 pad[4]; u32 f4; E* f8; };

extern "C" void fn_8_409F4(S* self) {
    E* begin = self->f8;
    E* p = begin + self->f4;
    while (p > begin) {
        --p;
        p->v00(-1);
    }
    self->f4 = 0;
}
