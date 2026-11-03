#include <dolphin.h>

typedef struct {
	s32 command;
	void* address;
	u32 length;
	u32 offset;
	DVDLowCallback callback;
} DVDCommand;

extern DVDCommand CommandList_802DE5B0[3];
extern volatile u32 NextCommandNumber_803865D4;
void __DVDInitWA(void);
void __DVDLowSetWAType(u32 type, s32 seekLoc);

void __DVDInitWA(void) {
	NextCommandNumber_803865D4 = 0;
	CommandList_802DE5B0[0].command = -1;
	__DVDLowSetWAType(0, 0);
	OSInitAlarm();
}
