#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"

extern __OSInterruptHandler lbl_802DE550[4];
BOOL fn_80139A90(BOOL enable);

BOOL fn_80139B28(__OSInterruptHandler handler) {
    BOOL enabled;
    int i;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        if (lbl_802DE550[i] == handler) {
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }

    for (i = 0; i < 4; i++) {
        if (lbl_802DE550[i] == 0) {
            lbl_802DE550[i] = handler;
            fn_80139A90(TRUE);
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }

    OSRestoreInterrupts(enabled);
    return FALSE;
}
