#include "types.h"

struct Base {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual u32 vfn(u32);
};

struct S {
    u8 * f0;
    u8 pad4[0x8];
    u8 * fC;
    u8 pad10[0xC];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0xA8];
    u8 * f0D0;
    u8 pad0D4[0x28];
    u8 f0FC;
};
extern "C" s32 fn_8_26A4(s32, s32);
extern "C" s32 fn_8_3CB0(s32, s32, s32);

extern "C" void fn_8_3EE4(S *arg0, s32 arg1) {
    u32 sp[2];
    arg0->f0 = (u8 *) arg1;
    arg0->f20 = -1;
    arg0->f24 = 0;
    sp[0] = 0;
    sp[1] = 0;
    fn_8_3CB0((s32) arg0, (s32) sp, -1);
    s32 id = arg0->f20;
    if (id != -1) {
        Base *o = *(Base **) (arg0->f0 + 0xD0);
        u32 r = o->vfn(*(u32 *) (arg0->fC + id * 0x24));
        if (r != 0) {
            fn_8_26A4((s32) r, 0x800);
        }
        o = *(Base **) (arg0->f0 + 0xD0);
        r = o->vfn(*(u32 *) (arg0->fC + (u32)id * 0x24));
        if (r != 0) {
            fn_8_26A4((s32) r, 0x400);
        }
        arg0->f20 = id;
        if (arg0->f0[0xFC] != 0) {
            arg0->f1C = arg0->f20;
        }
    }
}
