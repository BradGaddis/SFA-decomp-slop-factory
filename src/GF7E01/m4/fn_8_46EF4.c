#include "types.h"

void fn_8_44A20(u8* entry, u8* arg);
void fn_8_7634(u8* self, u32 arg);

void fn_8_46EF4(u8* self, u8* arg) {
    fn_8_44A20(*(u8**)(arg + 0x28) + 0x160, *(u8**)(arg + 0x34));
    fn_8_7634(self, 0);
}
