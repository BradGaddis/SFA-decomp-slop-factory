#include "types.h"

extern u8 lbl_802B2900[];
extern void* fn_8003D1D4(void* pool, void* name, s32 a, u32 size);
extern void fn_11_E778(void* p, void* b, void* c);
void* fn_11_E708(void* a, void* b, void* c) {
    void* p = fn_8003D1D4(lbl_802B2900, a, -1, 0x180);
    if (p != 0) fn_11_E778(p, b, c);
    return p;
}
