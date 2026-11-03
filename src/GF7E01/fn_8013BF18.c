#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"
#include "__os.h"

extern OSAlarm AlarmForTimeout_802DE618;
void AlarmHandlerForTimeout_8013B804(OSAlarm* alarm, OSContext* context);
extern DVDLowCallback Callback_80386598;
void SetTimeoutAlarm(OSTime timeout);
extern volatile BOOL StopAtNextInt_80386590;

static inline void SetTimeoutAlarm(OSTime timeout);

static inline void SetTimeoutAlarm(OSTime timeout) {
	OSCreateAlarm(&AlarmForTimeout_802DE618);
	OSSetAlarm(&AlarmForTimeout_802DE618, timeout, AlarmHandlerForTimeout_8013B804);
}

BOOL fn_8013BF18(DVDDriveInfo* info, DVDLowCallback callback) {
	Callback_80386598 = callback;
	StopAtNextInt_80386590 = FALSE;
	__DIRegs[2] = 0x12000000;
	__DIRegs[4] = sizeof(DVDDriveInfo);
	__DIRegs[5] = (u32)info;
	__DIRegs[6] = sizeof(DVDDriveInfo);
	__DIRegs[7] = 3;
	SetTimeoutAlarm(OSSecondsToTicks(10));
	return TRUE;
}
