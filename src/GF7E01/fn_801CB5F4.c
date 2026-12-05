#include "types.h"

extern s32 fn_801A2184(u8 *, s32, u32 *);
extern s32 fn_801A21B4(u8 *, s32, u32 *);
extern u32 fn_801CEB3C(u32, u32);
extern s32 fn_801CDFF0(void *);
extern void fn_801CB768(void);

void fn_801CB5F4(u8 *arg0, u8 *arg1, s32 arg2, s32 *arg3)
{
    u8 *base;
    u8 *lim;
    u8 *end;
    u8 *p;
    u8 *q;
    u8 *best;
    u32 sp8;
    u32 spC;
    u8 *besti;
    s32 found;
    s32 r;

    *arg3 = 0;
    base = (u8 *) (*(u32 *) (arg0 + 0x1FFC));
    if (arg2 < 0x120) {
        return;
    }
    if (fn_801A21B4(arg1, arg2, &spC) != 0) {
        r = spC;
    } else if (fn_801CDFF0(arg0) >= 0x6C) {
        r = 0;
    } else {
        found = 0;
        best = NULL;
        besti = NULL;
        end = arg1 + arg2;
        lim = arg1 + 0x24;
        for (p = arg1; p < lim; p += 2) {
            found = 0;
            for (q = p; q < end; q += 0x12) {
                if ((s8) *q < 0) {
                    found = 1;
                    if (fn_801A2184(q, 0x12, &sp8) != 0 && best < q) {
                        best = q;
                        besti = p;
                    }
                    break;
                }
            }
            if (found == 0) {
                break;
            }
        }
        if (found) {
            if (besti != 0) {
                p = besti;
            } else {
                fn_801CEB3C((u32) arg0, 0xFF000C0A);
                p = arg1;
            }
        }
        r = p - arg1;
    }
    *(void **) (base + 0x3C) = (void *) fn_801CB768;
    *arg3 = r;
    *(s64 *) (arg0 + 0x9C0) += r;
}
