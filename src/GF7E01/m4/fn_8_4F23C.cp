#include "types.h"

class Base {
public:
    virtual void v();
};

typedef void (Base::*PMF)(u8 *, u8 *, u8 *);

typedef struct Self {
    u8 pad[0x20];
    u8 *f20;
    u8 pad2[0x94];
    u8 *fB8;
} Self;

typedef struct P {
    u8 *f0;
    u8 pad[0x1C];
    u8 *f20;
} P;

typedef struct Node {
    u8 pad[4];
    s32 f4;
    s32 f8;
} Node;

extern s8 lbl_8_bss_4B9;
extern u8 lbl_8_data_2638[];
extern u8 lbl_8021C890[];

extern "C" s32 fn_801EF7D0(PMF *p);

extern "C" void fn_8_4F23C(Self *self) {
    s8 *flag = &lbl_8_bss_4B9;
    u8 *data = lbl_8_data_2638;
    PMF pmf;
    PMF g;
    PMF *t = (PMF *)(data + 0x15C);
    u8 *node = self->fB8;
    P *p = (P *)self->f20;
    u8 *a = p->f0 + *(s32 *)(node + 4);
    u8 *b = p->f20 + *(s32 *)(a + 8) * 8;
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
    pmf = *(PMF *)((u8 *)t + *(u32 *)b * 12);
    if (fn_801EF7D0(&pmf)) {
        (((Base *)self)->*pmf)(b, a, node);
    }
    self->fB8 = node + 0x24;
}
