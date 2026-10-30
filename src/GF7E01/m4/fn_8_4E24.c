#include "types.h"

s32 fn_8_4E24(u8* self) {
    return (*(s32*)(self + 0x14) - *(s32*)(self + 0x10)) / 12;
}
