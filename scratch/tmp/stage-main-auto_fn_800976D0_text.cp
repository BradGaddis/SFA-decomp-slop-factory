#include "types.h"

typedef struct {
    u8 pad00[0x06];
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
    u8 pad3a[0xF0 - 0x3A];
    f32 fF0[3];
    s16 fFC[3];
    u16 f102;
    u16 f104;
    s16 f106;
    u16 f108;
    s16 f10A;
    u32 f10C;
    u32 f110;
    u8 f114[0x16C];
} S;

typedef struct {
    f32 f00;
    f32 f04;
    u8 f08;
    u8 f09;
    u8 padA[2];
} Cell;

extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_8020B7C8[];
extern "C" u8 lbl_802344E0[];

extern "C" f32 lbl_803886FC;

extern "C" S *fn_8003D1D4(void *, u32, s32, u32);
extern "C" void fn_8009730C(void);
extern "C" void fn_80097308(void);
extern "C" void fn_800970F0(void);
extern "C" void fn_800970EC(void);
extern "C" void fn_800139B8(void *, void *, s32, void *);
extern "C" u32 fn_80067D2C(s32, void *, void *, s32, s32);
extern "C" void fn_80067A14(s16);

extern "C" S *fn_800976D0(u32 arg0, f32 *v, s16 *q, u32 arg3) {
    S *p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    Cell *cell;
    u8 *tbl;
    f32 zc;
    s32 i;
    s32 j;
    s32 n;

    if (p != 0) {
        p->f0e = 0x280;
        p->f1c = lbl_8020B7C8;
        p->f20 = (void *)fn_8009730C;
        p->f24 = (void *)fn_80097308;
        p->f2c = (void *)fn_800970F0;
        p->f28 = (void *)fn_800970EC;
        p->f06 |= 1;
        p->fF0[0] = v[0];
        p->fF0[1] = v[1];
        p->fF0[2] = v[2];
        p->fFC[0] = q[0];
        p->fFC[1] = q[1];
        p->fFC[2] = q[2];
        fn_800139B8((u8 *)p + 0xC0, p->fFC, 4, p->fF0);
        p->f104 = 0;
        p->f106 = 0;
        p->f108 = arg3;
        p->f102 = 0;
        p->f10C = 0;
        p->f110 = 0;
        p->f10A = (s16)fn_80067D2C(0x1B0, p, (u8 *)p + 0xC0, 0, 0x1FF);
        fn_80067A14(p->f10A);
        zc = lbl_803886FC;
        cell = (Cell *)p->f114;
        tbl = lbl_802344E0;
        n = 0;
        for (i = 0; i < 6; i++) {
            for (j = 0; j < 5; j++) {
                cell->f08 = 0;
                cell->f00 = zc;
                cell->f04 = zc;
                cell->f09 = *tbl;
                if ((s8)*tbl != 0) {
                    p->f106++;
                }
                if (++n >= 10) {
                    n = 0;
                }
                cell++;
                tbl++;
            }
        }
    }
    return p;
}
