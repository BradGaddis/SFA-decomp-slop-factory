#include "types.h"

extern u8 *InterruptHandlerTable_803864F0;

void *__OSGetInterruptHandler(s16 idx) {
    return ((void **)InterruptHandlerTable_803864F0)[idx];
}
