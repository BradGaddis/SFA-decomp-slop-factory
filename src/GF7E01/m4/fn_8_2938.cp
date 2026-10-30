#include "types.h"

struct S {
    u8 pad[0x99];
    u8 b99;
    u8 b9a;
    u8 pad2;
    u32 w9c;
};

extern "C" void fn_8_2938(S* __restrict self, u32* __restrict p) {
    self->b9a = 1;
    self->w9c = *p;
    self->b99 = 0;
}
