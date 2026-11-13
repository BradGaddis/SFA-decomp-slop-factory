#include "types.h"

typedef struct {
    u8 pad00[0x06];
    u16 f06;
    u8 pad08[0x0E - 0x08];
    u16 f0e;
    u8 pad10[0x1C - 0x10];
    void *f1c;
    void *f20;
    u8 pad24[0x28 - 0x24];
    void *f28;
    void *f2c;
    u8 pad30[0x38 - 0x30];
    u16 f38;
} S;

typedef struct {
    u8 pad00[0x26];
    s16 f26;
    u8 pad28[0x2C - 0x28];
} Cell;

extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_8020B7B8[];
extern "C" Cell lbl_802CEC80[64];

extern "C" __declspec(section ".sdata") S *lbl_80385F80;

extern "C" void fn_8003CFD0(void *);
extern "C" S *fn_8003D1D4(void *, u32, s32, u32);
extern "C" void fn_80096474(void);
extern "C" void fn_80096384(void);
extern "C" void fn_80096390(void);

extern "C" S *fn_80096CD4(u32 arg) {
    S *p;
    s32 i;

    if (lbl_80385F80 != 0) {
        fn_8003CFD0(lbl_802B2900);
        lbl_80385F80 = 0;
    }
    p = fn_8003D1D4(lbl_802B2900, arg, -1, 0x400);
    if (p != 0) {
        p->f0e = 0x3C;
        p->f1c = lbl_8020B7B8;
        p->f20 = (void *)fn_80096474;
        p->f2c = (void *)fn_80096390;
        p->f28 = (void *)fn_80096384;
        p->f06 |= 1;
        p->f38 = 0;
        for (i = 0; i < 64; i++) {
            lbl_802CEC80[i].f26 = 0;
        }
        lbl_80385F80 = p;
    } else {
        p = 0;
    }
    return p;
}
