#include "types.h"

extern void fn_8_420C0(void *, s32);
typedef struct P8 { s32 a; u8 b; } P8;
typedef struct S { s32 f0; s32 f4; } S;

S *fn_8_2C630(S *s, s32 v) {
    P8 p;
    volatile P8 q;
    s->f0 = v;
    fn_8_420C0(&p, s->f0);
    q.a = p.a;
    q.b = p.b;
    s->f4 = p.a + 12;
    return s;
}
