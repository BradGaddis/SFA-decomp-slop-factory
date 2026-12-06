#include "types.h"

class CUnit {
public:
    virtual void v0();
    virtual void v1(s32);
    virtual void v2();
    virtual void v3(s32);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual u32 v7();
    virtual void v8();
    virtual u32 v9();
};

typedef struct Desc {
    u8 *vtbl;
    s32 m04;
    u8 pad08[4];
    s16 m0C;
    s16 m0E;
    u8 pad10[8];
    s32 m18;
    u32 m1C;
    s16 m20;
    u8 pad22[2];
    u32 m24;
    u32 m28;
    u32 m2C;
    u64 m30;
} Desc;

typedef struct Base {
    u8 pad00[8];
    u8 *p08;
    u32 m0C;
    u8 *p10;
    u8 obj14[0xC];
    s16 counter;
} Base;

extern "C" void *fn_8017C434(u8 *p);
extern "C" void *fn_8017F250(u8 *p, s32 a, Desc *d);
extern "C" void fn_8017D11C(void *p, u8 *a, u8 *b);
extern u8 lbl_80295B6C[];
extern u8 lbl_80295C34[];

extern "C" void *fn_8017D924(Base *arg0, s32 arg1) {
    CUnit *o;
    CUnit *r;
    Desc d1;
    Desc d2;
    s16 z16 = 0;
    s32 m1 = -1;

    if ((u32)arg1 >= 0xfffffff0U) {
        o = (CUnit *)fn_8017C434(arg0->p10 + 0x90);
    } else {
        o = (CUnit *)fn_8017C434(arg0->p08 + 0x90);
    }
    if (o == 0) {
        o = (CUnit *)arg0->obj14;
    }
    if (o->v7() == 0U) {
        *(s16 *)((u8 *)o + 0x20) = *(s16 *)((u8 *)o + 0x20) + 1;
        return o;
    }
    if ((u32)arg1 >= 0xfffffff0U) {
        d1.vtbl = lbl_80295B6C;
        d1.m04 = m1;
        d1.m18 = m1;
        d1.m0C = z16;
        d1.m0E = z16;
        d1.m1C = 0;
        d1.m20 = z16;
        d1.vtbl = lbl_80295C34;
        d1.m24 = 0;
        d1.m28 = 0;
        d1.m2C = 0;
        r = (CUnit *)fn_8017F250(arg0->p10, arg1, &d1);
        d1.vtbl = lbl_80295C34;
        d1.vtbl = lbl_80295B6C;
        fn_8017D11C(r, lbl_80295B6C, lbl_80295C34);
        r->v1(arg1);
        *(s16 *)((u8 *)r + 0x20) = *(s16 *)((u8 *)r + 0x20) + 1;
        return r;
    }
    if (*(u32 *)(arg0->p08 + 0x84) <= *(u32 *)(arg0->p08 + 0x88)) {
        return 0;
    }
    d2.vtbl = lbl_80295B6C;
    d2.m04 = m1;
    d2.m18 = m1;
    d2.m0C = z16;
    d2.m0E = z16;
    d2.m1C = 0;
    d2.m20 = z16;
    d2.vtbl = lbl_80295C34;
    d2.m24 = 0;
    d2.m28 = 0;
    d2.m2C = 0;
    r = (CUnit *)fn_8017F250(arg0->p08, arg1, &d2);
    d2.vtbl = lbl_80295C34;
    d2.vtbl = lbl_80295B6C;
    fn_8017D11C(r, lbl_80295B6C, lbl_80295C34);
    r->v1(arg1);
    *(s16 *)((u8 *)r + 0x20) = *(s16 *)((u8 *)r + 0x20) + 1;
    return r;
}
