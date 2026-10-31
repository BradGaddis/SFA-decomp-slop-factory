#include "types.h"

volatile u16 __DSPRegs[16] : 0xCC005000;
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);

u32 ARGetDMAStatus(void) {
    s32 enabled = OSDisableInterrupts();
    u32 v = __DSPRegs[5] & 0x200;
    OSRestoreInterrupts(enabled);
    return v;
}
