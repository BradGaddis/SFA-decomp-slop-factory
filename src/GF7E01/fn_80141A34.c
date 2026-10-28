#include "types.h"

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL);

BOOL fn_80141A34(void) {
    BOOL old;
    u32 mode;

    old = OSDisableInterrupts();
    mode = *(volatile u16 *)0xCC00206E & 3;
    OSRestoreInterrupts(old);
    return mode & 1;
}
