#include "types.h"

extern void fn_801CEA24(void *);
extern void fn_801CEA04(void *);

s32 fn_801D6208(u8 * __restrict arg0, s32 * __restrict arg1) {
    u8 *self = arg0;
    u8 sp8[8];
    u8 *base;
    u8 *best;
    u8 *it;
    s32 count;
    s32 i;
    s32 better;
    s32 a;
    s32 b;
    s32 t;

    fn_801CEA24(sp8);
    base = *(u8 **)(self + 0x1FB8);
    best = 0;
    count = 0;
    it = base + 0x180;
    *arg1 = 0;
    for (i = *(s32 *)(base + 0x178); i > 0; i--) {
        t = *(s32 *)(it + 0);
        if (t == 2 || t == 4) {
            count++;
            if (best == 0) {
                better = 1;
            } else {
                a = *(s32 *)(it + 0x48);
                b = *(s32 *)(best + 0x48);
                if (a < b) {
                    better = 1;
                } else if (a > b) {
                    better = 0;
                } else {
                    a = *(s32 *)(it + 0x8C);
                    b = *(s32 *)(best + 0x8C);
                    if (a < b) {
                        better = 1;
                    } else if (a > b) {
                        better = 0;
                    } else {
                        a = *(s32 *)(it + 0x88);
                        b = *(s32 *)(best + 0x88);
                        if (a < b) {
                            better = 1;
                        } else if (a > b) {
                            better = 0;
                        } else {
                            a = *(s32 *)(it + 0x6C);
                            b = *(s32 *)(best + 0x6C);
                            if (a - b > 0x200) {
                                better = 1;
                            } else if (b - a > 0x200) {
                                better = 0;
                            } else if (a < b) {
                                better = 1;
                            } else {
                                better = 0;
                            }
                        }
                    }
                }
            }
            if (better) {
                best = it;
            }
        }
        it += 0xE0;
    }
    if (count == 1) {
        if (*(s32 *)(base + 0x7C) != 0) {
            *arg1 = 1;
        } else if (*(s32 *)(base + 0x80) == 0) {
            best = 0;
        }
    }
    fn_801CEA04(sp8);
    return (s32) best;
}
