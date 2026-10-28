#include "types.h"

volatile u16 __DSPRegs[] : 0xCC005000;

void fn_801437DC(void) {
    __DSPRegs[0x1B] |= 0x8000;
}
