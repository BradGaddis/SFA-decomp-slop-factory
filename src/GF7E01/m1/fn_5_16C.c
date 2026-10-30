#include "types.h"

__declspec(section ".data") extern u8 lbl_802B2900;

extern void *fn_8015FFD4(u32);
extern void *fn_8003D1D4(void *, void *, s32, u32);
extern void fn_5_230(void);
extern void fn_5_204(void);

void *fn_5_16C(void *arg) {
    void *p;
    u8 *q;

    p = fn_8015FFD4(0x22EC);
    if (p == NULL) {
        return NULL;
    }
    q = fn_8003D1D4(&lbl_802B2900, arg, -1, 0x400);
    if (q != NULL) {
        *(u32 *)(q + 0x20) = (u32)fn_5_230;
        *(u32 *)(q + 0x28) = (u32)fn_5_204;
        *(u32 *)(q + 0x38) = (u32)p;
        *(u32 *)(q + 0x3C) = 0x22EC;
        *(u32 *)(q + 0x9C) = 0;
        *(u32 *)(q + 0x34) = 0;
    }
    return q;
}
