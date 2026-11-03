#include "types.h"

extern void MWTRACE(u32, ...);
extern s32 TRKInitializeNub(void);
extern void TRKNubWelcome(void);
extern void TRKNubMainLoop(void);
extern s32 TRKTerminateNub(void);
extern u8 __80_8021C598_[];
__declspec(section ".data") extern s32 TRK_mainError_80383F68;

s32 TRK_main(void) {
    s32 err;

    MWTRACE(1, __80_8021C598_);
    err = TRKInitializeNub();
    TRK_mainError_80383F68 = err;
    if (err == 0) {
        TRKNubWelcome();
        TRKNubMainLoop();
    }
    return TRK_mainError_80383F68 = TRKTerminateNub();
}
