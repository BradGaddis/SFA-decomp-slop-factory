#include "types.h"

extern s32 fn_801DA92C(u8 *, s32);
extern void fn_801DA8A4(void *, s32, s32);
extern u32 fn_801DA8B0(void *, u32, s32 *);
extern s32 fn_801D946C(void *, s32);
extern void fn_801D950C(void *, s32, s32);
extern s32 fn_801A2184(u8 *, s32, s32 *);
extern s32 fn_801A2004(void *, s32, s32);
extern void fn_801CB9E8(void);

void fn_801CB768(u8 *arg0, u8 *arg1, s32 arg2, s32 *arg3)
{
    s32 sp10;
    s32 spC;
    s32 sp8;
    u8 *base;
    u8 *v;
    s32 off;
    s32 len;
    s32 res;
    s32 t;
    s32 total;
    s32 amt;
    s32 cnt;
    u8 *p;
    s32 flag;
    u32 q;
    s32 diff;
    s32 unit;
    s32 got;
    s32 x;

    p = arg0 + 0xD28;
    *arg3 = 0;
    q = *(u32 *) (arg0 + 0x34C8);
    base = *(u8 **) (arg0 + 0x1FFC);
    if (q == 0) {
        v = (u8 *) q;
    } else if (*(s32 *) (base + 0x40) > 0) {
        v = NULL;
    } else {
        v = (u8 *) (q + 0xD0C);
    }
    if (v == NULL) {
        flag = -1;
    } else {
        off = *(s32 *) (v + 0xC);
        flag = 0;
        len = *(s32 *) (v + 0x10);
    }
    if (flag != 0) {
        *(void **) (base + 0x3C) = (void *) fn_801CB9E8;
        return;
    }
    res = fn_801DA92C(p, len);
    if (res < 0) {
        return;
    }
    if (fn_801D946C(arg0, 5) == 0) {
        fn_801DA8A4(p, res, len);
        *(void **) (base + 0x3C) = (void *) fn_801CB9E8;
        return;
    }
    t = fn_801DA8B0(p, len, &spC);
    if (t < 0) {
        return;
    }
    fn_801DA8A4(p, t, len);
    total = 0;
    diff = (t - res) - *(s32 *) (base + 0x38);
    if (diff >= 0) {
        flag = 0;
        amt = ((diff / 32) * off) * 0x12;
        if (amt > 0) {
            unit = off * 0x12;
            t = amt;
            x = off * (arg2 / unit) * 0x12;
            if (x < amt) {
                t = x;
            }
            p = arg1;
            flag = 0;
            cnt = 0;
            while (cnt < t) {
                if (fn_801A2184(p, 0x12, &sp8) != 0) {
                    flag = 1;
                    break;
                }
                p += 0x12;
                cnt += 0x12;
            }
            total = cnt;
            amt -= t;
            *(s32 *) (base + 0x38) += (cnt / unit) << 5;
        }
        if (amt <= 0 && spC != 0) {
            *(void **) (base + 0x3C) = (void *) fn_801CB9E8;
            flag = fn_801A2184(arg1, arg2, &sp10);
        }
    } else if (spC != 0) {
        x = ((-diff) / 32) << 5;
        if (x > 0) {
            got = fn_801A2004(*(void **) (*(u32 *) (arg0 + 0x1FFC)), off, x);
            x -= got;
            *(s32 *) (base + 0x38) -= got;
        }
        if (x <= 0) {
            *(void **) (base + 0x3C) = (void *) fn_801CB9E8;
        }
    }
    if (flag != 0) {
        fn_801D950C(arg0, 6, 0);
    }
    *arg3 = total;
    *(s64 *) (arg0 + 0x9C0) += total;
}
