#include "types.h"

extern "C" void *memcpy(void *dst, const void *src, u32 n);
extern "C" u8 lbl_80388A80;

extern "C" u32 fn_8009F654(u32 arg0, u8 *arg1, s32 arg2, u32 *arg3, u32 *arg4) {
    u8 *tp;
    const u8 *mp;
    s32 cur;
    s32 sub;
    s32 n;
    s32 sum;
    u32 ret;
    u32 p;

    tp = arg1;
    mp = &lbl_80388A80;
    if ((s8)*tp != (s8)*mp) {
        return 0;
    }
    if ((s8)*++tp != (s8)*++mp) {
        return 0;
    }
    if ((s8)*++tp != (s8)*++mp) {
        return 0;
    }
    if ((s8)*++tp != (s8)*++mp) {
        return 0;
    }

    p = (u32)arg1;
    n = 0;
    goto loop;
body:
    if (n == arg2) {
        goto after;
    }
    if (cur == 0) {
        return 0;
    }
    if ((u32)(cur + 0x10000) != 0xFFFF) {
        goto advance;
    }
    sub = *(s32 *)(p + 8);
    sum = n + sub;
    if ((u32)(sub + 0x10000) == 0xFFFF) {
        sum = n + 1;
    }
    n = sum;
    p += 0x20;
    goto loop;
advance:
    p += cur;
    n++;
loop:
    cur = *(s32 *)(p + 4);
    if (cur != 0) {
        goto body;
    }
after:
    if (n != arg2) {
        goto fail;
    }
    if ((u32)(cur + 0x10000) != 0xFFFF) {
        goto found;
    }
fail:
    return 0;
found:
    if (*(s32 *)(p + 8) == 0) {
        ret = 1;
    } else if (arg0 == 0) {
        if (*(s32 *)(p + 0x10) != 0) {
            ret = p;
        } else {
            ret = p + 0x20;
        }
    } else if (*(s32 *)(p + 0x10) != 0) {
        goto done;
    } else {
        ret = arg0;
        memcpy((void *)arg0, (void *)(p + 0x20), *(s32 *)(p + 8));
    }
done:
    if (arg3 != 0) {
        *arg3 = *(s32 *)(p + 8);
    }
    if (arg4 != 0) {
        *arg4 = *(s32 *)(p + 4);
    }
    return ret;
}
