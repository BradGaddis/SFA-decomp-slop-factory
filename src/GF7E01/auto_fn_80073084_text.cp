#include "types.h"

typedef struct S S;

struct S {
    u16 f00;
    u8 pad02[0x06 - 0x02];
    u16 f06;
    u8 pad08[0x0E - 0x08];
    u16 f0e;
    u8 pad10[0x1C - 0x10];
    void *f1c;
    void *f20;
    void *f24;
    void *f28;
    void *f2c;
    u8 pad30[0x38 - 0x30];
    u16 f38;
    u16 f3a;
    u8 pad3c[0x23C - 0x3C];
    u8 f23C;
    u8 f23D;
    u8 pad23E[0x240 - 0x23E];
    f32 f240;
    f32 f244;
    f32 f248;
};

typedef struct {
    u8 pad00[0x13E];
    u8 f13E;
} Sys;

extern "C" u8 lbl_802B2900[];
extern "C" __declspec(section ".sdata") u8 lbl_8038808C[];
extern "C" __declspec(section ".sdata") S *lbl_803853A0[2];
extern "C" __declspec(section ".sdata") u8 lbl_80385E30;

extern "C" Sys lbl_802A2B60;
extern "C" f32 lbl_8021D238[];

extern "C" S *fn_8003D1D4(void *, u32, s32, u32);
extern "C" void fn_8003CE84(void *, void *);
extern "C" void fn_8003CFD0(void *, void *);
extern "C" void fn_80072A54(void);
extern "C" void fn_80072A34(void);
extern "C" void fn_80072930(void);
extern "C" void fn_80072A1C(void);
extern "C" void fn_80071E0C(s32);
extern "C" void fn_80071874(void);
extern "C" void fn_80015B24(s32, u8);
extern "C" void fn_80015AE8(s32, u8);
extern "C" void fn_8007323C(s32);

extern "C" void fn_80073084(u32 arg0, s32 arg1) {
    S *p;
    s32 i;
    s32 mode;

    if (lbl_803853A0[0] != 0) {
        fn_8003CE84(lbl_802B2900, lbl_803853A0[0]);
        fn_8003CFD0(lbl_802B2900, lbl_803853A0[0]);
    }
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        *(S **)((u8 *)&lbl_802A2B60 + 0x194) = p;
        p->f0e = 0x24C;
        p->f1c = lbl_8038808C;
        p->f20 = (void *)fn_80072A54;
        p->f24 = (void *)fn_80072A34;
        p->f2c = (void *)fn_80072930;
        p->f28 = (void *)fn_80072A1C;
        p->f06 |= 1;
        p->f38 = arg1;
        p->f3a = 0;
        p->f23C = 1;
        p->f23D = 0;
        p->f240 = lbl_8021D238[0];
        p->f244 = lbl_8021D238[1];
        p->f248 = lbl_8021D238[2];
        lbl_803853A0[0] = p;
        switch (arg1 - 7) {
            case 0:
            case 18:
            case 21:
                mode = 1;
                break;
            case 16:
            case 19:
                mode = 2;
                break;
            }
        fn_80071E0C(mode);
        for (i = 0; i < 2; i++) {
            if (lbl_803853A0[i] != 0) {
                fn_8003CE84(lbl_802B2900, lbl_803853A0[i]);
            }
        }
        fn_80071874();
        fn_80015B24(2, lbl_802A2B60.f13E);
        fn_80015AE8(2, lbl_802A2B60.f13E);
        lbl_80385E30 = 0;
        fn_8007323C(0);
    }
}
