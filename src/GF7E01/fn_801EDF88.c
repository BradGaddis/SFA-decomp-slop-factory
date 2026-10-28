#include "types.h"
typedef struct { u8 pad0[0x14]; s32 (*fn)(u32, u32); } T;
__declspec(section ".data") extern T gDBCommTable;
u32 fn_801EDF88(u32 arg0, u32 arg1) {
    s32 r = gDBCommTable.fn(arg0, arg1);
    return (u32) ((s32) (-r | r) >> 0x1F);
}
