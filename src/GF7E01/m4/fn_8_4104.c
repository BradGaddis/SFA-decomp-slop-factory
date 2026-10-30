#include "types.h"

u8* fn_8_2BD4(u8* self);

u32 fn_8_4104(u8* self) {
    u8* entry;

    entry = fn_8_2BD4(self);
    if (entry == 0) {
        return 0;
    }
    return *(u8*)(entry + 0x99) == 1;
}
