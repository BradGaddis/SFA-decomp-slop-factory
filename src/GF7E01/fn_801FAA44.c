#include "types.h"

extern s32 __StringRead(void);
extern f64 fn_801FAB00(u32, u32, void *, void *, void *);
extern s32 lbl_80386BE0;
extern f64 lbl_8038B118;
extern f64 lbl_80385AB0[];
extern f64 lbl_80385AB8[];

typedef struct Pair {
    s32 a;
    s32 b;
} Pair;

f64 fn_801FAA44(u32 arg0, u32 *arg1) {
    Pair v;
    s32 spC;
    s32 sp8;
    f64 r;
    f64 f;

    v.a = (s32) arg0;
    v.b = 0;
    r = (f64) fn_801FAB00(0x7FFFFFFF, (u32) __StringRead, &v, &spC, &sp8);
    if (arg1 != 0) {
        *arg1 = arg0 + spC;
    }
    f = __fabs(r);
    if ((sp8 != 0) ||
        ((lbl_8038B118 != r) &&
         ((f < lbl_80385AB0[0]) || (f > lbl_80385AB8[0])))) {
        lbl_80386BE0 = 0x22;
    }
    return r;
}
