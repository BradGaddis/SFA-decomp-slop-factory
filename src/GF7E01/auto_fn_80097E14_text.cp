#include "types.h"

typedef struct {
    u8 pad00[0x06];
    u16 f06;
    u8 pad08[0x0E - 0x08];
    u16 f0e;
    u8 pad10[0x1C - 0x10];
    void *f1c;
    void *f20;
    u8 pad24[0x2C - 0x24];
    void *f2c;
    u8 pad30[0xC4 - 0x30];
    void *fc4;
    u16 fc8;
    u8 padca[0x110 - 0xCA];
    u16 f110;
} S;

extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_8020B7D8[];
extern "C" u8 lbl_802CF7C0[512];

extern "C" S *fn_8003D1D4(void *, u32, s32, u32);
extern "C" void fn_8002010C(void *, s32, s32);
extern "C" void fn_800979F8(void);
extern "C" void fn_800979D8(void);
extern "C" void fn_80014854(void *);
extern "C" void fn_80015A30(void *);
extern "C" u32 fn_80067D2C(s32, void *, void *, s32, s32);
extern "C" void fn_8009789C(void);

extern "C" S *fn_80097E14(u32 arg) {
    S *p = fn_8003D1D4(lbl_802B2900, arg, -1, 0x400);
    s32 i;

    if (p != 0) {
        p->f0e = 0x120;
        p->f1c = lbl_8020B7D8;
        fn_8002010C(p, 2, 1);
        for (i = 0; i < 512; i++) {
            lbl_802CF7C0[i] = 0;
        }
        p->f20 = (void *)fn_800979F8;
        p->f2c = (void *)fn_800979D8;
        p->f06 |= 1;
        fn_80014854((u8 *)p + 0xE0);
        fn_80015A30((u8 *)p + 0x40);
        p->f110 = (u16)fn_80067D2C(0x1B7, p, (u8 *)p + 0xE0, 0, 0x1812);
        p->fc4 = (void *)fn_8009789C;
        p->fc8 |= 0x2000;
    }
    return p;
}
