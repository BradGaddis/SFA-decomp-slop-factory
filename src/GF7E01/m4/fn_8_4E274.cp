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
    u8 pad[0xC];
    s32 fC;
} Arg;

typedef struct PmfBlk {
    u32 w0, w1, w2, w3, w4, w5, w6, w7, w8;
    u32 w9, w10, w11, w12, w13, w14, w15, w16, w17;
} PmfBlk;

extern s8 lbl_8_bss_4BB;
extern u8 lbl_8_data_2638[];

extern "C" void fn_8_4E274(Self *self, Arg *a) {
    u8 *data = lbl_8_data_2638;
    u8 *p = *(u8 **)self->f20 + a->fC;
    if (lbl_8_bss_4BB == 0) {
        *(PmfBlk *)(data + 0x2AC) = *(PmfBlk *)(data + 0x264);
        lbl_8_bss_4BB = 1;
    }
    PMF *tab = (PMF *)(data + 0x2AC);
    (((Base *)self)->*tab[*(u32 *)p])(p, data);
}
