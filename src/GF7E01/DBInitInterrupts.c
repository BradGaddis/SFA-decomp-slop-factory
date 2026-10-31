#include "types.h"

extern void fn_8020049C();
extern void MWCallback();
extern void *lbl_80386BFC;

void DBInitInterrupts(void) {
    __OSMaskInterrupts(0x18000U);
    __OSMaskInterrupts(0x40U);
    lbl_80386BFC = (void *) MWCallback;
    __OSSetInterruptHandler(0x19U, fn_8020049C);
    __OSUnmaskInterrupts(0x40U);
}
