#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"
#include "__os.h"
#define Callback Callback_80386598
#define StopAtNextInt StopAtNextInt_80386590
#define AlarmForTimeout AlarmForTimeout_802DE618
#define AlarmHandlerForTimeout AlarmHandlerForTimeout_8013B804

extern OSAlarm AlarmForTimeout;
void AlarmHandlerForTimeout(OSAlarm* alarm, OSContext* context);
extern DVDLowCallback Callback;
void SetTimeoutAlarm(OSTime timeout);
extern volatile BOOL StopAtNextInt;

static inline void SetTimeoutAlarm(OSTime timeout);

static inline void SetTimeoutAlarm(OSTime timeout) {
	OSCreateAlarm(&AlarmForTimeout);
	OSSetAlarm(&AlarmForTimeout, timeout, AlarmHandlerForTimeout);
}

BOOL fn_8013C0D8(BOOL enable, u32 size, DVDLowCallback callback) {
#ifdef DEBUG
    u32 bufSize;
    u32 trigger;
#endif

	Callback = callback;
	StopAtNextInt = FALSE;

#ifdef DEBUG
    bufSize = size & 0xF;
    trigger = (size >> 4) & 0xF;
    ASSERTLINE(1242, bufSize < 16);
    ASSERTLINE(1243, trigger <= 2);
#endif

	__DIRegs[2] = 0xe4000000 | (enable != 0 ? 0x10000 : 0) | size;
	__DIRegs[7] = 1;
	SetTimeoutAlarm(OSSecondsToTicks(10));
	return TRUE;
}
