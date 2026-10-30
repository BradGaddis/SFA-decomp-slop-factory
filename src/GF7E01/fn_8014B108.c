#include "types.h"
BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL);
typedef struct { u32 f0; } T;
extern void (*lbl_8038587C)(u32);
BOOL fn_8014B108(T* t) {
    BOOL en = OSDisableInterrupts();
    lbl_8038587C(t->f0);
    OSRestoreInterrupts(en);
    return TRUE;
}
