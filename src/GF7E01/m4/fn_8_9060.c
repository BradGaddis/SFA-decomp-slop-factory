#include "types.h"

void fn_8_9060(u8* self) {
    u8* node = self + 4;

    *(u32*)(self + 0) = 0;
    *(u8**)(node + 4) = node;
    *(u8**)node = node;
}
