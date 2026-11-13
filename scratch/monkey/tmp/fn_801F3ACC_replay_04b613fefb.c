#include "types.h"

extern void fn_801F3C70(void *);

void fn_801F3ACC(u8 *arg0, u8 *arg1, u32 arg2, u32 arg3) {
    s16 cnt;
    s32 r6;
    s32 r0;
    s32 i;
    s32 n;
    u8 *p;
    u8 *base;
    u8 *q;
    u8 *w;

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
                n = (s32)((arg1 + (*(u8 *)(arg1 + 4) + 5)) - w);
                do {
                    if (*w != 0) {
                        r0 = 1;
                        goto store;
                    }
                    w++;
                } while (--n);
            }
            if (*(u8 *)(p + 4) & 1) {
                r0 = 1;
            } else {
                r0 = -1;
            }
        }
    store:
        *(u8 *)(arg1 + 4) = (u8)cnt;
        if (r0 >= 0) {
            base = arg1 + 5;
            q = base + (r6 - 1);
            for (;;) {
                u8 v = *q;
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
        *(u8 *)(arg1 + 4) = c + 1;
        *(u8 *)((u32)arg1 + (u32)(c + 5)) = 0;
    }
    *(s16 *)(arg1 + 2) = *(s16 *)(arg1 + 2) - (*(u8 *)(arg1 + 4) - 1);
    for (i = 0; i < (s32)*(u8 *)(arg1 + 4); i++) {
        *(u8 *)((u32)arg1 + (u32)(i + 5)) = *(u8 *)((u32)arg1 + (u32)(i + 5)) + 0x30;
    }
}
