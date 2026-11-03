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

int fn_8013E8B8(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback) {
    int idle;

    ASSERTMSGLINE(2272, block, "fn_8013E8B8(): null pointer is specified to command block address.");
    ASSERTMSGLINE(2273, addr, "fn_8013E8B8(): null pointer is specified to addr.");
    ASSERTMSGLINE(2275, !OFFSET(addr, 32), "fn_8013E8B8(): address must be aligned with 32 byte boundary.");
    ASSERTMSGLINE(2277, !(length & (32-1)), "fn_8013E8B8(): length must be a multiple of 32.");
    ASSERTMSGLINE(2279, !(offset & (4-1)), "fn_8013E8B8(): offset must be a multiple of 4.");
    
    block->command = DVD_COMMAND_BSREAD;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    ASSERTMSGLINE(2289, idle, "fn_8013E8B8(): command block is used for processing previous request.");
    return idle;
}
