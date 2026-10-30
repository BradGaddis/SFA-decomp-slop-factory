#include "types.h"
typedef struct { u32 pad0; u8* f4; u32 pad8, padC; u8* f10; } T;
u32 fn_800D78B8(T* t) {
    u32 f1; u8* p; u32 f2;
    p = t->f4; f1 = f2 = 0;
    if (!(*(u8*)(p + 0x46) & 4) && !(*(u16*)(p + 0x44) & 0x4000)) f1 = 1;
    if ((u8)f1) {
        u8* q = t->f10;
        if (!(*(u16*)(q + 0xa) & 0x10)) f2 = 1;
    }
    return (u8)f2;
}
