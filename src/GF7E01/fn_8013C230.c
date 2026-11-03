#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"
#include "__os.h"

extern volatile BOOL lbl_803865B0;
extern volatile BOOL StopAtNextInt_80386590;

BOOL fn_8013C230(void) {
	StopAtNextInt_80386590 = TRUE;
	lbl_803865B0 = TRUE;
	return TRUE;
}
