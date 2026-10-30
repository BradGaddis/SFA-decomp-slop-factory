#include "types.h"

void fn_8_1778(void);

void fn_8_25F0(u8* self, u8* a, u8* b) {
    *(u32*)(self + 4) = *(u32*)(b + 0x24);
    *(u8**)(self + 8) = b;
    fn_8_1778();
}
