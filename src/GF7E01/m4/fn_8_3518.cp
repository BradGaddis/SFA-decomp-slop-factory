#include "types.h"

struct S;

typedef void (S::*PMF)(void*);

struct S {
    u8 pad[0xC];
    u32 f0C;
    PMF pmf;
};

extern "C" void fn_8_3518(S* self, S* obj) {
    (obj->*self->pmf)(&self->f0C);
}
