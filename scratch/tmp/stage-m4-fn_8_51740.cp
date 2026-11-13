#include "types.h"
class Base { public: virtual void v(); };
typedef void (Base::*PMF)(u8 *, s32);
typedef struct Self { u8 pad[0x20]; u8 *f20; u8 pad2[0x94]; u8 *fB8; } Self;
typedef struct P { u8 *f0; u8 pad[0x1C]; u8 *f20; } P;
extern s8 lbl_8_bss_4C1;
extern u8 lbl_8_data_2978[];
extern u8 lbl_8021C890[];
extern "C" s32 fn_801EF7D0(void *p);
extern "C" void fn_8_51740(Self *self, u8 *arg1) {
    s8 *flag = &lbl_8_bss_4C1;
    u8 *data = lbl_8_data_2978;
    PMF pmf;
    PMF g;
    u8 *node = self->fB8;
    P *p = (P *)self->f20;
    u8 *b = p->f20 + *(s32 *)(node + 8) * 8;
    if (*flag == 0) {
    PMF *t = (PMF *)(data + 0xFC);
        t[0] = *(PMF *)(data + 0xC0);
        t[1] = *(PMF *)(data + 0xCC);
        t[2] = *(PMF *)(data + 0xD8);
        t[3] = *(PMF *)(data + 0xE4);
        t[4] = g;
        t[5] = *(PMF *)(data + 0xF0);
        *flag = 1;
    }
    pmf = *(PMF *)((u8 *)t + *(u32 *)b * 12);
    if (fn_801EF7D0(&pmf)) {
        (((Base *)self)->*pmf)(node, 0);
    }
    self->fB8 = node + 0x48;
}
