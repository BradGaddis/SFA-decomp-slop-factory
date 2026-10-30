#include "types.h"

void fn_801DB168(u8* base, s32 index, u32 value) {
    *(u32*) (base + index * 0x44 + 0x1F2C) = value;
}
