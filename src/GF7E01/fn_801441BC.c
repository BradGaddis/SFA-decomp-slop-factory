#include "types.h"

extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern u32 *lbl_80386750;
extern s32 lbl_8038674C;
extern s32 lbl_80386748;

s32 fn_801441BC(u32 *out)
{
    s32 irq = OSDisableInterrupts();

    lbl_80386750 -= 1;
    if (out != NULL) {
        *out = *lbl_80386750;
    }
    lbl_80386748 -= *lbl_80386750;
    lbl_8038674C += 1;
    OSRestoreInterrupts(irq);
    return lbl_80386748;
}
