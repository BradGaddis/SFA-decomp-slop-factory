#include "types.h"

void fn_8_26A4(u8* self, u32 flags);

void fn_8_50358(u8* self, u32 flags) {
    fn_8_26A4(self, (flags & 0xFF) | 0x1000);
}
