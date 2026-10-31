typedef int BOOL;

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL);
extern void stateReady_8013DA90(void);
extern volatile int PauseFlag_80386604;
extern volatile int PausingFlag_80386608;

void fn_8013ED34(void) {
    BOOL level = OSDisableInterrupts();
    PauseFlag_80386604 = 0;
    if (PausingFlag_80386608 != 0) {
        PausingFlag_80386608 = 0;
        stateReady_8013DA90();
    }
    OSRestoreInterrupts(level);
}
