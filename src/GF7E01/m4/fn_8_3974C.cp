#include "types.h"

struct S {
    u8 pad[0x24];
    u32 f24;
    u32* f28;
};

extern "C" void fn_8_3B7DC(void*, u32*, s32, s32*);

extern "C" void fn_8_3974C(S* self, s32 x) {
    s32 tmp = x;
    fn_8_3B7DC((u8*)self + 0x20, self->f28 + self->f24, 1, &tmp);
}
