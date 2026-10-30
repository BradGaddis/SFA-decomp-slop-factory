#include "types.h"

struct S { u32 f0; u32 f4; u8* f8; };

extern "C" void fn_8_4B95C(void*, void*, u32, void*);
extern "C" void fn_8_4A140(void*, void*, void*);

extern "C" void fn_8_3CB5C(S* self, u32 n, void* p) {
    u32 cap = self->f4;
    if (n > cap)
        fn_8_4B95C(self, self->f8 + cap, n - cap, p);
    else if (n < cap)
        fn_8_4A140(self, self->f8 + n, self->f8 + cap);
}
