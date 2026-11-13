#include "types.h"

extern s32 fn_801CDFF0(void *);
extern void fn_801CB5F4(void);
extern u8 lbl_8021A360[];
extern int memcmp(const void *, const void *, unsigned long);

void fn_801CB4C4(u8 * __restrict arg0, u8 * __restrict arg1, s32 arg2, s32 * __restrict arg3) {
    u8 *self = arg0;
    u8 *base;
    u8 *v;
    u8 *p2;
    u32 q2;
    s32 lim;
    s32 i;
    s32 off;
    s32 ok;

    *arg3 = 0;
    base = (u8 *) (*(u32 *) (self + 0x1FFC));
    if (fn_801CDFF0(self) >= 0x6C) {
        *(void **) (base + 0x3C) = (void *) fn_801CB5F4;
        return;
    }
    lim = arg2 - 0x12;
    i = 0;
    while (i < lim) {
        if (memcmp(arg1, lbl_8021A360, 0x12) != 0) {
            *(void **) (base + 0x3C) = (void *) fn_801CB5F4;
            break;
        }
        arg1 += 0x12;
        i += 0x12;
    }
    *arg3 = i;
    *(s64 *) (self + 0x9C0) += i;
    q2 = *(u32 *) (self + 0x34C8);
    p2 = (u8 *) (*(u32 *) (self + 0x1FFC));
    if (q2 == 0) {
        v = NULL;
    } else if (*(s32 *) (p2 + 0x40) > 0) {
        v = NULL;
    } else {
        v = (u8 *) (q2 + 0xD0C);
    }
    if (v != NULL) {
        off = *(s32 *) (v + 0xC);
        ok = 0;
    } else {
        ok = -1;
    }
    if (ok != 0) {
        return;
    }
    *(u32 *) (base + 0x38) += (i / (off * 0x12)) << 5;
}
