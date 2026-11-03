#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"
#include "__os.h"

void DVDLowReset(void);
extern volatile OSTime LastResetEnd_803865A0;
extern volatile u32 ResetOccurred_803865A8;

void DVDLowReset(void) {
	u32 reg;
	OSTime resetStart;

	__DIRegs[1] = 2;
	reg = __PIRegs[9];
	__PIRegs[9] = (reg & ~4) | 1;

	resetStart = __OSGetSystemTime();
	while ((__OSGetSystemTime() - resetStart) < OSMicrosecondsToTicks(12))
		;

	__PIRegs[9] = reg | 4 | 1;
	ResetOccurred_803865A8 = TRUE;
	LastResetEnd_803865A0 = __OSGetSystemTime();
}
