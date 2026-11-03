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

BOOL fn_8013BFB4(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback) {
	Callback_80386598 = callback;
	StopAtNextInt_80386590 = FALSE;
	__DIRegs[2] = subcmd | 0xe1000000;
	__DIRegs[3] = offset >> 2;
	__DIRegs[4] = length;
	__DIRegs[7] = 1;
	SetTimeoutAlarm(OSSecondsToTicks(10));
	return TRUE;
}
