#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"

extern volatile int PauseFlag_80386604;
extern BOOL autoInvalidation_803857F4;
extern DVDCommandBlock* executing_803865F8;
int issueCommand(s32 prio, DVDCommandBlock* block);
void stateReady_8013DA90();

static inline int issueCommand(s32 prio, DVDCommandBlock* block);

static inline int issueCommand(s32 prio, DVDCommandBlock* block) {
    BOOL level;
    int result;

    if (autoInvalidation_803857F4 != 0 && (block->command == DVD_COMMAND_READ || block->command == DVD_COMMAND_BSREAD 
        || block->command == DVD_COMMAND_READID || block->command == DVD_COMMAND_INQUIRY)) {
        DCInvalidateRange(block->addr, block->length);
    }

    level = OSDisableInterrupts();
#if DEBUG
    if (executing_803865F8 == block || block->state == DVD_STATE_WAITING && __DVDIsBlockInWaitingQueue(block)) {
        ASSERTMSGLINE(2151, FALSE, "DVD library: Specified command block (or file info) is already in use\n");
    }
#endif

    block->state = DVD_STATE_WAITING;
    result = __DVDPushWaitingQueue(prio, block);
    if (executing_803865F8 == NULL && PauseFlag_80386604 == 0) {
        stateReady_8013DA90();
    }

    OSRestoreInterrupts(level);
    return result;
}

int fn_8013EA5C(DVDCommandBlock* block, DVDCBCallback callback) {
    int idle;

    block->command = DVD_COMMAND_CANCELSTREAM;
    block->callback = callback;
    idle = issueCommand(1, block);
    return idle;
}
