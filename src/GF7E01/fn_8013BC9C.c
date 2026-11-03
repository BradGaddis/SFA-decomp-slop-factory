/* dvdlow.c: shipped SDK source, reproduced as the retail object fn_8013BC9C.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define DVDLowSeek fn_8013BC9C
#define Callback Callback_80386598
#define StopAtNextInt StopAtNextInt_80386590
#define AlarmForTimeout AlarmForTimeout_802DE618
#define AlarmHandlerForTimeout AlarmHandlerForTimeout_8013B804

#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"
#include "__os.h"

static void SetTimeoutAlarm(OSTime timeout);
extern DVDLowCallback Callback;
extern volatile BOOL StopAtNextInt;
extern OSAlarm AlarmForTimeout;
extern void AlarmHandlerForTimeout(OSAlarm* alarm, OSContext* context);
static inline void SetTimeoutAlarm(OSTime timeout) {
	OSCreateAlarm(&AlarmForTimeout);
	OSSetAlarm(&AlarmForTimeout, timeout, AlarmHandlerForTimeout);
}


BOOL DVDLowSeek(u32 offset, DVDLowCallback callback) {
    ASSERTMSGLINE(920, (offset & 3) == 0, "DVDLowSeek(): offset must be a multiple of 4.");

	Callback = callback;
	StopAtNextInt = FALSE;
	__DIRegs[2] = 0xab000000;
	__DIRegs[3] = offset / 4;
	__DIRegs[7] = 1;
	SetTimeoutAlarm(OSSecondsToTicks(10));
	return TRUE;
}
