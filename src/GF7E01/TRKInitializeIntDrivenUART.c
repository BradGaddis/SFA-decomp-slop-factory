#include "types.h"

extern u32 gDBCommTable[];
extern void TRKEXICallBack();

s32 TRKInitializeIntDrivenUART(u32 a, u32 b, u32 c, u32 d) {
    ((s32 (*)(u32, void *))gDBCommTable[0])(d, TRKEXICallBack);
    ((void (*)(void *))gDBCommTable[6])(gDBCommTable);
    return 0;
}
