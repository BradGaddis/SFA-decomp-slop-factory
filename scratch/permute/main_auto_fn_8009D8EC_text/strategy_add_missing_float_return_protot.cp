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
    u8 pad30[0xC0 - 0x30];
    f32 fC0;
    f32 fC4;
    f32 fC8;
    f32 fCC;
    f32 fD0;
    f32 fD4;
    s16 fD8;
    s16 fDA;
    s16 fDC;
    s16 fDE;
    s16 fE0;
    s16 fE2;
    u8 padE4[0x114 - 0xE4];
    f32 f114;
    f32 f118;
    f32 f11c;
    f32 f120;
    f32 f124;
    f32 f128;
    f32 f12c;
    f32 f130;
    f32 f134;
    s16 f138;
    s16 f13a;
    s16 f13c;
    s16 f13e;
    u32 f140;
    u8 pad144[0x148 - 0x144];
    u32 f148;
    f32 f14c;
} P;

typedef struct {
    f32 f00;
    f32 f04;
    s32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1c;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2c;
} Row;

typedef struct {
    u8 pad00[0x38];
    s16 f38;
} Obj;

extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_80234D20[];
extern "C" u8 lbl_8020B8B8[];

extern "C" __declspec(section ".sdata") f32 lbl_80385FB4;
extern "C" f32 lbl_80388990;
extern "C" f32 lbl_803889C8;

extern "C" __declspec(section ".sdata") u8 lbl_803889C0[];

extern "C" P *fn_8003D1D4(void *, void *, s32, u32);
extern "C" void fn_80106DBC(s32 *, f32 *);
extern "C" s32 fn_80015AFC(s32);
extern "C" void fn_8001747C(void *, s32, ...);
extern "C" void fn_800139B8(void *, void *, s32, void *);
extern "C" void fn_8009D054(void);
extern "C" void fn_8009D058(void);
extern "C" void fn_8009D224(void);
extern "C" void fn_8009D228(void);

extern "C" void fn_8009D8EC(Obj *arg0) {
    Row *row;
    P *p;
    s32 t;
    s32 i;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 m;
    f32 zz;
    s16 v;

    fn_80106DBC(&t, &lbl_80385FB4);
    lbl_80385FB4 = lbl_80385FB4 + (f32)t;
    if ((u32)arg0->f38 >= 0xA) {
        return;
    }
    row = (Row *)(lbl_80234D20 + arg0->f38 * 0x30);
    if (lbl_80385FB4 >= row->f00) {
        m = lbl_80388990;
        for (i = 0; i < row->f08; i++) {
            w = row->f04;
            x = row->f0C + row->f24 * (f32)(fn_80015AFC(0) - 0x80) * m;
            y = row->f10 + row->f28 * (f32)(fn_80015AFC(0) - 0x80) * m;
            z = row->f14 + row->f2c * (f32)(fn_80015AFC(0) - 0x80) * m;
            v = (s16)(fn_80015AFC(0) << 8);
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (p != 0) {
                p->f0e = 0x150;
                p->f1c = lbl_803889C0;
                p->f20 = (void *)fn_8009D228;
                p->f24 = (void *)fn_8009D224;
                p->f28 = (void *)fn_8009D054;
                p->f2c = (void *)fn_8009D058;
                p->f06 |= 1;
                p->fC0 = x;
                p->fC4 = y;
                p->fC8 = z;
                p->fD8 = 0;
                p->fDA = v;
                p->fDC = 0;
                p->f12c = x;
                p->f130 = y;
                p->f134 = z;
                p->f114 = row->f18;
                p->f118 = row->f1c;
                p->f11c = row->f20;
                p->f120 = row->f24;
                p->f124 = row->f28;
                p->f128 = row->f2c;
                zz = lbl_803889C8;
                p->fCC = zz;
                p->fD0 = zz;
                p->fD4 = zz;
                p->fDE = 0;
                p->fE0 = 0;
                p->fE2 = 0;
                p->f13e = (s16)(fn_80015AFC(0) << 8);
                p->f140 = fn_80015AFC(0) << 6;
                p->f13c = 1;
                p->f138 = 0;
                p->f13a = (s16)((fn_80015AFC(0) >> 2) + 0xE0);
                p->f148 = fn_80015AFC(0) << 12;
                p->f14c = w;
                fn_800139B8((u8 *)p + 0xE4, (u8 *)p + 0xD8, 4, (u8 *)p + 0xC0);
            }
        }
        fn_8001747C(lbl_8020B8B8, arg0->f38);
        arg0->f38 = arg0->f38 + 1;
    }
}
