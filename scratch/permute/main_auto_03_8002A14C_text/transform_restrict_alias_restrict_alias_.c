#include "types.h"
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

void fn_8002A14C(u8 * __restrict arg0) {
    u8 *self = arg0;
    u16 target;
    u16 idx;
    u32 base;
    u8 *e;
    s32 count;
    u16 *p;
    s32 found;
    u32 n;
    u32 ctr;

    target = *(u16 *)(self + 0x102);
    idx = *(u16 *)(self + 0xFE);
    base = M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C);
    if (base != 0) {
        e = (u8 *)(base + idx);
        count = e[0x38];
        if (count != 0) {
            p = (u16 *)(idx + base * 0x14 + 0x3E);
            for (found = 0; found < count; found++, p++) {
                if (*p == target) break;
            }
            if (found < count) {
                n = count - found;
                ctr = n >> 3;
                if (ctr != 0) {
                    do {
                        p[0] = p[1]; p[1] = p[2]; p[2] = p[3]; p[3] = p[4];
                        p[4] = p[5]; p[5] = p[6]; p[6] = p[7]; p[7] = p[8];
                        p += 8;
                    } while (--ctr);
                    n &= 7;
                    if (n != 0) goto rem;
                } else {
rem:                ctr = n;
                    do { *p = p[1]; p++; } while (--ctr);
                }
            }
            e[0x38] = e[0x38] - 1;
        }
    }
}
