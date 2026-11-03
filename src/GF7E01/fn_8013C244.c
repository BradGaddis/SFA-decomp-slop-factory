#include "types.h"
#define AT_ADDRESS(addr) : (addr)
volatile unsigned int __DIRegs[] AT_ADDRESS(0XCC006000);


extern s32 Callback_80386598;
extern s32 WaitingCoverClose_803865AC;

s32 fn_8013C244(void) {
    s32 temp_r3;

    __DIRegs[0x1] = 0;
    temp_r3 = Callback_80386598;
    WaitingCoverClose_803865AC = 0;
    Callback_80386598 = 0;
    return temp_r3;
}