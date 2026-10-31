/* DVDCheckDisk -- DVDCheckDisk (dvd.c) 0x8013F0D8..0x8013F1D0 */
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

#define TRUE 1
#define FALSE 0

typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCBCallback)(s32 result, DVDCommandBlock* block);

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

#define AT_ADDRESS(addr) : (addr)
volatile u32 __DIRegs[] AT_ADDRESS(0xCC006000);

extern volatile DVDCommandBlock* executing_803865F8;
extern DVDCommandBlock DummyCommandBlock_802DE6C0;
extern volatile int FatalErrorFlag_80386610;
extern volatile int PausingFlag_80386608;
extern volatile u32 ResumeFromHere_80386620;

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL level);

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

BOOL DVDCheckDisk(void) {
    BOOL enabled;
    s32 retVal;
    s32 state;
    u32 coverReg;

    enabled = OSDisableInterrupts();

    if (FatalErrorFlag_80386610) {
        state = -1;
    } else if (PausingFlag_80386608) {
        state = 8;
    } else {
        if (executing_803865F8 == 0) {
            state = 0;
        } else if (executing_803865F8 == &DummyCommandBlock_802DE6C0) {
            state = 0;
        } else {
            state = ((DVDCommandBlock*)executing_803865F8)->state;
        }
    }

    switch (state) {
    case DVD_STATE_BUSY:
    case DVD_STATE_IGNORED:
    case DVD_STATE_CANCELED:
    case DVD_STATE_WAITING:
        retVal = TRUE;
        break;
    case DVD_STATE_FATAL_ERROR:
    case DVD_STATE_RETRY:
    case DVD_STATE_MOTOR_STOPPED:
    case DVD_STATE_COVER_CLOSED:
    case DVD_STATE_NO_DISK:
    case DVD_STATE_COVER_OPEN:
    case DVD_STATE_WRONG_DISK:
        retVal = FALSE;
        break;
    case DVD_STATE_END:
    case DVD_STATE_PAUSING:
        coverReg = __DIRegs[1];
        if (((coverReg >> 2) & 1) || (coverReg & 1)) {
            retVal = FALSE;
        } else if (ResumeFromHere_80386620 != 0) {
            retVal = FALSE;
        } else {
            retVal = TRUE;
        }
        break;
    }

    OSRestoreInterrupts(enabled);
    return retVal;
}
