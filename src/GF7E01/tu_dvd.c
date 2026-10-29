#include "types.h"

/*
 * Retail fragment of the Dolphin SDK dvd.c, .text 0x8013D9A4..0x8013EC2C:
 *   cbForStateMotorStopped / stateReady / stateBusy / cbForStateBusy
 *   DVDReadAbsAsyncPrio / DVDSeekAbsAsyncPrio / DVDReadAbsAsyncForBS
 *   DVDReadDiskID / DVDCancelStreamAsync / DVDInquiryAsync / DVDReset
 * plus the helpers the retail build inlined into them (stateCoverClosed,
 * stateMotorStopped, stateError, stateTimeout, stateGettingError, CheckCancel,
 * IsDmaCommand, IsImmCommandWithResult, issueCommand).
 *
 * Every file-scope object is spelled with the symbol name dtk gave it, and the
 * functions the split left unnamed keep their retail fn_/lbl_ names, so the
 * relocation stream matches retail symbol for symbol.
 */

/* ---- minimal SDK declarations (the shim cannot pass -Iinclude/libc) ----- */
typedef void (*DVDCBCallback)(s32 result, struct DVDCommandBlock* block);
typedef void (*DVDLowCallback)(u32);
typedef void (*DVDCommandCheckerCallback)(u32);
typedef void (*DVDCommandChecker)(struct DVDCommandBlock*, DVDCommandCheckerCallback);

struct DVDCommandBlock {
    /* 0x00 */ struct DVDCommandBlock* next;
    /* 0x04 */ struct DVDCommandBlock* prev;
    /* 0x08 */ u32 command;
    /* 0x0C */ s32 state;
    /* 0x10 */ u32 offset;
    /* 0x14 */ u32 length;
    /* 0x18 */ void* addr;
    /* 0x1C */ u32 currTransferSize;
    /* 0x20 */ u32 transferredSize;
    /* 0x24 */ void* id;
    /* 0x28 */ DVDCBCallback callback;
    /* 0x2C */ void* userData;
};
typedef struct DVDCommandBlock DVDCommandBlock;

typedef struct DVDDiskID {
    char gameName[4];
    char company[2];
    u8 diskNumber;
    u8 gameVersion;
    u8 streaming;
    u8 streamingBufSize;
    u8 padding[22];
} DVDDiskID;

typedef struct DVDBB2 {
    /* 0x00 */ u32 bootFilePosition;
    /* 0x04 */ u32 FSTPosition;
    /* 0x08 */ u32 FSTLength;
    /* 0x0C */ u32 FSTMaxLength;
    /* 0x10 */ void* FSTAddress;
    /* 0x14 */ u32 userPosition;
    /* 0x18 */ u32 userLength;
    /* 0x1C */ u32 padding0;
} DVDBB2;

typedef struct DVDDriveInfo {
    /* 0x00 */ u16 revisionLevel;
    /* 0x02 */ u16 deviceCode;
    /* 0x04 */ u32 releaseDate;
    /* 0x08 */ u8 padding[24];
} DVDDriveInfo;

typedef struct OSAlarm OSAlarm;
typedef struct OSContext OSContext;
typedef u64 OSTime;
typedef void (*OSAlarmHandler)(OSAlarm* alarm, OSContext* context);

struct OSAlarm {
    u32 pad[10];
};

#define DVD_STATE_FATAL_ERROR   -1
#define DVD_STATE_END            0
#define DVD_STATE_BUSY           1
#define DVD_STATE_WAITING        2
#define DVD_STATE_COVER_CLOSED   3
#define DVD_STATE_NO_DISK        4
#define DVD_STATE_COVER_OPEN     5
#define DVD_STATE_MOTOR_STOPPED  7
#define DVD_STATE_IGNORED        9
#define DVD_STATE_CANCELED       10
#define DVD_STATE_RETRY          11

#define DVD_COMMAND_READ                 1
#define DVD_COMMAND_SEEK                 2
#define DVD_COMMAND_CHANGE_DISK          3
#define DVD_COMMAND_BSREAD               4
#define DVD_COMMAND_READID               5
#define DVD_COMMAND_INITSTREAM           6
#define DVD_COMMAND_CANCELSTREAM         7
#define DVD_COMMAND_STOP_STREAM_AT_END   8
#define DVD_COMMAND_REQUEST_AUDIO_ERROR  9
#define DVD_COMMAND_REQUEST_PLAY_ADDR    10
#define DVD_COMMAND_REQUEST_START_ADDR   11
#define DVD_COMMAND_REQUEST_LENGTH       12
#define DVD_COMMAND_AUDIO_BUFFER_CONFIG  13
#define DVD_COMMAND_INQUIRY              14
#define DVD_COMMAND_BS_CHANGE_DISK       15
#define DVD_COMMAND_UNK_16               16

#define DVD_INTTYPE_TC   1
#define DVD_INTTYPE_DE   2

#define AT_ADDRESS(addr) : (addr)
volatile u32 __DIRegs[] AT_ADDRESS(0xCC006000);
#define OS_BASE_CACHED  0x80000000
u32 __OSBusClock AT_ADDRESS(OS_BASE_CACHED | 0x00F8);
#define OS_TIMER_CLOCK  (__OSBusClock / 4)
#define OSMillisecondsToTicks(msec)  ((msec) * (OS_TIMER_CLOCK / 1000))

/* ---- external interfaces ------------------------------------------------ */
extern void __DVDPrintFatalMessage(void);
extern void __DVDStoreErrorCode(u32 error);
extern void __DVDClearWaitingQueue(void);
extern int __DVDPushWaitingQueue(s32 prio, DVDCommandBlock* block);
extern DVDCommandBlock* __DVDPopWaitingQueue(void);
extern int __DVDCheckWaitingQueue(void);

extern void DVDLowReset(void);
extern void fn_8013BA04(void* addr, u32 length, u32 offset, DVDLowCallback callback);
extern void fn_8013BC9C(u32 offset, DVDLowCallback callback);
extern void fn_8013BFB4(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback);
extern void fn_8013C04C(u32 subcmd, DVDLowCallback callback);
extern void fn_8013C0D8(u32 enable, u32 size, DVDLowCallback callback);
extern void fn_8013BF18(void* info, DVDLowCallback callback);
extern void DCInvalidateRange(void* addr, u32 nBytes);
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL level);
extern void OSCreateAlarm(OSAlarm* alarm);
extern void cbForStateError_8013CCC0(u32 intType);
extern void fn_8013CE7C(u32 intType);
extern void AlarmHandler_8013D7D0(OSAlarm* alarm, OSContext* context);
extern void DVDLowStopMotor(DVDLowCallback callback);
extern void DVDLowWaitCoverClose(DVDLowCallback callback);
extern void fn_8013BD5C(DVDDiskID* diskID, DVDLowCallback callback);
extern void fn_8013BE8C(DVDLowCallback callback);

extern void OSSetAlarm(OSAlarm* alarm, OSTime tick, OSAlarmHandler handler);

/* ---- the DVD state block ------------------------------------------------ *
 * Retail keeps DVDBB2, DVDDiskID, DVDCommandBlock and OSAlarm in one .bss run
 * (0x802DE680/0x802DE6A0/0x802DE6C0/0x802DE6F0) and mwcc folds the last three
 * onto the BB2 base register.  dtk carved that run into a sibling data unit, so
 * the run has to be described here for the codegen to come out right, and it has
 * to be given an (all zero) initialiser: mwcc orders .bss by size and use, which
 * would otherwise put DummyCommandBlock first instead of BB2.               */
struct { DVDBB2 bb2; DVDDiskID diskID; } BB2_802DE680 = {{0}};   /* +0x00 */
DVDCommandBlock DummyCommandBlock_802DE6C0 = {{0}};              /* +0x40 */
OSAlarm ResetAlarm_802DE6F0 = {{0}};                             /* +0x70 */

extern int autoInvalidation_803857F4;
extern DVDCommandChecker lbl_803857F8;
extern u32 lbl_80385804[1];
extern u32 lbl_80264364[3];

extern volatile int lbl_8038660C;      /* AutoFinishing      */
extern volatile u32 lbl_80386618;      /* Canceling          */
extern void (*lbl_8038661C)(s32, DVDCommandBlock*); /* CancelCallback */
extern volatile u32 lbl_8038662C;      /* NumInternalRetry   */
extern void (*lbl_80386640)(DVDCommandBlock*);      /* LastState  */

extern volatile DVDCommandBlock* executing_803865F8;
extern volatile int PauseFlag_80386604;
extern volatile int PausingFlag_80386608;
extern volatile int FatalErrorFlag_80386610;
extern volatile u32 CurrCommand_80386614;
extern volatile u32 ResumeFromHere_80386620;
extern volatile u32 CancelLastError_80386624;
extern u32 ResetRequired_80386630;
extern volatile u32 MotorState_80386638;

/* ---- forward declarations ---------------------------------------------- */
void DVDReset(void);
int DVDReadDiskID(DVDCommandBlock* block, DVDDiskID* diskID, DVDCBCallback callback);
int DVDInquiryAsync(DVDCommandBlock* block, DVDDriveInfo* info, DVDCBCallback callback);
static void stateReady_8013DA90(void);
static void stateBusy_8013DD78(DVDCommandBlock* block);
static void fn_8013E0B8(u32 intType);
static inline void stateError(u32 error);
static inline void stateTimeout(void);
static inline void stateGettingError(void);
static inline void stateCoverClosed(void);
static inline void stateMotorStopped(void);
static void cbForStateMotorStopped_8013D9A4(u32 intType);
static inline BOOL CheckCancel(u32 resume);
static inline BOOL IsImmCommandWithResult(u32 command);
static inline int IsDmaCommand(u32 command);
static inline int issueCommand(s32 prio, DVDCommandBlock* block);

/* ---- helpers (all inlined in retail) ----------------------------------- */
static inline void stateError(u32 error) {
    __DVDStoreErrorCode(error);
    DVDLowStopMotor(&cbForStateError_8013CCC0);
}

static inline void stateTimeout(void) {
    __DVDStoreErrorCode(0x01234568);
    DVDReset();
    cbForStateError_8013CCC0(0);
}

static inline void stateGettingError(void) {
    fn_8013BE8C(fn_8013CE7C);
}

static inline BOOL CheckCancel(u32 resume) {
    DVDCommandBlock* finished;

    if (lbl_80386618) {
        ResumeFromHere_80386620 = resume;
        lbl_80386618 = FALSE;

        finished = (DVDCommandBlock*)executing_803865F8;
        executing_803865F8 = &DummyCommandBlock_802DE6C0;

        finished->state = 10;

        if (finished->callback) {
            (*finished->callback)(-3, finished);
        }
        if (lbl_8038661C) {
            lbl_8038661C(0, finished);
        }

        stateReady_8013DA90();
        return TRUE;
    }

    return FALSE;
}

static inline BOOL IsImmCommandWithResult(u32 command) {
    u32 i;

    if (command == 9 || command == 10 || command == 11 || command == 12) {
        return 1;
    }

    for (i = 0; i < 3; i++) {
        if (command == lbl_80264364[i]) {
            return TRUE;
        }
    }

    return FALSE;
}

static inline int IsDmaCommand(u32 command) {
    u32 i;

    if (command == 1 || command == 4 || command == 5 || command == 14) {
        return 1;
    }

    for (i = 0; i < 1; i++) {
        if (command == lbl_80385804[i]) {
            return TRUE;
        }
    }

    return FALSE;
}

static inline void stateCoverClosed(void) {
    DVDCommandBlock* finished;

    switch (CurrCommand_80386614) {
    case DVD_COMMAND_BSREAD:
    case DVD_COMMAND_READID:
    case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
    case DVD_COMMAND_BS_CHANGE_DISK:
        __DVDClearWaitingQueue();
        finished = (DVDCommandBlock*)executing_803865F8;
        executing_803865F8 = &DummyCommandBlock_802DE6C0;
        if (finished->callback) {
            finished->callback(-4, finished);
        }
        stateReady_8013DA90();
        break;
    default:
        MotorState_80386638 = 0;
        DVDReset();
        OSCreateAlarm(&ResetAlarm_802DE6F0);
        OSSetAlarm(&ResetAlarm_802DE6F0, OSMillisecondsToTicks(1150), &AlarmHandler_8013D7D0);
        break;
    }
}

static inline void stateMotorStopped(void) {
    DVDLowWaitCoverClose(cbForStateMotorStopped_8013D9A4);
}

static inline int issueCommand(s32 prio, DVDCommandBlock* block) {
    BOOL level;
    int result;

    if (autoInvalidation_803857F4 != 0 && (block->command == DVD_COMMAND_READ ||
        block->command == DVD_COMMAND_BSREAD || block->command == DVD_COMMAND_READID ||
        block->command == DVD_COMMAND_INQUIRY)) {
        DCInvalidateRange(block->addr, block->length);
    }

    level = OSDisableInterrupts();

    block->state = DVD_STATE_WAITING;
    result = __DVDPushWaitingQueue(prio, block);
    if (executing_803865F8 == NULL && PauseFlag_80386604 == 0) {
        stateReady_8013DA90();
    }

    OSRestoreInterrupts(level);
    return result;
}

/* ---- retail .text starts here ------------------------------------------ */
static void cbForStateMotorStopped_8013D9A4(u32 intType) {
    __DIRegs[1] = 0;
    ((DVDCommandBlock*)executing_803865F8)->state = DVD_STATE_COVER_CLOSED;
    stateCoverClosed();
}

static void stateReady_8013DA90(void) {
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

        ((DVDCommandBlock*)executing_803865F8)->state = DVD_STATE_FATAL_ERROR;
        finished = (DVDCommandBlock*)executing_803865F8;
        executing_803865F8 = &DummyCommandBlock_802DE6C0;
        if (finished->callback) {
            (*finished->callback)(-1, finished);
        }

        stateReady_8013DA90();
        return;
    }

    CurrCommand_80386614 = ((DVDCommandBlock*)executing_803865F8)->command;
    if (ResumeFromHere_80386620 != 0) {
        switch (ResumeFromHere_80386620) {
        case 2:
            ((DVDCommandBlock*)executing_803865F8)->state = DVD_STATE_RETRY;
            stateMotorStopped();
            break;
        case 3:
            ((DVDCommandBlock*)executing_803865F8)->state = DVD_STATE_NO_DISK;
            stateMotorStopped();
            break;
        case 4:
            ((DVDCommandBlock*)executing_803865F8)->state = DVD_STATE_COVER_OPEN;
            stateMotorStopped();
            break;
        case 1:
        case 6:
        case 7:
            ((DVDCommandBlock*)executing_803865F8)->state = DVD_STATE_COVER_CLOSED;
            stateCoverClosed();
            break;
        case 5:
            stateError(CancelLastError_80386624);
            break;
        }

        ResumeFromHere_80386620 = 0;
        return;
    }

    if (MotorState_80386638 == 0) {
        ((DVDCommandBlock*)executing_803865F8)->state = DVD_STATE_BUSY;
        stateBusy_8013DD78((DVDCommandBlock*)executing_803865F8);
    } else {
        stateCoverClosed();
    }
}

static void stateBusy_8013DD78(DVDCommandBlock* block) {
    DVDCommandBlock* finished;
    lbl_80386640 = stateBusy_8013DD78;

    switch (block->command) {
    case DVD_COMMAND_READID:
        __DIRegs[1] = __DIRegs[1];
        block->currTransferSize = 0x20;
        fn_8013BD5C(block->addr, fn_8013E0B8);
        return;
    case DVD_COMMAND_READ:
    case DVD_COMMAND_BSREAD:
        if (block->length == 0) {
            finished = (DVDCommandBlock*)executing_803865F8;
            executing_803865F8 = &DummyCommandBlock_802DE6C0;
            finished->state = 0;

            if (finished->callback != 0) {
                (*finished->callback)(0, finished);
            }

            stateReady_8013DA90();
        } else {
            __DIRegs[1] = __DIRegs[1];
            block->currTransferSize = (block->length - block->transferredSize > 0x80000) ? 0x80000 : (block->length - block->transferredSize);
            fn_8013BA04((char*)block->addr + block->transferredSize, block->currTransferSize, block->offset + block->transferredSize, fn_8013E0B8);
        }
        return;
    case DVD_COMMAND_SEEK:
        __DIRegs[1] = __DIRegs[1];
        fn_8013BC9C(block->offset, fn_8013E0B8);
        return;
    case DVD_COMMAND_CHANGE_DISK:
        DVDLowStopMotor(fn_8013E0B8);
        return;
    case DVD_COMMAND_BS_CHANGE_DISK:
        DVDLowStopMotor(fn_8013E0B8);
        return;
    case DVD_COMMAND_INITSTREAM:
        __DIRegs[1] = __DIRegs[1];
        if (lbl_8038660C != 0) {
            ((DVDCommandBlock*)executing_803865F8)->currTransferSize = 0;
            fn_8013C04C(0, fn_8013E0B8);
            return;
        }
        ((DVDCommandBlock*)executing_803865F8)->currTransferSize = 1;
        fn_8013BFB4(0, block->length, block->offset, fn_8013E0B8);
        return;
    case DVD_COMMAND_CANCELSTREAM:
        __DIRegs[1] = __DIRegs[1];
        fn_8013BFB4(0x10000, 0U, 0U, fn_8013E0B8);
        return;
    case DVD_COMMAND_STOP_STREAM_AT_END:
        __DIRegs[1] = __DIRegs[1];
        lbl_8038660C = 1;
        fn_8013BFB4(0, 0U, 0U, fn_8013E0B8);
        return;
    case DVD_COMMAND_REQUEST_AUDIO_ERROR:
        __DIRegs[1] = __DIRegs[1];
        fn_8013C04C(0, fn_8013E0B8);
        return;
    case DVD_COMMAND_REQUEST_PLAY_ADDR:
        __DIRegs[1] = __DIRegs[1];
        fn_8013C04C(0x10000, fn_8013E0B8);
        return;
    case DVD_COMMAND_REQUEST_START_ADDR:
        __DIRegs[1] = __DIRegs[1];
        fn_8013C04C(0x20000, fn_8013E0B8);
        return;
    case DVD_COMMAND_REQUEST_LENGTH:
        __DIRegs[1] = __DIRegs[1];
        fn_8013C04C(0x30000, fn_8013E0B8);
        return;
    case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
        __DIRegs[1] = __DIRegs[1];
        fn_8013C0D8(block->offset, block->length, fn_8013E0B8);
        return;
    case DVD_COMMAND_INQUIRY:
        __DIRegs[1] = __DIRegs[1];
        block->currTransferSize = 0x20;
        fn_8013BF18(block->addr, fn_8013E0B8);
        return;
    case DVD_COMMAND_UNK_16:
        __DIRegs[1] = __DIRegs[1];
        DVDLowStopMotor(fn_8013E0B8);
        return;
    default:
        lbl_803857F8(block, fn_8013E0B8);
        return;
    }
}

static void fn_8013E0B8(u32 intType) {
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

        lbl_8038662C = 0;

        if (CurrCommand_80386614 == DVD_COMMAND_BS_CHANGE_DISK) {
            ResetRequired_80386630 = 1;
        }

        if (CheckCancel(7) == FALSE) {
            ((DVDCommandBlock*)executing_803865F8)->state = DVD_STATE_MOTOR_STOPPED;
            stateMotorStopped();
        }
        return;
    }

    if (IsDmaCommand(CurrCommand_80386614)) {
        ((DVDCommandBlock*)executing_803865F8)->transferredSize += ((DVDCommandBlock*)executing_803865F8)->currTransferSize - __DIRegs[6];
    }

    if (intType & 8) {
        lbl_80386618 = 0;
        finished = (DVDCommandBlock*)executing_803865F8;
        executing_803865F8 = &DummyCommandBlock_802DE6C0;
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
        lbl_8038662C = 0;

        if (CurrCommand_80386614 == 0x10) {
            MotorState_80386638 = 1;
            finished = (DVDCommandBlock*)executing_803865F8;
            executing_803865F8 = &DummyCommandBlock_802DE6C0;
            finished->state = 0;

            if (finished->callback != 0) {
                (*finished->callback)(0, finished);
            }

            stateReady_8013DA90();
            return;
        }

        if (CheckCancel(0) != FALSE) {
            return;
        }

        if (IsDmaCommand(CurrCommand_80386614)) {
            if (((DVDCommandBlock*)executing_803865F8)->transferredSize != ((DVDCommandBlock*)executing_803865F8)->length) {
                stateBusy_8013DD78((DVDCommandBlock*)executing_803865F8);
                return;
            }

            finished = (DVDCommandBlock*)executing_803865F8;
            executing_803865F8 = &DummyCommandBlock_802DE6C0;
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

            finished = (DVDCommandBlock*)executing_803865F8;
            executing_803865F8 = &DummyCommandBlock_802DE6C0;
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(result, finished);
            }

            stateReady_8013DA90();
            return;
        } else if (CurrCommand_80386614 == DVD_COMMAND_INITSTREAM) {
            if (((DVDCommandBlock*)executing_803865F8)->currTransferSize == 0) {
                if (__DIRegs[8] & 1) {
                    finished = (DVDCommandBlock*)executing_803865F8;
                    executing_803865F8 = &DummyCommandBlock_802DE6C0;
                    finished->state = DVD_STATE_IGNORED;
                    if (finished->callback) {
                        finished->callback(-2, finished);
                    }
                    stateReady_8013DA90();
                    return;
                }

                lbl_8038660C = 0;
                ((DVDCommandBlock*)executing_803865F8)->currTransferSize = 1;
                fn_8013BFB4(0, ((DVDCommandBlock*)executing_803865F8)->length, ((DVDCommandBlock*)executing_803865F8)->offset, fn_8013E0B8);
                return;
            }

            finished = (DVDCommandBlock*)executing_803865F8;
            executing_803865F8 = &DummyCommandBlock_802DE6C0;
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(0, finished);
            }

            stateReady_8013DA90();
            return;
        } else {
            finished = (DVDCommandBlock*)executing_803865F8;
            executing_803865F8 = &DummyCommandBlock_802DE6C0;
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(0, finished);
            }

            stateReady_8013DA90();
            return;
        }
    } else {
        if (CurrCommand_80386614 == 14) {
            stateError(0x01234567);
            return;
        }

        if ((CurrCommand_80386614 == 1 || CurrCommand_80386614 == 4 || CurrCommand_80386614 == 5 || CurrCommand_80386614 == 14)
            && (((DVDCommandBlock*)executing_803865F8)->transferredSize == ((DVDCommandBlock*)executing_803865F8)->length)) {

            if (CheckCancel(0)) {
                return;
            }
            finished = (DVDCommandBlock*)executing_803865F8;
            executing_803865F8 = &DummyCommandBlock_802DE6C0;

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

int fn_8013E710(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback, s32 prio) {
    int idle;

    block->command = DVD_COMMAND_READ;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(prio, block);
    return idle;
}

int fn_8013E7EC(DVDCommandBlock* block, s32 offset, DVDCBCallback callback, s32 prio) {
    int idle;

    block->command = DVD_COMMAND_SEEK;
    block->offset = offset;
    block->callback = callback;

    idle = issueCommand(prio, block);
    return idle;
}

int fn_8013E8B8(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback) {
    int idle;

    block->command = DVD_COMMAND_BSREAD;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

int DVDReadDiskID(DVDCommandBlock* block, DVDDiskID* diskID, DVDCBCallback callback) {
    int idle;

    block->command = DVD_COMMAND_READID;
    block->addr = diskID;
    block->length = 0x20;
    block->offset = 0;
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

int fn_8013EA5C(DVDCommandBlock* block, DVDCBCallback callback) {
    int idle;

    block->command = DVD_COMMAND_CANCELSTREAM;
    block->callback = callback;

    idle = issueCommand(1, block);
    return idle;
}

int DVDInquiryAsync(DVDCommandBlock* block, DVDDriveInfo* info, DVDCBCallback callback) {
    int idle;

    block->command = DVD_COMMAND_INQUIRY;
    block->addr = info;
    block->length = 0x20;
    block->transferredSize = 0;
    block->callback = callback;
    idle = issueCommand(2, block);
    return idle;
}

void DVDReset(void) {
    DVDLowReset();
    __DIRegs[0] = 0x2A;
    __DIRegs[1] = __DIRegs[1];
    ResetRequired_80386630 = 0;
    ResumeFromHere_80386620 = 0;
}
