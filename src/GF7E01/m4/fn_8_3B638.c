#include "types.h"

u8* fn_8_3B638(u8* self, u32 offset) {
    return *(u8**)(self + 8) + offset;
}
