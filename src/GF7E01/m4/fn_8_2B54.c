#include "types.h"

u32 fn_8_2B54(u8* self, u32 index) {
    return ((u32*)*(u32**)(self + 0x4C))[index];
}
