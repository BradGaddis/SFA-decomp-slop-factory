#include "types.h"

volatile u32 __SIRegs[] : 0xCC006400;

void fn_8013A038(void) {
    __SIRegs[14] = 0x80000000;
}
