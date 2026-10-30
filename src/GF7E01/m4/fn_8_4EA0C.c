#include "types.h"

u32 fn_8_4EA0C(u8* self, u32 index) {
    return *(u32*)(self + index * 4 + 0xFC);
}
