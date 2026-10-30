#include "types.h"

struct S { u8 pad[0x24]; u32 n; void** p; };

extern "C" void fn_8_4FF70(void*, void*);

extern "C" void fn_8_468EC(S* self, void* arg) {
    void** end = self->p + self->n;
    for (void** i = self->p; i != end; i++) {
        if (*i) fn_8_4FF70(*i, arg);
    }
}
