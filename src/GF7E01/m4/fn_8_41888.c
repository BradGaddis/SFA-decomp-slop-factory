#include "types.h"

void* memset(void* dest, int value, u32 size);

void fn_8_41888(u8* self) {
    memset(*(void**)(self + 0x10), 0, *(u32*)(self + 0xC));
    *(u32*)(self + 0x24) = 0;
}
