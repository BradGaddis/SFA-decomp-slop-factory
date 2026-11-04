#include "types.h"

typedef struct DVDQueue_802DE718 {
    void* next;
    void* prev;
} DVDQueue_802DE718;

extern DVDQueue_802DE718 WaitingQueue_802DE718[];

BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL level);

BOOL __DVDCheckWaitingQueue(void) {
    BOOL enabled;
    u32 i;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        if (WaitingQueue_802DE718[i].next != &WaitingQueue_802DE718[i]) {
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }
    OSRestoreInterrupts(enabled);
    return FALSE;
}
