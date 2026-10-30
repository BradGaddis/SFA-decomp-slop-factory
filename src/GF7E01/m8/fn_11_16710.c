#include "types.h"

extern u8 lbl_802B2900[];
extern void* fn_8003D1D4(void* pool, void* name, s32 a, u32 size);
extern void fn_11_161EC(void* a, void* b);
void* fn_11_16710(void* a, void* b) {
    void* p = fn_8003D1D4(lbl_802B2900, a, -1, 0x400);
    if (p != 0) fn_11_161EC(p, b);
    return p;
}
