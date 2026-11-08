#include "types.h"

typedef struct { u8 msb : 1; u8 rest : 7; } Bits8;

extern u8 lbl_802B2900[];
extern u8 lbl_18_bss_268[];
extern u8 lbl_18_data_14[];
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(u8 *, s32, s32);
extern s32 fn_80067D2C(s32, u8 *, s32, u8 *, s32);
extern void fn_8001F4C0(u8 *, u32);
extern void fn_18_4C38(void);
extern void fn_8003D75C(void);
extern void fn_18_5DA8(void);
extern void fn_18_5E3C(void);
extern void fn_18_5DF4(void);
extern void fn_18_52D8(void);
extern void fn_18_55C4(void);
extern void fn_18_541C(void);

void fn_18_49F0(u8 *self, u8 a4, u8 a5, u8 a6, s16 a7, f32 f1) {
    u8 *p;
    s32 ta;
    u8 tb;
    u8 tc;
    s16 td;
    f32 tf;
    u8 *parent;

    p = NULL;

    *(u32 *)(self + 0x100) = *(u32 *)(*(u8 **)(self + 0x10) + 0x10);
    *(u8 *)(self + 0x104) = a4;
    *(u8 *)(self + 0x105) = a5;
    *(u8 *)(self + 0x106) = a6;
    *(s16 *)(self + 0x108) = a7;
    *(f32 *)(self + 0x10C) = f1;
    *(u32 *)(self + 0x20) = (u32)fn_18_4C38;
    ta = *(u8 *)(self + 0x104);
    tf = *(f32 *)(self + 0x10C);
    td = *(s16 *)(self + 0x108);
    tb = *(u8 *)(self + 0x106);
    tc = *(u8 *)(self + 0x105);
    parent = *(u8 **)(self + 0x10);
    if (ta < 0x13) {
        p = fn_8003D1D4(lbl_802B2900, self, -1, 0x120);
        if (p != NULL) {
            fn_8002010C(p, 4, 0);
            *(u32 *)(p + 0x24) = (u32)fn_8003D75C;
            *(u32 *)(p + 0x2C) = (u32)fn_18_5DA8;
            if (ta < 0x13) {
                u8 *e = lbl_18_data_14 + ta * 0x14;
                s32 v = *(s32 *)(e + 0);

                if (v >= 0) {
                    *(u32 *)(p + 0xA8) = v;
                } else {
                    *(u32 *)(p + 0xA8) = 0;
                    *(u32 *)(p + 0x2C) = 0;
                    *(u16 *)(p + 6) &= ~1;
                }
                *(f32 *)(p + 0x80) = *(f32 *)(e + 8);
                *(f32 *)(p + 0x84) = *(f32 *)(e + 0xC);
                *(f32 *)(p + 0x88) = *(f32 *)(e + 0x10);
                *(u32 *)(p + 0x98) = 0;
                *(u32 *)(p + 0x94) = 0;
                *(u32 *)(p + 0x90) = 0;
                ((Bits8 *)(p + 0xB0))->msb = 1;
                {
                    s32 w = *(s32 *)(e + 4);

                    if (w >= 0) {
                        if (w == 0x20D) {
                            *(u16 *)(p + 0xDC) =
                                fn_80067D2C(w, p, 0, p + 0x40, 0x1002);
                        } else {
                            *(u16 *)(p + 0xDC) =
                                fn_80067D2C(w, p, 0, p + 0x40, 0x19FF);
                            *(u16 *)(p + 0xC8) |= 0x2000;
                        }
                        *(u32 *)(p + 0x28) = (u32)fn_18_5E3C;
                    } else {
                        *(s16 *)(p + 0xDC) = -1;
                    }
                }
                *(u32 *)(p + 0xC4) = (u32)fn_18_5DF4;
                *(u8 *)(p + 0xCC) = 0x11;
            }
        }
    }
    if (p != NULL) {
        *(u8 *)(p + 0xAC) = 2;
        fn_8001F4C0(p, (u16)*(u32 *)(*(u8 **)lbl_18_bss_268 + 4));
        *(u16 *)(p + 0xE4) = (u16)*(u32 *)(*(u8 **)lbl_18_bss_268 + 8);
        *(u32 *)(p + 0xC4) = (u32)fn_18_52D8;
        *(u32 *)(p + 0x100) = *(u32 *)(parent + 0x10);
        *(u32 *)(p + 0x104) = (u32)parent;
        *(u8 *)(p + 0x108) = tc;
        *(u8 *)(p + 0x109) = tb;
        *(s16 *)(p + 0x10A) = td;
        *(f32 *)(p + 0x10C) = tf;
        *(u8 *)(p + 0x118) = 1;
        *(u32 *)(p + 0x20) = (u32)fn_18_55C4;
        *(u32 *)(p + 0x2C) = (u32)fn_18_541C;
    }
}
