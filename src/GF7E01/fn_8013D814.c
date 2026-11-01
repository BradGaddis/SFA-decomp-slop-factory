/* dvd.c: shipped SDK source, reproduced as the retail object fn_8013D814.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define stateCoverClosed fn_8013D814
#define CurrCommand CurrCommand_80386614
#define executing executing_803865F8
#define stateReady stateReady_8013DA90
#define MotorState MotorState_80386638
#define AlarmHandler AlarmHandler_8013D7D0

#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"

extern void defaultOptionalCommandChecker(DVDCommandBlock*, DVDCommandCheckerCallback);
extern void AlarmHandler(OSAlarm* alarm, OSContext* context);
extern void DVDReset(void);
extern void stateReady();
const char* __DVDVersion = "<< Dolphin SDK - DVD\tdebug build: Apr  5 2004 03:56:07 (0x2301) >>";
static BOOL autoInvalidation = TRUE;
static DVDCommandChecker checkOptionalCommand = defaultOptionalCommandChecker;
static DVDBB2 BB2;
static DVDDiskID CurrDiskID;
static DVDCommandBlock DummyCommandBlock;
static OSAlarm ResetAlarm;
static DVDCommandBlock* executing;
static DVDDiskID* IDShouldBe;
static OSBootInfo* bootInfo;
static volatile int PauseFlag;
static volatile int PausingFlag;
static int AutoFinishing;
static BOOL FatalErrorFlag;
static volatile u32 CurrCommand;
static volatile u32 Canceling;
static void (*CancelCallback)(s32, DVDCommandBlock*);
static volatile u32 ResumeFromHere;
static volatile u32 CancelLastError;
static u32 LastError;
static volatile s32 NumInternalRetry;
static int ResetRequired;
static int CancelAllSyncComplete;
static volatile u32 ResetCount;
static BOOL FirstTimeInBootrom;
static u32 MotorState;
static int DVDInitialized;
void (*LastState)(DVDCommandBlock*);
static u32 DmaCommand[1] = {0xFFFFFFFF};
static u32 ImmCommand[3] = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF};

void stateCoverClosed() {
    DVDCommandBlock* finished;

    switch(CurrCommand) {
    case DVD_COMMAND_BSREAD:
    case DVD_COMMAND_READID:
    case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
    case DVD_COMMAND_BS_CHANGE_DISK:
        __DVDClearWaitingQueue();
        finished = executing;
        executing = &DummyCommandBlock;
        if (finished->callback) {
            finished->callback(-4, finished);
        }
        stateReady();
        break;
    default:
        MotorState = 0;
        DVDReset();
        OSCreateAlarm(&ResetAlarm);
        OSSetAlarm(&ResetAlarm, OSMillisecondsToTicks(1150), &AlarmHandler);
        break;
    }
}
