#include "types.h"

#define AT_ADDRESS(addr) : (addr)

typedef s16 __OSInterrupt;
typedef s32 __OSException;
typedef void (*__OSInterruptHandler)(__OSInterrupt interrupt, void* context);
typedef u32 OSInterruptMask;

volatile u32 __PIRegs[12] AT_ADDRESS(0xCC003000);
volatile u16 __MEMRegs[64] AT_ADDRESS(0xCC004000);
volatile u16 __DSPRegs[] AT_ADDRESS(0xCC005000);
volatile u32 __EXIRegs[0x40] AT_ADDRESS(0xCC006800);
volatile u32 __AIRegs[8] AT_ADDRESS(0xCC006C00);

#define OS_BASE_CACHED 0x80000000

extern __OSInterruptHandler* InterruptHandlerTable_803864F0;
extern volatile s64 __OSLastInterruptTime;
extern volatile __OSInterrupt __OSLastInterrupt;
extern volatile u32 __OSLastInterruptSrr0;
extern u32 lbl_80263D28[];

extern void OSLoadContext(void* context);
extern s64 OSGetTime(void);
extern s32 OSDisableScheduler(void);
extern s32 OSEnableScheduler(void);
extern void __OSReschedule(void);
extern s32 __cntlzw(u32);

#define __OS_INTERRUPT_MEM_ADDRESS 4

#define OS_INTERRUPTMASK(interrupt) (0x80000000u >> (interrupt))
#define OS_INTERRUPTMASK_MEM_0 OS_INTERRUPTMASK(0)
#define OS_INTERRUPTMASK_MEM_1 OS_INTERRUPTMASK(1)
#define OS_INTERRUPTMASK_MEM_2 OS_INTERRUPTMASK(2)
#define OS_INTERRUPTMASK_MEM_3 OS_INTERRUPTMASK(3)
#define OS_INTERRUPTMASK_MEM_ADDRESS OS_INTERRUPTMASK(4)
#define OS_INTERRUPTMASK_DSP_AI OS_INTERRUPTMASK(5)
#define OS_INTERRUPTMASK_DSP_ARAM OS_INTERRUPTMASK(6)
#define OS_INTERRUPTMASK_DSP_DSP OS_INTERRUPTMASK(7)
#define OS_INTERRUPTMASK_AI_AI OS_INTERRUPTMASK(8)
#define OS_INTERRUPTMASK_EXI_0_EXI OS_INTERRUPTMASK(9)
#define OS_INTERRUPTMASK_EXI_0_TC OS_INTERRUPTMASK(10)
#define OS_INTERRUPTMASK_EXI_0_EXT OS_INTERRUPTMASK(11)
#define OS_INTERRUPTMASK_EXI_1_EXI OS_INTERRUPTMASK(12)
#define OS_INTERRUPTMASK_EXI_1_TC OS_INTERRUPTMASK(13)
#define OS_INTERRUPTMASK_EXI_1_EXT OS_INTERRUPTMASK(14)
#define OS_INTERRUPTMASK_EXI_2_EXI OS_INTERRUPTMASK(15)
#define OS_INTERRUPTMASK_EXI_2_TC OS_INTERRUPTMASK(16)
#define OS_INTERRUPTMASK_PI_CP OS_INTERRUPTMASK(17)
#define OS_INTERRUPTMASK_PI_PE_TOKEN OS_INTERRUPTMASK(18)
#define OS_INTERRUPTMASK_PI_PE_FINISH OS_INTERRUPTMASK(19)
#define OS_INTERRUPTMASK_PI_SI OS_INTERRUPTMASK(20)
#define OS_INTERRUPTMASK_PI_DI OS_INTERRUPTMASK(21)
#define OS_INTERRUPTMASK_PI_RSW OS_INTERRUPTMASK(22)
#define OS_INTERRUPTMASK_PI_ERROR OS_INTERRUPTMASK(23)
#define OS_INTERRUPTMASK_PI_VI OS_INTERRUPTMASK(24)
#define OS_INTERRUPTMASK_PI_DEBUG OS_INTERRUPTMASK(25)
#define OS_INTERRUPTMASK_PI_HSP OS_INTERRUPTMASK(26)

static inline void* OSPhysicalToCached(u32 paddr) {
    return (void*)(OS_BASE_CACHED + paddr);
}

void __OSDispatchInterrupt(__OSException exception, void* context) {
    u32 intsr;
    u32 reg;
    OSInterruptMask cause;
    OSInterruptMask unmasked;
    OSInterruptMask* prio;
    __OSInterruptHandler handler;
    __OSInterrupt interrupt;
    u32 framePad[2];

    intsr = __PIRegs[0];
    intsr &= ~0x00010000;

    if (intsr == 0 || (intsr & __PIRegs[1]) == 0) {
        OSLoadContext(context);
    }

    cause = 0;

    if (intsr & 0x00000080) {
        reg = __MEMRegs[15];
        if (reg & 0x1)
            cause |= OS_INTERRUPTMASK_MEM_0;
        if (reg & 0x2)
            cause |= OS_INTERRUPTMASK_MEM_1;
        if (reg & 0x4)
            cause |= OS_INTERRUPTMASK_MEM_2;
        if (reg & 0x8)
            cause |= OS_INTERRUPTMASK_MEM_3;
        if (reg & 0x10)
            cause |= OS_INTERRUPTMASK_MEM_ADDRESS;
    }

    if (intsr & 0x00000040) {
        reg = __DSPRegs[5];
        if (reg & 0x8)
            cause |= OS_INTERRUPTMASK_DSP_AI;
        if (reg & 0x20)
            cause |= OS_INTERRUPTMASK_DSP_ARAM;
        if (reg & 0x80)
            cause |= OS_INTERRUPTMASK_DSP_DSP;
    }

    if (intsr & 0x00000020) {
        reg = __AIRegs[0];
        if (reg & 0x8)
            cause |= OS_INTERRUPTMASK_AI_AI;
    }

    if (intsr & 0x00000010) {
        reg = __EXIRegs[0];
        if (reg & 0x2)
            cause |= OS_INTERRUPTMASK_EXI_0_EXI;
        if (reg & 0x8)
            cause |= OS_INTERRUPTMASK_EXI_0_TC;
        if (reg & 0x800)
            cause |= OS_INTERRUPTMASK_EXI_0_EXT;
        reg = __EXIRegs[5];
        if (reg & 0x2)
            cause |= OS_INTERRUPTMASK_EXI_1_EXI;
        if (reg & 0x8)
            cause |= OS_INTERRUPTMASK_EXI_1_TC;
        if (reg & 0x800)
            cause |= OS_INTERRUPTMASK_EXI_1_EXT;
        reg = __EXIRegs[10];
        if (reg & 0x2)
            cause |= OS_INTERRUPTMASK_EXI_2_EXI;
        if (reg & 0x8)
            cause |= OS_INTERRUPTMASK_EXI_2_TC;
    }

    if (intsr & 0x00002000)
        cause |= OS_INTERRUPTMASK_PI_HSP;
    if (intsr & 0x00001000)
        cause |= OS_INTERRUPTMASK_PI_DEBUG;
    if (intsr & 0x00000400)
        cause |= OS_INTERRUPTMASK_PI_PE_FINISH;
    if (intsr & 0x00000200)
        cause |= OS_INTERRUPTMASK_PI_PE_TOKEN;
    if (intsr & 0x00000100)
        cause |= OS_INTERRUPTMASK_PI_VI;
    if (intsr & 0x00000008)
        cause |= OS_INTERRUPTMASK_PI_SI;
    if (intsr & 0x00000004)
        cause |= OS_INTERRUPTMASK_PI_DI;
    if (intsr & 0x00000002)
        cause |= OS_INTERRUPTMASK_PI_RSW;
    if (intsr & 0x00000800)
        cause |= OS_INTERRUPTMASK_PI_CP;
    if (intsr & 0x00000001)
        cause |= OS_INTERRUPTMASK_PI_ERROR;

    unmasked = cause & ~(*(OSInterruptMask*)OSPhysicalToCached(0x00C4) |
                         *(OSInterruptMask*)OSPhysicalToCached(0x00C8));
    if (unmasked) {
        for (prio = lbl_80263D28;; ++prio) {
            if (unmasked & *prio) {
                interrupt = (__OSInterrupt)__cntlzw(unmasked & *prio);
                break;
            }
        }

        if ((handler = InterruptHandlerTable_803864F0[interrupt]) != 0) {
            if (__OS_INTERRUPT_MEM_ADDRESS < interrupt) {
                __OSLastInterrupt = interrupt;
                __OSLastInterruptTime = OSGetTime();
                __OSLastInterruptSrr0 = ((u32*)context)[0x198 / 4];
            }
            OSDisableScheduler();
            handler(interrupt, context);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }
    }

    OSLoadContext(context);
}
