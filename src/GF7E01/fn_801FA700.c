#include "types.h"

s32 fn_801FA700(u32 arg0, u32 arg1) {
    const u8 *p = (const u8 *) arg0;
    const u8 *q = (const u8 *) arg1;
    u32 c1;
    u32 c2;
    s32 d;
    u32 w1;
    u32 w2;
    u32 align1;
    u32 align2;
    u32 n;
    u32 e1;
    u32 e2;

    c1 = *p;
    c2 = *q;
    d = (s32) (c1 - c2);
    if (d != 0) {
        return d;
    }
    align2 = arg1 & 3;
    if (align2 != (align1 = arg0 & 3)) {
        goto byte_tail;
    }
    if (align1 == 0) {
        goto word_compare;
    }
    if (c1 == 0) {
        return 0;
    }
    for (n = 3 - align1; n != 0; n--) {
        c1 = *++p;
        c2 = *++q;
        d = (s32) (c1 - c2);
        if (d != 0) {
            return d;
        }
        if (c1 == 0) {
            return 0;
        }
    }
    p++;
    q++;
word_compare:
    w1 = *(const u32 *) p;
    w2 = *(const u32 *) q;
    if (((w1 - 0x01010101) & 0x80808080) != 0) {
        goto tail;
    }
    while (w1 == w2) {
        p += 4;
        q += 4;
        w1 = *(const u32 *) p;
        w2 = *(const u32 *) q;
        if (((w1 - 0x01010101) & 0x80808080) != 0) {
            goto tail;
        }
    }
    if (w1 > w2) {
        return 1;
    }
    return -1;
tail:
    c1 = *p;
    c2 = *q;
    d = (s32) (c1 - c2);
    if (d != 0) {
        return d;
    }
byte_tail:
    if (c1 == 0) {
        return 0;
    }
    for (;;) {
        e1 = *++p;
        e2 = *++q;
        d = (s32) (e1 - e2);
        if (d != 0) {
            return d;
        }
        if (e1 == 0) {
            return 0;
        }
    }
}
