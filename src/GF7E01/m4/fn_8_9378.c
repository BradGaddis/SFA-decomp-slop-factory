#include "types.h"

u8* fn_8_9378(u8* self, u32 index) {
    return *(u8**)(self + 0x20) + index * 0x38;
}
