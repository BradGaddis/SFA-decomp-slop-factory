#include "types.h"

void fn_8_1778(void);

void fn_8_261C(u8* self, u8* a, u8* b) {
    *(u8**)(self + 4) = b;
    *(u32*)(self + 8) = 0;
    fn_8_1778();
}
