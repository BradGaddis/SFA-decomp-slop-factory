#define gap_80134520 fn_80134520
/* OSMutex.c: shipped SDK source, reproduced as the retail object gap_80134520.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __OSUnlockAllMutex gap_80134520

#include <dolphin.h>
#include <dolphin/os.h>
#include "__os.h"

#define DEQUEUE_HEAD(mutex, queue, link)            \
do {                                            \
OSMutex* __next = mutex->link.next; \
if (__next == NULL) {                       \
(queue)->tail = 0;                      \
} else {                                    \
__next->link.prev = 0;                  \
}                                           \
(queue)->head = __next;                     \
} while(0);

void __OSUnlockAllMutex(OSThread* thread) {
    OSMutex* mutex;

    while (thread->queueMutex.head) {
        mutex = thread->queueMutex.head;
        DEQUEUE_HEAD(mutex, &thread->queueMutex, link);
        ASSERTLINE(229, mutex->thread == thread);
        mutex->count = 0;
        mutex->thread = 0;
        OSWakeupThread(&mutex->queue);
    }
}
