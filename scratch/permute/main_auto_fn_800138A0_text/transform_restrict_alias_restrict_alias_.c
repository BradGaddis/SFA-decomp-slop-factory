#include "types.h"

extern void *lbl_8021D2C8[];
typedef void (*VFn)(void *, s16 *, void *);

#define F(p,o) (*(f32 *)((u8 *)(p) + (o)))

void fn_800138A0(void * __restrict self, s16 * __restrict a, u32 idx, f32 * __restrict v) {
    void *self_ = self;
    s16 neg[3];
    s16 *p = neg;
    p[0] = -a[0];
    p[1] = -a[1];
    p[2] = -a[2];

    if (v != NULL) {
        ((VFn)lbl_8021D2C8[idx & 7])(self_, neg, v);
        F(self_, 0x24) = F(v,0x0) * F(self_,0x0) + F(v,0x4) * F(self_,0xc) - F(v,0x8) * F(self_,0x18);
        F(self_, 0x28) = F(v,0x0) * F(self_,0x4) + F(v,0x4) * F(self_,0x10) - F(v,0x8) * F(self_,0x1c);
        F(self_, 0x2c) = F(v,0x0) * F(self_,0x8) + F(v,0x4) * F(self_,0x14) - F(v,0x8) * F(self_,0x20);
    } else {
        ((VFn)lbl_8021D2C8[idx & 7])(self_, neg, NULL);
    }
}
