#include "types.h"
typedef struct { u8 pad[4]; u32 count; u32 stride; } Unk;
extern s32 fn_801FA700(void*, void*);
s32 fn_800A8F88(Unk* arg0, void* arg1) {
    u32 i = 0; u32 count = arg0->count; u32 limit = arg0->count; u32 stride = arg0->stride * 4 + 0x10;
    while (i < count) {
        u8* p;
        if (i >= limit) { p = 0; } else { p = (u8*)arg0 + i * stride + 0x10; }
        if (fn_801FA700(arg1, p) == 0) return i;
        i++;
    }
    return -1;
}