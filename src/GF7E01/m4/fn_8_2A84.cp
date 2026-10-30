#include "types.h"

struct S {
    u8 pad[0x110];
    u32 bits[8];
};

extern "C" u8 fn_8_2A84(S* self, s8 i) {
    if (self->bits[i >> 5] & (1u << (i & 31))) return 1;
    return 0;
}
