#include "types.h"

struct S {
    u32* f0;
    u32* f4;
};

extern "C" void fn_801778A0(void*, s16);

extern "C" S* fn_8_3120(S* self, s16 a) {
    if (self != 0) {
        u32* end = self->f4;
        u32* p = self->f0;
        while (p != end) {
            p++;
        }
        if (a > 0) {
            fn_801778A0(self, a);
        }
    }
    return self;
}
