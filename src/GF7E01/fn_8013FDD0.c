#include <dolphin/ai.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"


extern AIDCallback lbl_80386678;

AIDCallback fn_8013FDD0(AIDCallback callback) {
    AIDCallback old_callback;
    BOOL old;

    old_callback = lbl_80386678;
    old = OSDisableInterrupts();
    lbl_80386678 = callback;
    OSRestoreInterrupts(old);
    return old_callback;
}
