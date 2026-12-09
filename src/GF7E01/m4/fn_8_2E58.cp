#include "types.h"

class ICtl {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void *a, void *b);
    virtual u32 v4(s32 a, void *b, s32 c, s32 d, s32 e);
    virtual void v5(u32);
};

struct Self {
    u8 pad00[4];
    f32 f04;
    u32 f08;
    void *f0C;
    u8 pad10[0x18];
    s32 *f28;
    u8 pad2C[0xA4];
    ICtl *fD0;
    u8 padD4[0xC];
    void *fE0;
    u32 fE4;
    s32 fE8;
    u32 fEC;
    u8 padF0[4];
    s32 fF4;
    f32 fF8;
    u8 padFC[0x34];
    u8 f130;
};

extern "C" s32 fn_8_36E0(void *p, s32 n, const char *s);
extern "C" void *memset(void *p, int c, u32 n);
extern "C" const f32 lbl_8_rodata_B8;
extern "C" char lbl_8_rodata_BC[];


struct B4 { u8 pad[4]; };
class VL : public B4 {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d14();
};
extern "C" void fn_8_2E58(Self *self)
{
    self->f04 = lbl_8_rodata_B8;
    self->fF8 = (f32)self->fF4;
    self->fEC = 0;
    memset((u8 *)self + 0x110, 0, 0x20);
    self->f130 = 0;
    if (self->fE4 != 0) {
        self->fD0->v5(self->fE4);
    }
    self->fD0->v3(self, (u8 *)&self->f08);
    self->fE8 = fn_8_36E0((u8 *)self + 8, 3, lbl_8_rodata_BC);
    self->fE4 = self->fD0->v4(0, (u8 *)&self->f08,
                               self->f08 + *(s32 *)((u8 *)self->f28 + 4 + (*(u32 *)((u8 *)self->f0C + 0xB8)) * 8),
                               self->fE8, 0);
    if (self->fE0 != NULL) {
        ((VL *)self->fE0)->d14();
    }
}
