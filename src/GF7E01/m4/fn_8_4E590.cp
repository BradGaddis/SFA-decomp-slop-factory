#include "types.h"

class Base {
public:
    virtual void v();
};

typedef void (Base::*PMF)(u8 *, u8 *);

typedef struct Self {
    u8 pad[0x20];
    u8 *f20;
} Self;

typedef struct Arg {
    u8 pad[8];
    s32 f8;
} Arg;

typedef struct PmfBlk {
    u32 w0, w1, w2, w3, w4, w5, w6, w7, w8;
    u32 w9, w10, w11, w12, w13, w14, w15, w16, w17;
} PmfBlk;

extern s8 lbl_8_bss_4BA;
extern u8 lbl_8_data_2638[];

extern "C" void fn_8_4E590(Self *self, Arg *a) {
    u8 *data = lbl_8_data_2638;
    u8 *p = *(u8 **)self->f20 + a->f8;
    if (lbl_8_bss_4BA == 0) {
        *(PmfBlk *)(data + 0x1EC) = *(PmfBlk *)(data + 0x1A4);
        lbl_8_bss_4BA = 1;
    }
    PMF *tab = (PMF *)(data + 0x1EC);
    (((Base *)self)->*tab[*(u32 *)p])(p, data);
}
