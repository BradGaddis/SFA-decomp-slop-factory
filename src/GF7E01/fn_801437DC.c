#include <dolphin/ai.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"


void fn_801437DC(void) {
    __DSPRegs[27] = __DSPRegs[27] | 0x8000;
}
