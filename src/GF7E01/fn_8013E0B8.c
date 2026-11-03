#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"


struct __wf_shim_0 {
    u8 _pad_DummyCommandBlock[64];
    DVDCommandBlock DummyCommandBlock;
};
extern struct __wf_shim_0 __wf_base_0;

extern int AutoFinishing;
extern void (*lbl_8038661C)(s32, DVDCommandBlock*);
extern volatile u32 Canceling;
extern volatile u32 CurrCommand_80386614;
void DVDReset(void);
extern u32 DmaCommand[1];
extern u32 ImmCommand[3];
extern u32 MotorState_80386638;
extern volatile s32 NumInternalRetry;
extern int ResetRequired_80386630;
extern volatile u32 ResumeFromHere_80386620;
void cbForStateError_8013CCC0(u32 intType);
void cbForStateGettingError(u32 intType);
void cbForStateMotorStopped_8013D9A4(u32 intType);
extern DVDCommandBlock *executing_803865F8;
void stateBusy_8013DD78(DVDCommandBlock* block);
void stateReady_8013DA90();

static inline void stateError(u32 error);
static inline int IsDmaCommand(u32 command);
static inline BOOL IsImmCommandWithResult(u32 command);
static inline void stateMotorStopped();
static inline void stateTimeout();
static inline BOOL CheckCancel(struct __wf_shim_0* __wf_p0, u32 resume);
static inline void stateGettingError();

static inline void stateError(u32 error) {
    __DVDStoreErrorCode(error);
    DVDLowStopMotor(&cbForStateError_8013CCC0);
}

static inline int IsDmaCommand(u32 command) {
    u32 i;

    if (command == 1 || command == 4 || command == 5 || command == 14) {
        return 1;
    }

    for (i = 0; i < 1; i++) {
        if (command == DmaCommand[i]) {
            return TRUE;
        }
    }

    return FALSE;
}

static inline BOOL IsImmCommandWithResult(u32 command) {
    u32 i;

    if (command == 9 || command == 10 || command == 11 || command == 12) {
        return 1;
    }

    for (i = 0; i < 3; i++) {
        if (command == ImmCommand[i]) {
            return TRUE;
        }
    }

    return FALSE;
}

static inline void stateMotorStopped() {
    DVDLowWaitCoverClose(cbForStateMotorStopped_8013D9A4);
}

static inline void stateTimeout() {
    __DVDStoreErrorCode(0x01234568);
    DVDReset();
    cbForStateError_8013CCC0(0);
}

static inline BOOL CheckCancel(struct __wf_shim_0* __wf_p0, u32 resume) {
	DVDCommandBlock* finished;

	if (Canceling) {
		ResumeFromHere_80386620 = resume;
		Canceling = FALSE;

		finished = executing_803865F8;
		executing_803865F8 = &__wf_p0->DummyCommandBlock;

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

static inline void stateGettingError() {
    DVDLowRequestError(cbForStateGettingError);
}

 void fn_8013E0B8(u32 intType) {
    struct __wf_shim_0* __wf_p0 = &__wf_base_0;
    DVDCommandBlock* finished;
    s32 result;

    if (intType == 16) {
		stateTimeout();
		return;
	}

    if ((CurrCommand_80386614 == DVD_COMMAND_CHANGE_DISK) || (CurrCommand_80386614 == DVD_COMMAND_BS_CHANGE_DISK)) {
        if (intType & DVD_INTTYPE_DE) {
            stateError(0x01234567);
            return;
        }

        ASSERTLINE(1857, intType == DVD_INTTYPE_TC);
        NumInternalRetry = 0;

        if (CurrCommand_80386614 == DVD_COMMAND_BS_CHANGE_DISK) {
            ResetRequired_80386630 = 1;
        }

        if (CheckCancel(__wf_p0, 7) == FALSE) {
            executing_803865F8->state = DVD_STATE_MOTOR_STOPPED;
            stateMotorStopped();
        }
        return;
    }

    ASSERTLINE(1877, (intType & DVD_INTTYPE_CVR) == 0);

    if (IsDmaCommand(CurrCommand_80386614)) {
        executing_803865F8->transferredSize += executing_803865F8->currTransferSize - __DIRegs[6];
    }

    if (intType & 8) {
        Canceling = 0;
        finished = executing_803865F8;
        executing_803865F8 = &__wf_p0->DummyCommandBlock;
        finished->state = DVD_STATE_CANCELED;

        if (finished->callback) {
            finished->callback(-3, finished);
        }

        if (lbl_8038661C) {
            lbl_8038661C(0, finished);
        }

        stateReady_8013DA90();
        return;
    }

    if (intType & 1) {
        ASSERTLINE(1915, (intType & DVD_INTTYPE_DE) == 0);
        NumInternalRetry = 0;

        if (CurrCommand_80386614 == 0x10) {
            MotorState_80386638 = 1;
            finished = executing_803865F8;
            executing_803865F8 = &__wf_p0->DummyCommandBlock;
            finished->state = 0;

            if (finished->callback != 0) {
                (*finished->callback)(0, finished);
            }

            stateReady_8013DA90();
            return;
        }

        if (CheckCancel(__wf_p0, 0) != FALSE) {
            return;
        }

        if (IsDmaCommand(CurrCommand_80386614)) {
            if (executing_803865F8->transferredSize != executing_803865F8->length) {
                stateBusy_8013DD78(executing_803865F8);
                return;
            }

            finished = executing_803865F8;
            executing_803865F8 = &__wf_p0->DummyCommandBlock;
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(finished->transferredSize, finished);
            }

            stateReady_8013DA90();
            return;
        } else if (IsImmCommandWithResult(CurrCommand_80386614)) {
            if (CurrCommand_80386614 == DVD_COMMAND_REQUEST_START_ADDR || CurrCommand_80386614 == DVD_COMMAND_REQUEST_PLAY_ADDR) {
                result = __DIRegs[8] * 4;
            } else {
                result = __DIRegs[8];
            }

            finished = executing_803865F8;
            executing_803865F8 = &__wf_p0->DummyCommandBlock;
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(result, finished);
            }

            stateReady_8013DA90();
            return;
        } else if (CurrCommand_80386614 == DVD_COMMAND_INITSTREAM) {
            if (executing_803865F8->currTransferSize == 0) {
                if (__DIRegs[8] & 1) {
                    finished = executing_803865F8;
                    executing_803865F8 = &__wf_p0->DummyCommandBlock;
                    finished->state = DVD_STATE_IGNORED;
                    if (finished->callback) {
                        finished->callback(-2, finished);
                    }
                    stateReady_8013DA90();
                    return;
                }

                AutoFinishing = 0;
                executing_803865F8->currTransferSize = 1;
                DVDLowAudioStream(0, executing_803865F8->length, executing_803865F8->offset, fn_8013E0B8);
                return;
            }

            finished = executing_803865F8;
            executing_803865F8 = &__wf_p0->DummyCommandBlock;
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(0, finished);
            }

            stateReady_8013DA90();
            return;
        } else {
            finished = executing_803865F8;
            executing_803865F8 = &__wf_p0->DummyCommandBlock;
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(0, finished);
            }

            stateReady_8013DA90();
            return;
        }
    } else {
        ASSERTLINE(2063, intType == DVD_INTTYPE_DE);

        if (CurrCommand_80386614 == 14) {
			stateError(0x01234567);
			return;
		}

		if ((CurrCommand_80386614 == 1 || CurrCommand_80386614 == 4 || CurrCommand_80386614 == 5 || CurrCommand_80386614 == 14)
		    && (executing_803865F8->transferredSize == executing_803865F8->length)) {

			if (CheckCancel(__wf_p0, 0)) {
				return;
			}
			finished  = executing_803865F8;
			executing_803865F8 = &__wf_p0->DummyCommandBlock;

			finished->state = DVD_STATE_END;
			if (finished->callback) {
				(finished->callback)((s32)finished->transferredSize, finished);
			}
			stateReady_8013DA90();
			return;
		}

        stateGettingError();
    }
}
