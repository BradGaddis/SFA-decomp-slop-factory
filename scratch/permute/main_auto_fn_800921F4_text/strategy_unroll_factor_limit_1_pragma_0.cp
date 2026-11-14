#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    u8 pad00[0x06];
    u16 f06;
    u8 pad08[0x0E - 0x08];
    u16 f0e;
    u8 pad10[0x1C - 0x10];
    void *f1c;
    u8 pad20[0x24 - 0x20];
    void *f24;
    void *f28;
    void *f2c;
    u8 pad30[0x38 - 0x30];
    u16 f38;
    u8 pad3a[0x3C - 0x3A];
    f32 f3c;
} S;

typedef struct {
    u8 pad00[0x24];
    s16 f24;
    u8 pad26[0x74 - 0x26];
} Cell;

extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_8020B4F8[];
extern "C" Cell lbl_802C07B0[4][32];
extern "C" f32 lbl_803885C8;
extern "C" f32 lbl_803885E8;

extern "C" __declspec(section ".sdata") S *lbl_80385F2C;
extern "C" __declspec(section ".sdata") s32 lbl_80385F20;
extern "C" __declspec(section ".sdata") f32 lbl_80385F24;
extern "C" __declspec(section ".sdata") f32 lbl_80385F28;
extern "C" __declspec(section ".sdata") s32 lbl_80385F30;
extern "C" __declspec(section ".sdata") s32 lbl_80385F34;

extern "C" S *fn_8003D1D4(void *, u32, s32, u32);
extern "C" void fn_80090470(void);
extern "C" void fn_8009040C(void);
extern "C" void fn_80090A6C(void);
extern "C" void fn_8018AA20(void);

extern "C" S *fn_800921F4(u32 arg) {
    S *p = fn_8003D1D4(lbl_802B2900, arg, -1, 0x400);
    s32 i;
    s32 j;

    if (p != 0) {
        p->f0e = 0x40;
        p->f1c = lbl_8020B4F8;
        p->f24 = (void *)fn_80090A6C;
        p->f2c = (void *)fn_80090470;
        p->f28 = (void *)fn_8009040C;
        p->f06 |= 1;
        p->f38 = 0;
        p->f3c = lbl_803885C8;
        fn_8018AA20();
        for (i = 0; i < 128; i++) {
            ((Cell *)lbl_802C07B0)[i].f24 = 0;
        }
        lbl_80385F20 = 0;
        lbl_80385F30 = 0;
    }
    lbl_80385F2C = p;
    lbl_80385F24 = lbl_803885C8;
    lbl_80385F28 = lbl_803885E8;
    lbl_80385F34 = 0;
    return p;
}
