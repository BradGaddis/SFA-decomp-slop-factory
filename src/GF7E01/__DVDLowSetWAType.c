#include "types.h"

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);

extern u32 WorkAroundSeekLocation_803865B8;
extern u32 WorkAroundType_803865B4;

u32 __DVDLowSetWAType(u32 arg0, u32 arg1) {
    s32 level;

    level = OSDisableInterrupts();
    WorkAroundType_803865B4 = arg0;
    WorkAroundSeekLocation_803865B8 = arg1;
    return OSRestoreInterrupts(level);
}
