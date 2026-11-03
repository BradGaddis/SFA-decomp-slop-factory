#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"

void __DVDClearWaitingQueue(void);
extern struct {
    /* 0x00 */ DVDCommandBlock* next;
    /* 0x04 */ DVDCommandBlock* prev;
} WaitingQueue_802DE718[4];

void __DVDClearWaitingQueue(void) {
    u32 i;
    DVDCommandBlock* q;

    for(i = 0; i < 4; i++) {
        q = (DVDCommandBlock*)&WaitingQueue_802DE718[i].next;
        q->next = q;
        q->prev = q;
    }
}
