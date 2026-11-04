/* dvd.c: shipped SDK source, reproduced as the retail object fn_8013D6E0.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include "__dvd.h"

#define cbForStateCheckID3 fn_8013D6E0
static BOOL CheckCancel(u32 resume);
void DVDReset(void);
void cbForStateError(u32 intType);
void stateBusy(DVDCommandBlock* block);
void stateCoverClosed();
void stateError(u32 error);
static void stateGettingError();
void stateMotorStopped();
void stateReady();
static void stateTimeout();
extern volatile s32 NumInternalRetry;
extern DVDCommandBlock* executing;
extern volatile u32 Canceling;
extern volatile u32 ResumeFromHere;
extern DVDCommandBlock DummyCommandBlock;
extern void (*CancelCallback)(s32, DVDCommandBlock*);
extern void cbForStateGettingError(u32 intType);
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
static inline void stateGettingError() {
    DVDLowRequestError(cbForStateGettingError);
}

void cbForStateCheckID3(u32 intType) {
    if (intType == 16) {
		stateTimeout();
		return;
	}

    ASSERTLINE(1336, (intType & DVD_INTTYPE_CVR) == 0);

    if (intType & DVD_INTTYPE_TC) {
        ASSERTLINE(1341, (intType & DVD_INTTYPE_DE) == 0);
        NumInternalRetry = 0;
        if (CheckCancel(0) == FALSE) {
            executing->state = DVD_STATE_BUSY;
            stateBusy(executing);
        }
        return;
    }

    ASSERTLINE(1355, intType == DVD_INTTYPE_DE);
    stateGettingError();
}
