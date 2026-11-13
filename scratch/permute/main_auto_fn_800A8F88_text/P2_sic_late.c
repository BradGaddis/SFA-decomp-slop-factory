#include "types.h"
typedef struct { u8 pad[4]; u32 count; u32 stride; } Unk;
extern s32 fn_801FA700(void*, void*);
s32 fn_800A8F88(Unk* arg0, void* arg1) {
    u32 stride;
    u32 i;
    u32 count;
    count = arg0->count;
    stride = arg0->stride * 4 + 0x10;
    for (i = 0; i < count; i++) {
        u8* p;
        if (i < count) { p = (u8*)arg0 + i * stride + 0x10; } else { p = 0; }
        if (fn_801FA700(arg1, p) == 0) return i;
    }
    return -1;
}