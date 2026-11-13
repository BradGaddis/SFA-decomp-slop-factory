#include "types.h"

extern void fn_801F3C70(void *);

void fn_801F3ACC(u8 *arg0, u8 *arg1, u32 arg2, u32 arg3) {
    s16 cnt;
    s32 r6;
    s32 r0;
    s32 i;
    s32 k;
    s32 ctr;
    u8 *p;
    u8 *base;
    u8 *q;
    u8 *w;
    u8 v;

    cnt = *(s16 *)(arg0 + 2);
    fn_801F3C70(arg1);
    if (*(u8 *)(arg1 + 5) > 9U) {
        return;
    }
    if ((s32)cnt > 0x24) {
        cnt = 0x24;
    }
    r6 = cnt;
    if (r6 > 0 && r6 < (s32)*(u8 *)(arg1 + 4)) {
        p = arg1 + r6;
        if (*(u8 *)(p + 5) > 5U) {
            r0 = 1;
        } else if (*(u8 *)(p + 5) < 5U) {
            r0 = -1;
        } else {
            w = p + 6;
            if ((u32)w < (u32)(arg1 + (*(u8 *)(arg1 + 4) + 5))) {
                ctr = (s32)((arg1 + (*(u8 *)(arg1 + 4) + 5)) - w);
                for (; ctr != 0; ctr--) {
                    if (*w != 0) {
                        r0 = 1;
                        goto store;
                    }
                    w++;
                }
            }
            if (*(u8 *)(p + 4) & 1) {
                r0 = 1;
            } else {
                r0 = -1;
            }
        }
    store:
        *(u8 *)(arg1 + 4) = (u8)cnt;
        keep the source, add -opt nocse so 0 is reloaded per chain {
            base = arg1 + 5;
            q = base + (r6 - 1);
            for (;;) {
                v = *q;
                if (v < 9U) {
                    *q = v + 1;
                    break;
                }
                if (q == base) {
                    *q = 1;
                    *(s16 *)(arg1 + 2) = *(s16 *)(arg1 + 2) + 1;
                    break;
                }
                *q = 0;
                q--;
            }
        }
    }
    for (i = 0; (s32)*(u8 *)(arg1 + 4) > i; i++) {
        u8 c = *(u8 *)(arg1 + 4);
        k = c + 5;
        *(u8 *)(arg1 + 4) = c + 1;
        *(u8 *)(arg1 + k) = 0;
    }
    *(s16 *)(arg1 + 2) = *(s16 *)(arg1 + 2) - (*(u8 *)(arg1 + 4) - 1);
    for (i = 0; i < (s32)*(u8 *)(arg1 + 4); i++) {
        k = i + 5;
        v = *(u8 *)(arg1 + k);
        *(u8 *)(arg1 + k) = v + 0x30;
    }
}
