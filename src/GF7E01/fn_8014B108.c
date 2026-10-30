#include "types.h"

extern void (*lbl_8038587C)(u32);
BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL level);

BOOL fn_8014B108(u32 *p) {
    BOOL level = OSDisableInterrupts();

    lbl_8038587C(p[0]);
    OSRestoreInterrupts(level);
    return TRUE;
}
