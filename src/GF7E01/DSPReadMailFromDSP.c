#include "types.h"

volatile u16 __DSPRegs[] : 0xCC005000;

u32 DSPReadMailFromDSP(void) {
    return (__DSPRegs[2] << 16) | __DSPRegs[3];
}
