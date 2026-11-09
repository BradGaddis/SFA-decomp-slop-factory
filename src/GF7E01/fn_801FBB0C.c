#include "types.h"
extern s32 __StringRead(void);
extern s32 fn_801FC0C8(u32, u32, u32, void *, void *, void *, void *);
extern s32 lbl_80386BE0;
typedef struct Pair { s32 a; s32 b; } Pair;
s32 fn_801FBB0C(s32 arg0) {
    Pair v; s32 sp10; s32 spC; u32 sp8; u32 r;
    v.a = arg0; v.b = 0;
    r = (u32)fn_801FC0C8(0xa, 0x7fffffffu, (u32)__StringRead, &v, &sp8, &spC, &sp10);
    if ((sp10 != 0) || ((spC == 0) && (r > 0x7fffffffu)) || ((spC != 0) && (r > 0x80000000u))) {
        lbl_80386BE0 = 0x22;
        return spC ? (s32)0x80000000u : 0x7fffffff;
    }
    if (spC != 0) { r = (u32)-(s32)r; }
    return (s32)r;
}
