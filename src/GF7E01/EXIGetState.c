#include "types.h"

extern u8 Ecb_802DE2F0[];

u32 EXIGetState(u32 index) {
    return *(u32*) (Ecb_802DE2F0 + index * 0x40 + 0xC);
}
