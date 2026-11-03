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

BOOL fn_8013C04C(u32 subcmd, DVDLowCallback callback) {
	Callback_80386598 = callback;
	StopAtNextInt_80386590 = FALSE;
	__DIRegs[2] = subcmd | 0xe2000000;
	__DIRegs[7] = 1;
	SetTimeoutAlarm(OSSecondsToTicks(10));
	return TRUE;
}
