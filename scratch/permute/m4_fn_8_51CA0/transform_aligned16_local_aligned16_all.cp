#include "types.h"

class Base {
public:
    virtual void v();
};

typedef void (Base::*PMF)(u8 *, u8 *);

typedef struct Self {
    u8 __attribute__((aligned(16))) pad[0x20];
    u8 *f20;
    u8 __attribute__((aligned(16))) pad2[0x94];
    u8 *fB8;
} Self;

typedef struct P {
    u8 *f0;
    u8 __attribute__((aligned(16))) pad[0x1C];
    u8 *f20;
} P;

extern s8 lbl_8_bss_4C1;
extern u8 lbl_8_data_2978[];
extern u8 lbl_8021C890[];

extern "C" s32 fn_801EF7D0(PMF *p);

extern "C" void fn_8_51CA0(Self *self) {
    s8 *flag = &lbl_8_bss_4C1;
    u8 *data = lbl_8_data_2978;
    PMF __attribute__((aligned(16))) pmf;
    PMF *t = (PMF *)(data + 0xFC);
    PMF *s = (PMF *)(data + 0xC0);
    PMF *c = (PMF *)lbl_8021C890;
    u8 *node = self->fB8;
    P *p = (P *)self->f20;
    u8 *a = p->f0 + *(s32 *)(node + 4);
    u32 idx = *(u32 *)(p->f20 + *(s32 *)(a + 8) * 8);
    if (*flag == 0) {
        t[0] = s[0];
        t[1] = s[1];
        t[2] = s[2];
        t[3] = s[3];
        t[4] = c[0];
        t[5] = s[4];
        *flag = 1;
    }
    pmf = *(PMF *)((u8 *)t + idx * 12);
    if (fn_801EF7D0(&pmf)) {
        (((Base *)self)->*pmf)(a, node);
    }
    self->fB8 = node + 0x2C;
}
