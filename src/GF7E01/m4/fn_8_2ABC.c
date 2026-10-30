#include "types.h"

void fn_8_2ABC(u8* self, s32 id, u8* other) {
    *(s32*)(self + 0xF0) = id;
    if (*(s32*)(self + 0xF0) == -1) {
        return;
    }
    *(u8**)(self + 0x100) = other;
    *(u32*)(self + 0x104) = *(u32*)(other + 0xA0);
}
