#include <dolphin.h>

extern void (*lbl_80386648)(void);
extern void fn_8013F7AC(void);

int fn_8013F838(s32 enable) {
    BOOL enabled;
    BOOL ret;

    enabled = OSDisableInterrupts();
    if (lbl_80386648 != NULL) {
        ret = TRUE;
    } else {
        ret = FALSE;
    }
    lbl_80386648 = enable ? fn_8013F7AC : NULL;
    OSRestoreInterrupts(enabled);
    return ret;
}
