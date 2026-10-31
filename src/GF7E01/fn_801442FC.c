#include <dolphin.h>
#include <dolphin/ar.h>

#include "__ar.h"

extern void (*lbl_80386738)();

void fn_801442FC(__OSInterrupt exception, OSContext* context) {
    OSContext exceptionContext;
    u16 tmp;

    tmp = __DSPRegs[5];
    tmp = (tmp & ~0x88) | 0x20;
    __DSPRegs[5] = tmp;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (lbl_80386738) {
        lbl_80386738();
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}
