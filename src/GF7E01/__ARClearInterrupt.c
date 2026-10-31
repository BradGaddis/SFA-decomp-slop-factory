#include "types.h"

volatile u16 __DSPRegs[] : 0xCC005000;

void __ARClearInterrupt(void) {
    u16 tmp = __DSPRegs[5];

    __DSPRegs[5] = (tmp & ~0x88) | 0x20;
}
