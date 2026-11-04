/* dvd.c: shipped SDK source, reproduced as the retail object fn_8013F1D0.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define Canceling lbl_80386618
#define CancelCallback lbl_8038661C
#define executing executing_803865F8
#define PauseFlag PauseFlag_80386604
#define PausingFlag PausingFlag_80386608
#define stateReady stateReady_8013DA90
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include "__dvd.h"

#define __DVDPrepareResetAsync fn_8013F1D0
static int DVDCancelAllAsync(DVDCBCallback callback);
int DVDCancelAsync(DVDCommandBlock* block, DVDCBCallback callback);
static void DVDPause(void);
void DVDReset(void);
static void DVDResume(void);
void stateBusy(DVDCommandBlock* block);
void stateCoverClosed();
void stateError(u32 error);
void stateMotorStopped();
void stateReady();
extern volatile u32 Canceling;
extern void (*CancelCallback)(s32, DVDCommandBlock*);
extern DVDCommandBlock* executing;
extern volatile int PauseFlag;
extern volatile int PausingFlag;
#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"
static inline int DVDCancelAllAsync(DVDCBCallback callback) {
    BOOL enabled;
    DVDCommandBlock* p;
    int retVal;

    enabled = OSDisableInterrupts();
    DVDPause();
    while ((p = __DVDPopWaitingQueue())) {
        DVDCancelAsync(p, NULL);
    }

    if (executing) {
        retVal = DVDCancelAsync(executing, callback);
    } else {
        retVal = 1;
        if (callback) {
            callback(0, NULL);
        }
    }

    DVDResume();
    OSRestoreInterrupts(enabled);
    return retVal;
}
static inline void DVDPause(void) {
    BOOL level;

    level = OSDisableInterrupts();
    PauseFlag = 1;
    if (executing == NULL) {
        PausingFlag = 1;
    }
    OSRestoreInterrupts(level);
}
static inline void DVDResume(void) {
    BOOL level;

    level = OSDisableInterrupts();
    PauseFlag = 0;
    if (PausingFlag != 0) {
        PausingFlag = 0;
        stateReady();
    }
    OSRestoreInterrupts(level);
}

void __DVDPrepareResetAsync(DVDCBCallback callback) {
	BOOL enabled;

	enabled = OSDisableInterrupts();

	__DVDClearWaitingQueue();

	if (Canceling) {
		CancelCallback = callback;
	} else {
		if (executing) {
			executing->callback = NULL;
		}

		DVDCancelAllAsync(callback);
	}

	OSRestoreInterrupts(enabled);
}
