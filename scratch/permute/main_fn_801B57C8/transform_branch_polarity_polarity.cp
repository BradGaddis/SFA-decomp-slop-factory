#include "types.h"

struct Buf {
    u8 *p;
    s32 n;
};

struct Stream;

struct StreamVt {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v18(s32, s32, Buf *);
    virtual void v1c(s32, Buf *);
    virtual void v20(s32, Buf *);
};

struct Stream : StreamVt { };

extern void fn_801AA83C(Buf *, s32, Buf *, Buf *);
extern u8 *fn_801B46BC(u8 *, s32, s32);
extern u32 fn_801B48A8(u8 *);
extern u32 fn_801B4FC4(u32, s32);
extern void fn_801B5548(u32, Stream *);

u32 fn_801B57C8(u32 self, Stream *s) {
    Buf a;
    Buf b;
    Buf d;
    Buf e;
    s32 ret;
    s32 n;
    s32 r;
    u8 *p;

    *(u32 *) (self + 0x1324) = *(u32 *) (self + 0x1AC);
top:
    n = *(s32 *) (self + 0x194);
    if (*(s32 *) (self + 0x1300) != 0) {
        *(s32 *) (self + 0x1300) = 0;
        *(s32 *) (self + 0x1304) += 1;
        *(s32 *) (self + 0x25C) += 1;
        if (!(n == 0)) {
        return 0;
    }
        ret = -2;
        goto out;
        }
        *(s32 *) (self + 0x260) += 1;
        }
        if (n == 0) {
        ret = -2;
        } else {
        ret = -3;
        }
        inner:
        s->v18(1, 0x7FFFFFFF, &a);
        if (a.n < 4) {
        s->v1c(1, &a);
        r = 0;
        goto after;
        }
        p = fn_801B46BC(a.p, a.n, -1);
        if (p == 0) {
        fn_801AA83C(&a, a.n - 3, &a, &b);
        s->v20(0, &a);
        s->v1c(1, &b);
        goto inner;
        }
        r = fn_801B48A8(p);
        fn_801AA83C(&a, (s32) p - (s32) a.p, &a, &b);
        s->v20(0, &a);
        s->v1c(1, &b);
        after:
        if (r == 0) { goto out; }
        if ((r << 0) != 0) {
        ret = 0;
        goto out;
        }
        s->v18(1, 4, &e);
        s->v20(0, &e);
        if (e.n == 4) { goto inner; }
        out:
        if (ret != 0) { return fn_801B4FC4(self, ret); }
        s->v18(1, 0x7FFFFFFF, &d);
        s->v1c(1, &d);
        if (d.n >= 4 && (fn_801B48A8(d.p) & 1) != 0) {
        fn_801B5548(self, s);
        goto top;
}
