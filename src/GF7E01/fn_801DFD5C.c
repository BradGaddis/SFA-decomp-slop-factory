#include "types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
} Out;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    s16 f12;
    s16 f14;
} Buf;

extern u32 fn_801D5D40(u32, u32, u32, Buf *);

u32 fn_801DFD5C(u32 arg0, u32 arg1, u32 arg2, Out *arg3) {
    Buf buf;
    u32 ret;

    ret = fn_801D5D40(arg0, arg1, arg2, &buf);
    arg3->a = buf.f8;
    arg3->b = buf.f0;
    arg3->c = buf.f4;
    arg3->d = buf.f14;
    arg3->e = buf.f12;
    arg3->f = buf.f12;
    return ret;
}
