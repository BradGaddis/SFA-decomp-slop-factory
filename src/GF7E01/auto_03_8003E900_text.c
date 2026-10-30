#include "types.h"

extern u8 lbl_802B2B00[];

void* fn_8003E900(s32 idx, u32 i) {
    u32 p;

    if (idx < 5) {
        p = *(u32*)(lbl_802B2B00 + idx * 4);
        if (p != 0 && *(u32*)(p + 0x170) > i) {
            return *(void**)(p + 0x1D4 + i * 4);
        }
    }
    return NULL;
}

void* fn_8003E944(s32 idx) {
    if (idx < 5) {
        return *(void**)(lbl_802B2B00 + idx * 4);
    }
    return NULL;
}
