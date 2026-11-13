#include "types.h"

typedef struct Sub Sub;

struct Sub {
    u32 f00;
    u8 pad04[0x06 - 0x04];
    u16 f06;
    u8 pad08[0x20 - 0x08];
    void *f20;
    u8 pad24[0x2C - 0x24];
    void *f2c;
    u8 pad30[0xB0 - 0x30];
    union {
        u8 raw;
        struct {
            u8 b80 : 1;
            u8 lo : 7;
        } bits;
    } fB0;
    u8 padB1[0xC4 - 0xB1];
    u32 fC4;
    u16 fC8;
    u8 padCA[0xCC - 0xCA];
    u8 fCC;
    u8 padCD[0xE4 - 0xCD];
    f32 fE4;
    void *fE8;
    u32 fEC;
};

typedef struct {
    Sub *f00;
    u32 f04;
} Root;

typedef struct {
    u8 pad00[0x04];
    u8 f04;
    u8 pad05[0xE6 - 0x05];
    u8 fE6;
} Cfg;

extern "C" u8 lbl_802B2900[];

extern "C" Sub *fn_8003D1D4(void *, Cfg *, s32, u32);
extern "C" void fn_8002010C(Sub *, s32, s32);
extern "C" void fn_80020F44(void);

extern "C" s32 fn_80020DB4(Root *arg0, Cfg *arg1, f32 scale) {
    Sub *q;
    Sub *p;
    Sub *s;
    s32 t;
    s32 r;

    s = arg0->f00;
    if (s != 0 && s->f00 == arg0->f04) {
        if (s != 0) {
            s->fE4 = scale;
            return 0;
        }
    }
    s = 0;
    if (s != 0) {
        s->fE4 = scale;
        return 0;
    }
    p = fn_8003D1D4(lbl_802B2900, arg1, -1, 0x400);
    if (p != 0) {
        r = 7;
        if (arg1->f04 == 6) {
            r = 0xA;
        }
        fn_8002010C(p, 2, r);
        p->fC8 = 0x80;
        t = arg1->fE6;
        if (t < 4) {
            p->fC8 |= 1 << t;
        }
        p->fCC = 0x1D;
        p->fC4 = 0;
        p->f20 = (void *)fn_80020F44;
        p->f2c = 0;
        p->fE8 = arg1;
        if (arg1 != 0) {
            p->fEC = *(u32 *)arg1;
        }
        p->f06 |= 2;
        p->fB0.bits.b80 = 1;
        q = p;
    } else {
        q = 0;
    }
    q->fE4 = scale;
    if (q != 0) {
        arg0->f00 = q;
        arg0->f04 = q->f00;
    }
    s = arg0->f00;
    if (s != 0 && s->f00 == arg0->f04) {
    } else {
        s = 0;
    }
    if (s != 0) {
        return -1;
    }
    return 0;
}
