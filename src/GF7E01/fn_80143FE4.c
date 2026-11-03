#include <dolphin/ai.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"


extern AIDCallback lbl_80386738;

AIDCallback fn_80143FE4(AIDCallback callback) {
    AIDCallback old_callback;
    BOOL old;

    old_callback = lbl_80386738;
    old = OSDisableInterrupts();
    lbl_80386738 = callback;
    OSRestoreInterrupts(old);
    return old_callback;
}
