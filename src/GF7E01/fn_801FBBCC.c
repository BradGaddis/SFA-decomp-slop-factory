#include "types.h"

extern s32 __StringRead(void);
extern s32 fn_801FC0C8(u32, u32, u32, void *, void *, void *, void *);
extern s32 lbl_80386BE0;
typedef struct Pair { s32 a; s32 b; } Pair;

s32 fn_801FBBCC(s32 arg0, s32 *arg1, u32 arg2) {
    Pair v;
    s32 sp10;
    s32 spC;
    s32 sp8;
    u32 r;

    v.a = arg0;
    v.b = 0;
    r = (u32) fn_801FC0C8(arg2, 0x7fffffffu, (u32) __StringRead, &v, &sp10, &spC, &sp8);
    if (arg1 != 0) {
        *arg1 = arg0 + sp10;
    }
    if ((sp8 != 0) || ((spC == 0) && (r > 0x7fffffffu)) || ((spC != 0) && (r > 0x80000000u))) {
        s32 rv = spC ? (s32)0x80000000u : 0x7fffffff;
        lbl_80386BE0 = 0x22;
        return rv;
    }
    if (spC != 0) {
        r = (u32) -(s32) r;
    }
    return (s32) r;
}
