#include "types.h"
struct S { u8 pad[0x24]; u32 f24; u32* f28; };
extern "C" void fn_8_4E02C(void*);
extern "C" void fn_8_4688C(S* self) {
    u32* end = self->f28 + self->f24;
    u32* p = self->f28;
    while (p != end) { void* o = (void*)*p; if (o != 0) fn_8_4E02C(o); p++; }
}