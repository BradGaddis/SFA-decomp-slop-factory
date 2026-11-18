#pragma ppc_unroll_factor_limit 1
#include <stdio.h>
#include <dolphin.h>
#pragma ppc_unroll_factor_limit 1
#include <dolphin/os.h>

#include "__os.h"

extern OSErrorHandler __OSErrorTable[17];
extern char lbl_80262EE8[];

#define STRS(n) (strs + (n))

extern char lbl_803857A4;
#define NL (&lbl_803857A4)

void __OSUnhandledException(__OSException exception, OSContext* context, u32 dsisr, u32 dar) {
OSTime now;
u32 fpscr;
u32 msr;
OSErrorHandler *tbl = __OSErrorTable;
char *strs = lbl_80262EE8;


    now = OSGetTime();

    if (!(context->srr1 & MSR_RI)) {
        OSReport(STRS(0x5C), exception);
    } else {
        if (exception == __OS_EXCEPTION_PROGRAM && (context->srr1 & (0x80000000 >> 11)) &&
            tbl[__OS_EXCEPTION_FLOATING_POINT_EXCEPTION] != 0)
        {
            exception = __OS_EXCEPTION_FLOATING_POINT_EXCEPTION;

            msr = PPCMfmsr();
            PPCMtmsr(msr | 0x2000);

            if (__gUnkThread1) {
                OSSaveFPUContext((OSContext*) __gUnkThread1);
            }

            fpscr = PPCMffpscr();
            fpscr &= ~(FPSCR_VXVC | FPSCR_VXIMZ | FPSCR_VXZDZ | FPSCR_VXIDI | FPSCR_VXISI |
                       FPSCR_VXSNAN | FPSCR_VXSOFT | FPSCR_VXSQRT | FPSCR_VXCVI | FPSCR_XX |
                       FPSCR_ZX | FPSCR_UX | FPSCR_OX | FPSCR_FX | FPSCR_FI);
            PPCMtfpscr(fpscr);

            PPCMtmsr(msr);

            if (__gUnkThread1 == (void*) context) {
                OSDisableScheduler();
                tbl[exception](exception, context, dsisr, dar);
                context->srr1 &= ~0x2000;
                __gUnkThread1 = NULL;

                context->fpscr &= ~(FPSCR_VXVC | FPSCR_VXIMZ | FPSCR_VXZDZ | FPSCR_VXIDI | FPSCR_VXISI |
                       FPSCR_VXSNAN | FPSCR_VXSOFT | FPSCR_VXSQRT | FPSCR_VXCVI | FPSCR_XX |
                       FPSCR_ZX | FPSCR_UX | FPSCR_OX | FPSCR_FX | FPSCR_FI);
                OSEnableScheduler();
                __OSReschedule();
            } else {
                context->srr1 &= ~0x2000;
                __gUnkThread1 = NULL;
            }

            OSLoadContext(context);
        }

        if (tbl[exception]) {
            OSDisableScheduler();
            tbl[exception](exception, context, dsisr, dar);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }
        if (exception == __OS_EXCEPTION_DECREMENTER) {
            OSLoadContext(context);
        }
        OSReport(STRS(0x7C), exception);
    }
    OSReport(NL);
    OSDumpContext(context);
    OSReport(STRS(0x94), dsisr, dar);
    OSReport(STRS(0xC8), now);

    switch (exception) {
    case __OS_EXCEPTION_DSI:
        OSReport(STRS(0xD8), context->srr0, dar);
        break;
    case __OS_EXCEPTION_ISI:
        OSReport(STRS(0x138), context->srr0);
        break;
    case __OS_EXCEPTION_ALIGNMENT:
        OSReport(STRS(0x184), context->srr0, dar);
        break;
    case __OS_EXCEPTION_PROGRAM:
        OSReport(STRS(0x1E8), context->srr0, dar);
        break;
    case __OS_EXCEPTION_MEMORY_PROTECTION:
        OSReport(NL);
        OSReport(STRS(0x248), __DSPRegs[DSP_DMA_START_HI], __DSPRegs[DSP_DMA_START_LO]);
        OSReport(STRS(0x268), __DSPRegs[DSP_ARAM_DMA_MM_HI], __DSPRegs[DSP_ARAM_DMA_MM_LO]);
        OSReport(STRS(0x288), __DIRegs[5]);
        break;
    }

    OSReport(STRS(0x2A4), __OSLastInterrupt, __OSLastInterruptSrr0, __OSLastInterruptTime);
    PPCHalt();
}