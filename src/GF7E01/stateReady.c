#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"


struct __wf_shim_0 {
    u8 _pad_DummyCommandBlock[64];
    DVDCommandBlock DummyCommandBlock;
    OSAlarm ResetAlarm;
};
extern struct __wf_shim_0 BB2_802DE680;

void AlarmHandler_8013D7D0(OSAlarm* alarm, OSContext* context);
extern volatile u32 CancelLastError_80386624;
extern volatile u32 CurrCommand_80386614;
void DVDReset(void);
extern BOOL FatalErrorFlag_80386610;
extern u32 MotorState_80386638;
extern volatile int PauseFlag_80386604;
extern volatile int PausingFlag_80386608;
extern volatile u32 ResumeFromHere_80386620;
void cbForStateError_8013CCC0(u32 intType);
void cbForStateMotorStopped_8013D9A4(u32 intType);
extern DVDCommandBlock *executing_803865F8;
void stateBusy_8013DD78(DVDCommandBlock* block);
void stateReady_8013DA90();

static inline void stateError(u32 error);
static inline void stateMotorStopped();
static inline void stateCoverClosed(struct __wf_shim_0* __wf_p0);

static inline void stateError(u32 error) {
    __DVDStoreErrorCode(error);
    DVDLowStopMotor(&cbForStateError_8013CCC0);
}

static inline void stateMotorStopped() {
    DVDLowWaitCoverClose(cbForStateMotorStopped_8013D9A4);
}

static inline void stateCoverClosed(struct __wf_shim_0* __wf_p0) {
    DVDCommandBlock* finished;

    switch(CurrCommand_80386614) {
    case DVD_COMMAND_BSREAD:
    case DVD_COMMAND_READID:
    case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
    case DVD_COMMAND_BS_CHANGE_DISK:
        __DVDClearWaitingQueue();
        finished = executing_803865F8;
        executing_803865F8 = &__wf_p0->DummyCommandBlock;
        if (finished->callback) {
            finished->callback(-4, finished);
        }
        stateReady_8013DA90();
        break;
    default:
        MotorState_80386638 = 0;
        DVDReset();
        OSCreateAlarm(&__wf_p0->ResetAlarm);
        OSSetAlarm(&__wf_p0->ResetAlarm, OSMillisecondsToTicks(1150), &AlarmHandler_8013D7D0);
        break;
    }
}

static void stateReady_8013DA90() {
    struct __wf_shim_0* __wf_p0 = &BB2_802DE680;
    if (__DVDCheckWaitingQueue() == 0) {
        executing_803865F8 = NULL;
        return;
    }

    if (PauseFlag_80386604 != 0) {
        PausingFlag_80386608 = 1;
        executing_803865F8 = NULL;
        return;
    }

    executing_803865F8 = __DVDPopWaitingQueue();

    if (FatalErrorFlag_80386610) {
        DVDCommandBlock* finished;

        executing_803865F8->state = DVD_STATE_FATAL_ERROR;
        finished = executing_803865F8;
        executing_803865F8 = &__wf_p0->DummyCommandBlock;
        if (finished->callback) {
            (*finished->callback)(-1, finished);
        }

        stateReady_8013DA90();
        return;
    }

    CurrCommand_80386614 = executing_803865F8->command;
    if (ResumeFromHere_80386620 != 0) {
        switch (ResumeFromHere_80386620) {
        case 2:
            executing_803865F8->state = DVD_STATE_RETRY;
            stateMotorStopped();
            break;
        case 3:
            executing_803865F8->state = DVD_STATE_NO_DISK;
            stateMotorStopped();
            break;
        case 4:
            executing_803865F8->state = DVD_STATE_COVER_OPEN;
            stateMotorStopped();
            break;
        case 1:
        case 6:
        case 7:
            executing_803865F8->state = DVD_STATE_COVER_CLOSED;
            stateCoverClosed(__wf_p0);
            break;
        case 5:
            stateError(CancelLastError_80386624);
            break;
        }

        ResumeFromHere_80386620 = 0;
        return;
    }

    if (MotorState_80386638 == 0) {
        executing_803865F8->state = DVD_STATE_BUSY;
        stateBusy_8013DD78(executing_803865F8);
    } else {
        stateCoverClosed(__wf_p0);
    }
}
