#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 fn_19_62E0(u16 arg0);

typedef struct {
    u8  f00;
    u8  pad01[3];
    s32 f04;
    s32 f08;
    u16 f0C;
    u16 pad0E;
    s32 f10;
    s32 f14;
    s32 f18;
    u8  f1C;
    u8  f1D;
    u8  pad1E[2];
    s32 f20;
    s32 f24;
    u8  f28;
    u8  pad29;
    s16 f2A;
    u8  pad2C[4];
    s32 f30;
    u8  pad34[6];
    u8  f3A;
    u8  pad3B;
    u8  f3C;
    u8  pad3D;
    u16 f3E;
    u8  pad40[0xC];
} Chan;

typedef struct {
    u8   pad000[0x178];
    Chan ch[3];
} Bss;

typedef struct {
    u8   b[0xD6];
} Sub60;

typedef struct {
    u8    pad000[0x60];
    Sub60 sub60;
    u8    pad136[0x2A];
    u8    tbl160[0x20];
    u8    pad180[0x22C];
    s32   f3AC;
    s32   f3B0;
    u8    pad3B4[0xC];
    f32   tbl3C0[0x10];
} Data388;

extern Bss lbl_19_bss_18;
extern Data388 lbl_19_data_B388;

void fn_19_6600(u16 arg0, u8 arg1) {
    Bss *bss = &lbl_19_bss_18;
    Data388 *dat = &lbl_19_data_B388;
    u8 *sub = (u8 *)&lbl_19_data_B388 + 0x60;
    u16 ch = arg0 - 0xC0;
    Chan *p;
    u8 *s;
    u8 old;
    s32 sel;

    s = NULL;
    if (ch <= 3) {
        s = sub + 0xC0;
        p = &bss->ch[0];
        sel = 0;
    } else if ((ch <= 7) != 0) {
        s = sub + 0xC4;
        p = &bss->ch[1];
        sel = 1;
    }

    if (ch == 0x11) {
        bss->ch[2].f3E = (s16)((arg1 << 6) & 0x3FC0);
        return;
    }
    if (ch == 0x15) {
        if (!(arg1 & 1)) {
            bss->ch[0].f00 = 0;
        }
        if (!(arg1 & 2)) {
            bss->ch[1].f00 = 0;
        }
        return;
    }
    if (s == NULL) {
        return;
    }
    switch (ch & 3) {
    case 0:
        p->f3C = (u8)((s[0] >> 6) & 3);
        old = p->f28;
        p->f28 = (u8)(((s[0] >> 4) & 1) ^ 1);
        p->f14 = (s[0] >> 5) & 1;
        if (p->f14) p->f1D = (u8)((f32 *)((u8 *)dat + 0x3C0))[s[0] & 0xF];
        if (p->f28 == 0 && p->f00 == 1) {
            p->f1C = (u8)((f32 *)((u8 *)dat + 0x3C0))[s[0] & 0xF];
            return;
        }
        p->f24 = dat->f3B0 * ((s[0] & 0xF) + 1);
        if (old != 0) {
            return;
        }
        p->f2A = 0xF;
        p->f20 = 0;
        return;
    case 2:
        p->f0C = (u16)(((s[3] << 8) & 0x700) | s[2]);
        p->f08 = fn_19_62E0(p->f0C);
        return;
    case 3:
        p->f0C = (u16)(((s[3] << 8) & 0x700) | s[2]);
        p->f08 = fn_19_62E0(p->f0C);
        p->f18 = ((u8 *)((u8 *)dat + 0x160))[(s[3] >> 3) & 0x1F];
        p->f10 = dat->f3AC * p->f18;
        if (p->f00 == 0 && p->f3E == 0) {
            p->f04 = 0;
        }
        if (sel == 0) {
            old = sub[0xD5] & 1;
        }
        if (sel == 1) {
            old = (sub[0xD5] >> 1) & 1;
        }
        if (old != 0) {
            p->f00 = 1;
        }
        if (!((s[0] >> 4) & 1)) {
            p->f1C = (u8)((f32 *)((u8 *)dat + 0x3C0))[0xF];
        } else {
            p->f1C = p->f1D;
        }
        p->f2A = 0xF;
        p->f20 = 0;
        p->f30 = 0;
        p->f3A = 0;
        return;
    default:
        return;
    }
}
