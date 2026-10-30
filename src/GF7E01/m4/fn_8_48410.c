#include "types.h"

void fn_8_48410(u32* self, u8* source) {
    u32* ref;

    self[0] = *(u32*)(source + 0x104);
    self[1] = *(u32*)(source + 0x108);
    ref = (u32*)self[1];
    if (ref != 0) {
        *ref = *ref + 1;
    }
}
