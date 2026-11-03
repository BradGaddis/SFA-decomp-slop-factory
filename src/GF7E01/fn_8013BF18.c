/* dvdlow.c: shipped SDK source, reproduced as the retail object fn_8013BF18.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define DVDLowInquiry fn_8013BF18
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


BOOL DVDLowInquiry(DVDDriveInfo* info, DVDLowCallback callback) {
	Callback = callback;
	StopAtNextInt = FALSE;
	__DIRegs[2] = 0x12000000;
	__DIRegs[4] = sizeof(DVDDriveInfo);
	__DIRegs[5] = (u32)info;
	__DIRegs[6] = sizeof(DVDDriveInfo);
	__DIRegs[7] = 3;
	SetTimeoutAlarm(OSSecondsToTicks(10));
	return TRUE;
}
