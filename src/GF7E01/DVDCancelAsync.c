/* DVDCancelAsync -- DVDCancelAsync (dvd.c) 0x8013ED84..0x8013F000 */
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

#define TRUE 1
#define FALSE 0

typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCBCallback)(s32 result, DVDCommandBlock* block);
typedef void (*DVDLowCallback)(u32);

struct DVDCommandBlock {
    DVDCommandBlock* next;
    DVDCommandBlock* prev;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void* addr;
    u32 currTransferSize;
    u32 transferredSize;
    void* id;
    DVDCBCallback callback;
    void* userData;
};

extern volatile DVDCommandBlock* executing_803865F8;
extern DVDCommandBlock DummyCommandBlock_802DE6C0;
extern volatile u32 lbl_80386618;               /* Canceling */
extern void (*lbl_8038661C)(s32, DVDCommandBlock*); /* CancelCallback */
extern volatile u32 ResumeFromHere_80386620;

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL level);
extern int fn_8013C230(void);                   /* DVDLowBreak */
extern DVDLowCallback fn_8013C244(void);        /* DVDLowClearCallback */
extern void fn_8013F4BC(DVDCommandBlock* block); /* __DVDDequeueWaitingQueue */
extern void cbForStateMotorStopped_8013D9A4(u32 intType);
extern void stateReady_8013DA90(void);

#define DVD_STATE_FATAL_ERROR   -1
#define DVD_STATE_END            0
#define DVD_STATE_BUSY           1
#define DVD_STATE_WAITING        2
#define DVD_STATE_COVER_CLOSED   3
#define DVD_STATE_NO_DISK        4
#define DVD_STATE_COVER_OPEN     5
#define DVD_STATE_WRONG_DISK     6
#define DVD_STATE_MOTOR_STOPPED  7
#define DVD_STATE_PAUSING        8
#define DVD_STATE_IGNORED        9
#define DVD_STATE_CANCELED       10
#define DVD_STATE_RETRY          11

#define DVD_COMMAND_READ                 1
#define DVD_COMMAND_READID               5
#define DVD_COMMAND_BSREAD               4
#define DVD_COMMAND_AUDIO_BUFFER_CONFIG  13
#define DVD_COMMAND_BS_CHANGE_DISK       15

BOOL DVDCancelAsync(DVDCommandBlock* block, DVDCBCallback callback) {
    BOOL enabled;
    DVDLowCallback old;
    DVDCommandBlock* finished;

    enabled = OSDisableInterrupts();

    switch (block->state) {
    case DVD_STATE_FATAL_ERROR:
    case DVD_STATE_END:
    case DVD_STATE_CANCELED:
        if (callback) {
            (*callback)(0, block);
        }
        break;
    case DVD_STATE_BUSY:
        if (lbl_80386618) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }

        lbl_80386618 = TRUE;
        lbl_8038661C = callback;
        if (block->command == DVD_COMMAND_BSREAD || block->command == DVD_COMMAND_READ) {
            fn_8013C230();
        }
        break;
    case DVD_STATE_WAITING:
        fn_8013F4BC(block);
        block->state = DVD_STATE_CANCELED;

        if (block->callback) {
            (block->callback)(-3, block);
        }

        if (callback) {
            (*callback)(0, block);
        }
        break;
    case DVD_STATE_COVER_CLOSED:
        switch (block->command) {
        case DVD_COMMAND_READID:
        case DVD_COMMAND_BSREAD:
        case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
        case DVD_COMMAND_BS_CHANGE_DISK:
            if (callback) {
                (*callback)(0, block);
            }
            break;

        default:
            if (lbl_80386618) {
                OSRestoreInterrupts(enabled);
                return FALSE;
            }
            lbl_80386618 = TRUE;
            lbl_8038661C = callback;
            break;
        }
        break;
    case DVD_STATE_NO_DISK:
    case DVD_STATE_COVER_OPEN:
    case DVD_STATE_WRONG_DISK:
    case DVD_STATE_MOTOR_STOPPED:
    case DVD_STATE_RETRY:
        old = fn_8013C244();

        if (old != cbForStateMotorStopped_8013D9A4) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }

        if (block->state == DVD_STATE_NO_DISK) {
            ResumeFromHere_80386620 = 3;
        }
        if (block->state == DVD_STATE_COVER_OPEN) {
            ResumeFromHere_80386620 = 4;
        }
        if (block->state == DVD_STATE_WRONG_DISK) {
            ResumeFromHere_80386620 = 1;
        }
        if (block->state == DVD_STATE_RETRY) {
            ResumeFromHere_80386620 = 2;
        }
        if (block->state == DVD_STATE_MOTOR_STOPPED) {
            ResumeFromHere_80386620 = 7;
        }

        finished = (DVDCommandBlock*)executing_803865F8;
        executing_803865F8 = &DummyCommandBlock_802DE6C0;

        block->state = DVD_STATE_CANCELED;
        if (block->callback) {
            (block->callback)(-3, block);
        }

        if (callback) {
            (callback)(0, block);
        }
        stateReady_8013DA90();
        break;
    }

    OSRestoreInterrupts(enabled);
    return TRUE;
}
