#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"
#include "__os.h"

extern u32 WorkAroundSeekLocation_803865B8;
extern volatile u32 WorkAroundType_803865B4;
void __DVDLowSetWAType(u32 type, s32 seekLoc);

void __DVDLowSetWAType(u32 type, s32 seekLoc) {
	BOOL enabled;

	enabled = OSDisableInterrupts();
    ASSERTLINE(1491, type < DVD_WATYPE_MAX);
	WorkAroundType_803865B4 = type;
	WorkAroundSeekLocation_803865B8 = seekLoc;
	OSRestoreInterrupts(enabled);
}
