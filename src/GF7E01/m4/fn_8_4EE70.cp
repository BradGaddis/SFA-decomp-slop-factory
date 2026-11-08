#include "types.h"

class Base {
public:
    virtual void v();
};

typedef void (Base::*PMF)(u8 *, u8 *, s32);

typedef struct Self {
    u8 pad[0x20];
    u8 *f20;
    u8 pad2[0x94];
    u8 *fB8;
} Self;

extern s8 lbl_8_bss_4B9;
extern u8 lbl_8_data_2638[];
extern u8 lbl_8021C890[];

extern "C" s32 fn_801EF7D0(PMF *p);

extern "C" void fn_8_4EE70(Self *self) {
    s8 *flag = &lbl_8_bss_4B9;
    u8 *data = lbl_8_data_2638;
    PMF pmf;
    PMF g;
    PMF *t = (PMF *)(data + 0x15C);
    u8 *node = self->fB8;
    u8 *r31 = *(u8 **)(self->f20 + 0x20) + *(s32 *)(node + 8) * 8;
    if (*flag == 0) {
        g = *(PMF *)lbl_8021C890;
        *(PMF *)(data + 0x15C) = g;
        t[1] = *(PMF *)(data + 0x144);
        t[2] = g;
        t[3] = g;
        t[4] = *(PMF *)(data + 0x150);
        t[5] = g;
        *flag = 1;
    }
    pmf = *(PMF *)((u8 *)t + *(u32 *)r31 * 12);
    if (fn_801EF7D0(&pmf)) {
        (((Base *)self)->*pmf)(r31, node, 0);
    }
    self->fB8 = node + 0x48;
}
