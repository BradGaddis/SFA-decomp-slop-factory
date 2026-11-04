#include "types.h"

extern u32 WorkAroundSeekLocation_803865B8;
extern u32 WorkAroundType_803865B4;
extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int);

u32 __DVDLowSetWAType(u32 type, u32 seek) {
    int enabled;

    enabled = OSDisableInterrupts();
    WorkAroundType_803865B4 = type;
    WorkAroundSeekLocation_803865B8 = seek;
    return OSRestoreInterrupts(enabled);
}
