#include "types.h"

extern "C" s32 fn_8016F89C(void *);
extern "C" u32 lbl_80386008;
extern "C" const f32 lbl_80388B30;
extern "C" const f32 lbl_80388B34;
extern "C" const f32 lbl_80388B38;

struct Frame {
    f32 a;
    f32 b;
    f32 c;
    u32 pad;
    f32 d;
    f32 e;
    f32 f;
    f32 g;
    f32 h;
    f32 i;
    s32 j;
    s32 k;
    f32 l;
    f32 m;
    f32 n;
    f32 o;
    u32 flags;
    u32 type;
};

extern "C" u32 fn_800A0EEC(s32 a0, s32 a1, s32 a2, s32 a3, f32 f0, f32 f1, f32 f2, f32 f3) {
    Frame s __attribute__((aligned(16)));
    s.a = (f32) a0;
    s.b = (f32) a1;
    s.c = lbl_80388B30;
    s.d = lbl_80388B34;
    s.e = lbl_80388B34;
    s.f = lbl_80388B38;
    s.g = lbl_80388B38;
    s.h = (f32) a2;
    s.i = (f32) a3;
    s.j = 0;
    s.k = 0;
    s.l = f0;
    s.m = f1;
    s.n = f2;
    s.o = f3;
    s.flags = 0x01000704;
    if (lbl_80386008 != 0) {
        s.flags |= 0x20000;
    }
    s.type = 0x10000002;
    return fn_8016F89C(&s);
}
