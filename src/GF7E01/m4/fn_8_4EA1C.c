#include "types.h"

void fn_8_4EA1C(u8* self, u32 index, u32 value) {
    *(u32*)(self + index * 4 + 0xFC) = value;
}
