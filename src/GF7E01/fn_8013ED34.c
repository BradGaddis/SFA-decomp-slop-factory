#include "types.h"
BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL);
void stateReady_8013DA90(void);
extern volatile s32 PauseFlag_80386604;
extern volatile s32 PausingFlag_80386608;
void fn_8013ED34(void) {
    BOOL en = OSDisableInterrupts();
    PauseFlag_80386604 = 0;
    if (PausingFlag_80386608) {
        PausingFlag_80386608 = 0;
        stateReady_8013DA90();
    }
    OSRestoreInterrupts(en);
}
