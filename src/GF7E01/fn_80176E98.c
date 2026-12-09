#include "types.h"

typedef struct {
    f32 f;
    u32 v;
} E;

void fn_80176E98(E *lo, E *hi) {
    s32 d;
    s32 n;
    u32 v;
    u32 t;
    f32 f0;
    f32 f1;
    f32 f2;
    E *q;
    E *p;
    E *i;
    E *j;

    if (lo < hi) {
        d = (s32)((u8 *)hi - (u8 *)lo);
        if ((s32)((u8 *)hi - (u8 *)lo) / 8 <= 0x14) {
            for (p = hi - 1; p >= lo; p--) {
                    f0 = p->f;
                    q = p + 1;
                    v = p->v;
                    goto test;
                shift:
                    q[-1].f = f1;
                    q[-1].v = q->v;
                    q++;
                test:
                    f1 = q->f;
                    if (f1 > f0) {
                        if (q <= hi) {
                            goto shift;
                        }
                    }
                    q[-1].f = f0;
                    q[-1].v = v;
            }
        } else {
            n = d / 8;
            i = lo;
            j = hi;
            f2 = (lo + (n / 2))[1].f;
            goto test1;
        loop1:
            i++;
        test1:
            f0 = i->f;
            if (f0 > f2) {
                goto loop1;
            }
            goto test2;
        loop2:
            j--;
        test2:
            f1 = j->f;
            if (f1 < f2) {
                goto loop2;
            }
            if (i < j) {
                t = i->v;
                i->f = f1;
                i->v = j->v;
                i++;
                j->f = f0;
                j->v = t;
                j--;
                goto test1;
            }
            fn_80176E98(lo, i - 1);
            fn_80176E98(i, hi);
        }
    }
}
