#include "types.h"

typedef s32 (*Fn2)(u32, u32);
typedef s32 (*Fn1)(u32);
typedef struct { u8 pad[0x10]; Fn2 f10; } DBCommTable;
typedef struct { u8 pad[0x10]; Fn1 g10; } DBCommTable1;

__declspec(section ".data") extern DBCommTable gDBCommTable;
__declspec(section ".data") extern DBCommTable1 gDBCommTable1;

u32 fn_801EDFC4(u32 arg0, u32 arg1) {
    s32 temp_r3 = gDBCommTable.f10(arg0, arg1);

    return (u32) ((s32) (-temp_r3 | temp_r3) >> 0x1F);
}
