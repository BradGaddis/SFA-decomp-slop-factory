#include "types.h"

typedef struct DVDQueue_802DE718 {
    void* next;  /* 0x0 */
    void* prev;  /* 0x4 */
} DVDQueue_802DE718;

__declspec(section ".data") extern DVDQueue_802DE718 WaitingQueue_802DE718[];

void __DVDClearWaitingQueue(void) {
    u32 i;
    DVDQueue_802DE718* q;

    for (i = 0; i < 4; i++) {
        q = &WaitingQueue_802DE718[i];
        q->next = q;
        q->prev = q;
    }
}
