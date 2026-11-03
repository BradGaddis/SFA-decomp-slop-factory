#include "types.h"
#define AT_ADDRESS(addr) : (addr)
volatile unsigned int __AIRegs[] AT_ADDRESS(0XCC006C00);


u32 fn_80143ABC(u32 arg0) {
    __AIRegs[0x1] = (s32) ((__AIRegs[0x1] & 0xFFFFFF00 & ~0xFF) | (arg0 & 0xFF));
    return arg0;
}