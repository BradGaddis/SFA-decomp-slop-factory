#include "types.h"

struct S;

typedef void (S::*PMF)();

struct S {
    u8 pad[0xC];
    PMF pmf;
};

extern "C" void fn_8_3374(S* self, S* obj) {
    (obj->*self->pmf)();
}
