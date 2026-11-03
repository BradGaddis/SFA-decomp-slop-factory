#include <dolphin.h>

extern s32 autoInvalidation_803857F4;
extern u32 executing_803865F8;
extern s32 PauseFlag_80386604;
void stateReady_8013DA90(void);
u32 __DVDPushWaitingQueue(s32, DVDCommandBlock *);

static inline int issueCommand(s32 prio, DVDCommandBlock *block) {
    BOOL level;
    int result;
    if (autoInvalidation_803857F4 != 0
        && (block->command == DVD_COMMAND_READ || block->command == DVD_COMMAND_BSREAD
            || block->command == DVD_COMMAND_READID
            || block->command == DVD_COMMAND_INQUIRY)) {
        DCInvalidateRange(block->addr, block->length);
    }
    level = OSDisableInterrupts();
    block->state = DVD_STATE_WAITING;
    result = __DVDPushWaitingQueue(prio, block);
    if (executing_803865F8 == 0 && PauseFlag_80386604 == 0) {
        stateReady_8013DA90();
    }
    OSRestoreInterrupts(level);
    return result;
}

int DVDInquiryAsync(DVDCommandBlock *block, DVDDriveInfo *info, DVDCBCallback callback) {
    int idle;

    block->command = DVD_COMMAND_INQUIRY;
    block->addr = info;
    block->length = 0x20;
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}
