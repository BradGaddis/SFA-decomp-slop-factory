/* dvd.c: shipped SDK source, reproduced as the retail object fn_8013D1E4.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include "__dvd.h"

#define cbForStateGoToRetry fn_8013D1E4
static BOOL CheckCancel(u32 resume);
void DVDReset(void);
void cbForStateError(u32 intType);
void stateBusy(DVDCommandBlock* block);
void stateCoverClosed();
static void stateError(u32 error);
void stateMotorStopped();
void stateReady();
static void stateTimeout();
extern volatile s32 NumInternalRetry;
extern volatile u32 CurrCommand;
extern int ResetRequired;
extern DVDCommandBlock* executing;
extern volatile u32 Canceling;
extern volatile u32 ResumeFromHere;
extern DVDCommandBlock DummyCommandBlock;
extern void (*CancelCallback)(s32, DVDCommandBlock*);
#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"
static inline BOOL CheckCancel(u32 resume) {
	DVDCommandBlock* finished;

	if (Canceling) {
		ResumeFromHere = resume;
		Canceling = FALSE;

		finished = executing;
		executing = &DummyCommandBlock;

		finished->state = 10;

		if (finished->callback)
			(*finished->callback)(-3, finished);

		if (CancelCallback)
			(CancelCallback)(0, finished);

		stateReady();
		return TRUE;
	}

	return FALSE;
}
static inline void stateTimeout() {
    __DVDStoreErrorCode(0x01234568);
    DVDReset();
    cbForStateError(0);
}
static inline void stateError(u32 error) {
    __DVDStoreErrorCode(error);
    DVDLowStopMotor(&cbForStateError);
}

void cbForStateGoToRetry(u32 intType) {
	if (intType == 16) {
		stateTimeout();
		return;
	}

	if (intType & 2) {
		stateError(0x1234567);
		return;
	}

    ASSERTLINE(1104, intType == DVD_INTTYPE_TC);
	NumInternalRetry = 0;

	if (CurrCommand == 4 || CurrCommand == 5 || CurrCommand == 13 || CurrCommand == 15) {
		ResetRequired = TRUE;
	}

	if (!CheckCancel(2)) {
		executing->state = 11;
		stateMotorStopped();
	}
}
