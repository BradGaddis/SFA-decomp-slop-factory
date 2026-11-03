#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"

extern void (*lbl_8038661C)(s32, DVDCommandBlock*);
extern volatile u32 lbl_80386618;
u32 CategorizeError(u32 error);
BOOL CheckCancel(u32 resume);
void DVDReset(void);
extern DVDCommandBlock DummyCommandBlock_802DE6C0;
extern void (*lbl_80386640)(DVDCommandBlock*);
extern volatile u32 ResumeFromHere_80386620;
void cbForStateError_8013CCC0(u32 intType);
void fn_8013D0E0(u32 intType);
extern DVDCommandBlock* executing_803865F8;
void fn_8013D814();
void stateError(u32 error);
void fn_8013D1BC();
void fn_8013D97C();
void stateReady_8013DA90();
void stateTimeout();

static inline void stateTimeout();
static inline void stateError(u32 error);
static inline BOOL CheckCancel(u32 resume);

static inline void stateTimeout() {
    __DVDStoreErrorCode(0x01234568);
    DVDReset();
    cbForStateError_8013CCC0(0);
}

static inline void stateError(u32 error) {
    __DVDStoreErrorCode(error);
    DVDLowStopMotor(&cbForStateError_8013CCC0);
}

static inline BOOL CheckCancel(u32 resume) {
	DVDCommandBlock* finished;

	if (lbl_80386618) {
		ResumeFromHere_80386620 = resume;
		lbl_80386618 = FALSE;

		finished = executing_803865F8;
		executing_803865F8 = &DummyCommandBlock_802DE6C0;

		finished->state = 10;

		if (finished->callback)
			(*finished->callback)(-3, finished);

		if (lbl_8038661C)
			(lbl_8038661C)(0, finished);

		stateReady_8013DA90();
		return TRUE;
	}

	return FALSE;
}

void fn_8013CE7C(u32 intType) {
	u32 error;
	u32 status;
	u32 errorCategory;
	u32 resume;

	if (intType == 16) {
		stateTimeout();
		return;
	}

	if (intType & 2) {
		stateError(0x1234567);
		return;
	}

    ASSERTLINE(956, intType == DVD_INTTYPE_TC);

	error = __DIRegs[8];
	status = error & 0xff000000;

	errorCategory = CategorizeError(error);

	if (errorCategory == 1) {
		stateError(error);
		return;
	}

	if (errorCategory == 2 || errorCategory == 3) {
		resume = 0;
	} else {
		if (status == 0x01000000)
			resume = 4;
		else if (status == 0x02000000)
			resume = 6;
		else if (status == 0x03000000)
			resume = 3;
		else
			resume = 5;
	}

	if (CheckCancel(resume))
		return;

	if (errorCategory == 2) {
		__DVDStoreErrorCode(error);
		fn_8013D1BC();
		return;
	}

	if (errorCategory == 3) {
		if ((error & 0x00ffffff) == 0x00031100) {
			fn_8013BC9C(executing_803865F8->offset, fn_8013D0E0);
		} else {
			lbl_80386640(executing_803865F8);
		}
		return;
	}

	if (status == 0x01000000) {
		executing_803865F8->state = 5;
		fn_8013D97C();
		return;
	} else if (status == 0x02000000) {
		executing_803865F8->state = 3;
		fn_8013D814();
		return;
	} else if (status == 0x03000000) {
		executing_803865F8->state = 4;
		fn_8013D97C();
		return;
	} else {
		stateError(0x1234567);
		return;
	}
}
