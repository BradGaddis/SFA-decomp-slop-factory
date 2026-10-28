#include "types.h"

extern void **InterruptHandlerTable_803864F0;

void *__OSSetInterruptHandler(s16 interrupt, void *handler) {
    void *oldHandler;

    oldHandler = InterruptHandlerTable_803864F0[interrupt];
    InterruptHandlerTable_803864F0[interrupt] = handler;
    return oldHandler;
}
