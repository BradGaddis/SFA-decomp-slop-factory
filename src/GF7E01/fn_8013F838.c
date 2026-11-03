#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"

extern void (*lbl_80386648)();
void fn_8013F7AC(void);

int fn_8013F838(BOOL enable) {
    BOOL enabled;
    int prev;

    enabled = OSDisableInterrupts();

    prev = lbl_80386648 ? 1 : 0;
    lbl_80386648 = enable ? fn_8013F7AC : NULL;

    OSRestoreInterrupts(enabled);
    return prev;
}
