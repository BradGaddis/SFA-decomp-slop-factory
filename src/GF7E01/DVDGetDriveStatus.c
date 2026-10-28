#include <dolphin.h>

extern s32 FatalErrorFlag_80386610;
extern s32 PausingFlag_80386608;
extern DVDCommandBlock *executing_803865F8;
extern u8 DummyCommandBlock_802DE6C0[];

#define FatalErrorFlag FatalErrorFlag_80386610
#define PausingFlag PausingFlag_80386608
#define executing executing_803865F8
#define DummyCommandBlock DummyCommandBlock_802DE6C0

static inline s32 DVDGetCommandBlockStatus(const DVDCommandBlock *block) {
    u32 enabled;
    s32 retVal;

    enabled = OSDisableInterrupts();
    retVal = block->state;
    if (retVal == DVD_STATE_COVER_CLOSED) {
        retVal = DVD_STATE_BUSY;
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}

s32 DVDGetDriveStatus(void) {
    BOOL enabled;
    s32 retVal;

    enabled = OSDisableInterrupts();
    if (FatalErrorFlag != FALSE) {
        retVal = DVD_STATE_FATAL_ERROR;
    } else if (PausingFlag != FALSE) {
        retVal = DVD_STATE_PAUSING;
    } else if (executing == NULL) {
        retVal = DVD_STATE_END;
    } else if (executing == (DVDCommandBlock *) DummyCommandBlock) {
        retVal = DVD_STATE_END;
    } else {
        retVal = DVDGetCommandBlockStatus(executing);
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}
