#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"
#include "__os.h"

extern DVDLowCallback Callback_80386598;
BOOL DVDLowWaitCoverClose(DVDLowCallback callback);
extern volatile BOOL StopAtNextInt_80386590;
extern volatile BOOL WaitingCoverClose_803865AC;

BOOL DVDLowWaitCoverClose(DVDLowCallback callback) {
	Callback_80386598 = callback;
	WaitingCoverClose_803865AC = TRUE;
	StopAtNextInt_80386590 = FALSE;
	__DIRegs[1] = 2;
	return TRUE;
}
