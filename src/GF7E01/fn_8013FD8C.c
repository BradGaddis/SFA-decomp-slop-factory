#include <dolphin/ai.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"


extern AIDCallback lbl_80386674;

AIDCallback fn_8013FD8C(AIDCallback callback) {
    AIDCallback old_callback;
    BOOL old;

    old_callback = lbl_80386674;
    old = OSDisableInterrupts();
    lbl_80386674 = callback;
    OSRestoreInterrupts(old);
    return old_callback;
}
