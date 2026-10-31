#include "types.h"

volatile u16 __DSPRegs[] : 0xCC005000;

u32 fn_8014DCD8(void) {
    return (__DSPRegs[2] << 16) | __DSPRegs[3];
}
