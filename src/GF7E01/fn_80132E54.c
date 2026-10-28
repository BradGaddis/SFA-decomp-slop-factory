#include "types.h"

extern u8 *InterruptHandlerTable_803864F0;

void *fn_80132E54(s16 idx) {
    return ((void **)InterruptHandlerTable_803864F0)[idx];
}
