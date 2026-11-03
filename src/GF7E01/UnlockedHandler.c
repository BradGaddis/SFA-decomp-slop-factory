#include "types.h"

extern void EXIGetID(u32, u32, u64 *);

void UnlockedHandler_80138A64(u32 arg0) {
    u64 sp10;

    EXIGetID(arg0, 0U, &sp10);
}
