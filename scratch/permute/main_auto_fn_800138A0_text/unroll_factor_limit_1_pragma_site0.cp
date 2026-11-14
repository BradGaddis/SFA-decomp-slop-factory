#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" void *lbl_8021D2C8[];
typedef void (*VFn)(void *, s16 *, void *);

#define F(p,o) (*(f32 *)((u8 *)(p) + (o)))

extern "C" void fn_800138A0(void *self, s16 const *a, u32 idx, f32 *v)
{
    s16 neg[3];
    s16 *p = neg;
    p[0] = -a[0];
    p[1] = -a[1];
    p[2] = -a[2];

    if (v != NULL) {
        ((VFn)lbl_8021D2C8[idx & 7])(self, neg, v);
        F(self, 0x24) = F(v,0x0) * F(self,0x0) + F(v,0x4) * F(self,0xc) - F(v,0x8) * F(self,0x18);
        F(self, 0x28) = F(v,0x0) * F(self,0x4) + F(v,0x4) * F(self,0x10) - F(v,0x8) * F(self,0x1c);
        F(self, 0x2c) = F(v,0x0) * F(self,0x8) + F(v,0x4) * F(self,0x14) - F(v,0x8) * F(self,0x20);
    } else {
        ((VFn)lbl_8021D2C8[idx & 7])(self, neg, NULL);
    }
}
