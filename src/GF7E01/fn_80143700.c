#include <dolphin/ai.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"


extern AIDCallback lbl_803866FC;

AIDCallback fn_80143700(AIDCallback callback) {
    AIDCallback old_callback;
    BOOL old;

    old_callback = lbl_803866FC;
    old = OSDisableInterrupts();
    lbl_803866FC = callback;
    OSRestoreInterrupts(old);
    return old_callback;
}
