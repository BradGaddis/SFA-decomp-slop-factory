#include "types.h"
struct S { u8 pad[0x134]; u32 f134; u8* f138; };
extern "C" void fn_8_4131C(void*, void*, void*, void*);
extern "C" void fn_8_25694(S* self, s32 idx) {
    u8* end = (u8*)self + 0x138;
    u32 out;
    fn_8_4131C(&out, (u8*)self + 0x134, &end, (u8*)self + 0x114 + idx * 8);
}
