#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"
#include "__os.h"

extern DVDLowCallback Callback_80386598;
extern volatile BOOL WaitingCoverClose_803865AC;

DVDLowCallback fn_8013C244(void) {
	DVDLowCallback old;
	__DIRegs[1] = 0;
	WaitingCoverClose_803865AC = FALSE;
	old = Callback_80386598;
	Callback_80386598 = NULL;
	return old;
}
