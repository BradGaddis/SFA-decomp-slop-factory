#include "types.h"

extern s32 DBVerbose;
extern s32 __DBInterface;
extern u32 __DBExceptionDestination();

void DBInit(void) {
    __DBInterface = 0x80000040;
    *(u32 *) 0x80000048 = (u32) __DBExceptionDestination + 0x80000000;
    DBVerbose = 1;
}
