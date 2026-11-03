#include "types.h"
#define AT_ADDRESS(addr) : (addr)
volatile unsigned int __DIRegs[] AT_ADDRESS(0XCC006000);


extern s32 ResetRequired_80386630;
extern s32 ResumeFromHere_80386620;

void DVDReset(u32 arg0) {
    DVDLowReset(arg0);
    __DIRegs[0x0] = 0x2A;
    __DIRegs[0x1] = (s32) __DIRegs[0x1];
    ResetRequired_80386630 = 0;
    ResumeFromHere_80386620 = 0;
}