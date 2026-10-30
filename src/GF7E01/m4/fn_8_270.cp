#include "types.h"

struct S {
    u8* f0;
    u8* f4;
    u8* f8;
    u8 pad[0x14 - 0xC];
    u8* cur;
    void* f18;
};

extern "C" void fn_8_2B18(void*, u32, void*, void*);

extern "C" void fn_8_270(S* self) {
    u8* p = self->cur;
    u32 v = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
    self->cur = p + 4;
    fn_8_2B18(self->f0, v, self->f18, self->f8);
}
