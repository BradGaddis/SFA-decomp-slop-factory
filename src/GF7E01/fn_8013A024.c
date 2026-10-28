#include "types.h"

volatile u32 __SIRegs[0x100] : 0xCC006400;
void fn_8013A024(s32 idx, u32 val) { __SIRegs[idx * 3] = val; }
