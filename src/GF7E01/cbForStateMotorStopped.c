#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"
#define executing executing_803865F8
#define CurrCommand CurrCommand_80386614
#define stateReady stateReady_8013DA90
#define MotorState MotorState_80386638
#define AlarmHandler AlarmHandler_8013D7D0


struct __wf_shim_0 {
    u8 _pad_DummyCommandBlock[64];
    DVDCommandBlock DummyCommandBlock;
    OSAlarm ResetAlarm;
};
extern struct __wf_shim_0 BB2_802DE680;

void AlarmHandler(OSAlarm* alarm, OSContext* context);
extern volatile u32 CurrCommand;
void DVDReset(void);
extern u32 MotorState;
extern DVDCommandBlock *executing;
void stateReady();

static inline void stateCoverClosed(struct __wf_shim_0* __wf_p0);

static inline void stateCoverClosed(struct __wf_shim_0* __wf_p0) {
    DVDCommandBlock* finished;

    switch(CurrCommand) {
    case DVD_COMMAND_BSREAD:
    case DVD_COMMAND_READID:
    case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
    case DVD_COMMAND_BS_CHANGE_DISK:
        __DVDClearWaitingQueue();
        finished = executing;
        executing = &__wf_p0->DummyCommandBlock;
        if (finished->callback) {
            finished->callback(-4, finished);
        }
        stateReady();
        break;
    default:
        MotorState = 0;
        DVDReset();
        OSCreateAlarm(&__wf_p0->ResetAlarm);
        OSSetAlarm(&__wf_p0->ResetAlarm, OSMillisecondsToTicks(1150), &AlarmHandler);
        break;
    }
}

 void cbForStateMotorStopped_8013D9A4(u32 intType) {
    struct __wf_shim_0* __wf_p0 = &BB2_802DE680;
    ASSERTLINE(1483, intType == DVD_INTTYPE_CVR);
    __DIRegs[1] = 0;
    executing->state = DVD_STATE_COVER_CLOSED;
    stateCoverClosed(__wf_p0);
}
