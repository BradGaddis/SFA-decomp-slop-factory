#include <dolphin.h>
#include <dolphin/os.h>
#include "__os.h"


void ExternalInterruptHandler_80133608(register __OSException exception, register OSContext* context);
extern __OSInterruptHandler *InterruptHandlerTable_803864F0;
void __OSInterruptInit(void);
OSInterruptMask __OSMaskInterrupts(OSInterruptMask global);
OSInterruptMask __OSUnmaskInterrupts(OSInterruptMask global);

void __OSInterruptInit(void) {
    InterruptHandlerTable_803864F0 = (void*)OSPhysicalToCached(0x3040);

    memset(InterruptHandlerTable_803864F0, 0, __OS_INTERRUPT_MAX * sizeof(__OSInterruptHandler));

    *(OSInterruptMask*)OSPhysicalToCached(0x00C4) = 0;
    *(OSInterruptMask*)OSPhysicalToCached(0x00C8) = 0;

    __PIRegs[1] = 0xf0;

    __OSMaskInterrupts(OS_INTERRUPTMASK_MEM | OS_INTERRUPTMASK_DSP | OS_INTERRUPTMASK_AI |
                        OS_INTERRUPTMASK_EXI | OS_INTERRUPTMASK_PI);

    __OSSetExceptionHandler(4, ExternalInterruptHandler_80133608);
    #if DEBUG
        __PIRegs[0] = 1;
        __OSUnmaskInterrupts(0x100);
    #endif
}
