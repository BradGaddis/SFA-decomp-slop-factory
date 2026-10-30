#include "types.h"

struct S {
    u32 a;
    u32 b;
    u8 c;
    u8 pad[3];
    u32* p;
};

extern "C" void fn_8_42E60(S* __restrict self, u8* __restrict src) {
    self->a = 0;
    self->b = 0;
    self->c = *src;
    self->p = &self->b;
}
