#include "types.h"
#define AT_ADDRESS(addr) : (addr)
volatile unsigned int __AIRegs[] AT_ADDRESS(0XCC006C00);


u32 fn_80143AE8(u32 arg0) {
    __AIRegs[0x1] = (s32) ((__AIRegs[0x1] & 0xFFFF00FF & ~0xFF00) | ((arg0 << 8) & 0xFF00));
    return arg0;
}