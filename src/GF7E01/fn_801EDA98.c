#include "types.h"

extern M2C_UNK ARGetDMAStatus(void);
extern M2C_UNK fn_80144394(void);
extern M2C_UNK __ARClearInterrupt(void);
extern s32 fn_80144064(u32, u32, u32, u32);

void fn_801EDA98(register u32 arg0, u32 arg1, u32 *arg2) {
    register u32 off;
    register u32 base;
    register u32 n;
    register u32 i;
    u32 align;
    u32 r29;
    u32 r30;
    u32 r3;
    u32 first_result;

    base = arg0;
    if (arg1 < 0x4000U) {
        return;
    }
    align = *arg2;
    r3 = arg1 + align;
    if (r3 > 0x08000000U) {
        return;
    }
    r30 = arg1 & ~0x1FU;
    r29 = (align + (arg1 & 0x1FU) + 0x1FU) & ~0x1FU;
    off = 0;
    n = (r29 + 0x1FU) >> 5U;
    if ((s32)n > 0) {
        for (i = (n >> 3U); i != 0U; i--) {
            asm { dcbi off, base }
            off += 0x20;
            asm { dcbi off, base }
            off += 0x20;
            asm { dcbi off, base }
            off += 0x20;
            asm { dcbi off, base }
            off += 0x20;
            asm { dcbi off, base }
            off += 0x20;
            asm { dcbi off, base }
            off += 0x20;
            asm { dcbi off, base }
            off += 0x20;
            asm { dcbi off, base }
            off += 0x20;
        }
        n &= 7U;
        if (n != 0U) {
            for (i = n; i != 0U; i--) {
                asm { dcbi off, base }
                off += 0x20;
            }
        }
    }
    while (ARGetDMAStatus() != 0) {
    }
    first_result = fn_80144394();
    __ARClearInterrupt();
    fn_80144064(1U, base, r30, first_result);
    do {
        r3 = fn_80144394();
    } while ((u16) r3 == 0);
    if ((u16) first_result == 0) {
        __ARClearInterrupt();
    }
    asm { lwz r28, 16(r1) }
}