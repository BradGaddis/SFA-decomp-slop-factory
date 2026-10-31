#include "types.h"

#define AT_ADDRESS(addr) : (addr)

volatile u16 __DSPRegs[] AT_ADDRESS(0xCC005000);

void fn_8014DCF0(u32 value) {
    __DSPRegs[0] = value >> 16;
    __DSPRegs[1] = value;
}
