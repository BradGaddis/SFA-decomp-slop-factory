#include <dolphin/ai.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"


extern AIDCallback lbl_803868CC;

AIDCallback fn_80156AF8(AIDCallback callback) {
    AIDCallback old_callback;
    BOOL old;

    old_callback = lbl_803868CC;
    old = OSDisableInterrupts();
    lbl_803868CC = callback;
    OSRestoreInterrupts(old);
    return old_callback;
}
