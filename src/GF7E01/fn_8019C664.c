#include "types.h"

extern u8 lbl_802169E8[];
extern u8 lbl_8034C550[];

s32 fn_8019E0D8(u8 *, s32, s16 *, u8 *, u8 *, u8 *, u8 *, u32 *, u32 *, s32 *);
s32 fn_8019E040(u8 *, s32, u8 *, u8 *);
s32 fn_8019E090(u8 *, s32, u16 *);
s32 fn_8019DF70(u16 *, s32, u16 *, u16 *);
void fn_8019E988(u8 *, u8 *);
s32 fn_801F7320(u8 *, const char *, ...);
void fn_801A4B38(u32, s32, s32, s32);
void fn_801A4B90(u32, u32, s32);
void fn_801A4B6C(u32, void *, void *);
s32 fn_8019DE54(u8 *, s32, s32 *, s16 *, u16 *, u32 *, u32 *, u32 *, u32 *);
u32 fn_8019DCD4(u8 *, s32, u32 *, void *, s16 *, s16 *);

#define MAP(m, t, i) (*(s16 *)((u8 *)(m) + (s8)(t)[i] * 2))
#define TB(p, e) ((p)[(e) % 1024])

#define CHAIN(p, m, t, so, out)                                              \
    do {                                                                     \
        int _v;                                                              \
        _v = TB((p), (p)[so] * MAP((m), (t), 0));                            \
        _v = (s16)TB((p), _v * MAP((m), (t), 1));                                 \
        _v = (s16)TB((p), _v * MAP((m), (t), 2));                                 \
        _v = (s16)TB((p), _v * MAP((m), (t), 3));                                 \
        _v = (s16)TB((p), _v * MAP((m), (t), 4));                                 \
        _v = (s16)TB((p), _v * MAP((m), (t), 5));                                 \
        _v = (s16)TB((p), _v * MAP((m), (t), 6));                                 \
        (out) = TB((p), (s16)_v * MAP((m), (t), 7));                              \
    } while (0)

s32 fn_8019C664(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 out1;
    u8 out2;
    s16 unk;
    u16 d8[2];
    u16 d4[2];
    s16 hdr[4];
    s8 t1[16];
    s8 t2[16];
    s32 x;
    s32 y;
    s32 z;
    s32 st1;
    s32 st2;
    u8 *lbl;
    u8 *g;
    s16 *p;
    s16 *map;

    lbl = lbl_802169E8;
    g = (u8 *)lbl_8034C550;
    *(s16 *)(arg0 + 2) = 1;
    if (fn_8019E0D8(arg1, arg2, &unk, arg0 + 0xC, arg0 + 0xD, arg0 + 0xF,
                    arg0 + 0xE, (u32 *)(arg0 + 0x14), (u32 *)(arg0 + 0x18),
                    (s32 *)(arg0 + 0x10)) < 0) {
        return 0;
    }
    if (*(s8 *)(arg0 + 0xC) > 4) {
        if (*(u32 *)(arg0 + 0xB4) == 0) {
            fn_8019E988(lbl + 0x838, lbl + 0x858);
            return -1;
        }
        *(u8 *)(arg0 + 0xD) = 8;
        *(u8 *)(arg0 + 0xF) = *(u8 *)(arg0 + 0xE) * 0xC0;
        *(s32 *)(arg0 + 0x10) = 0x60;
        *(s16 *)(arg0 + 0x98) = 0xA;
        *(s16 *)(arg0 + 0x1C) = 0;
        *(s16 *)(arg0 + 0x24) = 0;
        *(s16 *)(arg0 + 0x26) = 0;
        *(s32 *)(arg0 + 0x20) = 0;
        *(s32 *)(arg0 + 0x28) = 0;
        *(s32 *)(arg0 + 0x2C) = 0;
        *(s32 *)(arg0 + 0x30) = 0;
        *(s32 *)(arg0 + 0x34) = 0;
        *(s32 *)(arg0 + 0x88) = 0;
        if (fn_8019E040(arg1, arg2, &out1, &out2) < 0) {
            return 0;
        }
        hdr[0] = 0;
        if (out1 < 4) {
            hdr[1] = 0;
            hdr[2] = 0;
            hdr[3] = 0;
        } else if (out2 >= 0x10) {
            fn_801F7320((u8 *)t1, (const char *)(lbl + 0x830),
                        *(u32 *)(arg0 + 0x18));
            if (*(s32 *)(g + 0x0) == 0) {
                *(s32 *)(g + 0x0) = 1;
            }
            hdr[1] = 0;
            hdr[2] = 0;
            hdr[3] = 0;
            p = (s16 *)(lbl + 0x30);
            map = (s16 *)((u8 *)p + 0x100);
            CHAIN(p, map, t1, 0x100, hdr[1]);
            CHAIN(p, map, t1, 0x200, hdr[2]);
            st1 = 0;
            CHAIN(p, map, t1, 0x300, hdr[3]);
        } else if (out2 >= 8) {
            if (*(s16 *)(arg0 + 0xA0) == 0 && *(s16 *)(arg0 + 0xA2) == 0 &&
                *(s16 *)(arg0 + 0xA4) == 0) {
                *(s16 *)(arg0 + 0xA0) = *(s16 *)(g + 0x18);
                *(s16 *)(arg0 + 0xA2) = *(s16 *)(g + 0x1A);
                *(s16 *)(arg0 + 0xA4) = *(s16 *)(g + 0x1C);
            }
            hdr[1] = *(s16 *)(arg0 + 0xA0);
            hdr[2] = *(s16 *)(arg0 + 0xA2);
            hdr[3] = *(s16 *)(arg0 + 0xA4);
        } else {
            hdr[1] = 0;
            hdr[2] = 0;
            hdr[3] = 0;
        }
        if (st1 < 0) {
            return -1;
        }
        if (*(u32 *)(g + 0xC) != 0) {
            ((void (*)(u32, s16 *)) * (u32 *)(g + 0xC))(
                *(u32 *)(arg0 + 0xB4), hdr);
        }
        goto tail;
    }
    if (fn_8019E040(arg1, arg2, &out1, &out2) < 0) {
        return 0;
    }
    if (out1 < 4) {
        x = 0;
        y = 0;
        z = 0;
    } else if (out2 >= 0x10) {
        fn_801F7320((u8 *)t2, (const char *)(lbl + 0x830),
                    *(u32 *)(arg0 + 0x18));
        if (*(s32 *)(g + 0x0) == 0) {
            *(s32 *)(g + 0x0) = 1;
        }
        p = (s16 *)(lbl + 0x30);
        map = (s16 *)((u8 *)p + 0x100);
        CHAIN(p, map, t2, 0x100, x);
        CHAIN(p, map, t2, 0x200, y);
        st2 = 0;
        CHAIN(p, map, t2, 0x300, z);
    } else if (out2 >= 8) {
        if (*(s16 *)(arg0 + 0xA0) == 0 && *(s16 *)(arg0 + 0xA2) == 0 &&
            *(s16 *)(arg0 + 0xA4) == 0) {
            *(s16 *)(arg0 + 0xA0) = *(s16 *)(g + 0x18);
            *(s16 *)(arg0 + 0xA2) = *(s16 *)(g + 0x1A);
            *(s16 *)(arg0 + 0xA4) = *(s16 *)(g + 0x1C);
        }
        x = *(s16 *)(arg0 + 0xA0);
        y = *(s16 *)(arg0 + 0xA2);
        z = *(s16 *)(arg0 + 0xA4);
    } else {
        x = 0;
        y = 0;
        z = 0;
    }
    if (st2 < 0) {
        return -1;
    }
    fn_801A4B38(*(u32 *)(arg0 + 8), x, y, z);
    if (fn_8019E090(arg1, arg2, (u16 *)(arg0 + 0x1C)) < 0) {
        return 0;
    }
    if (fn_8019DF70((u16 *)arg1, arg2, d8, d4) < 0) {
        return 0;
    }
    fn_801A4B90(*(u32 *)(arg0 + 8), *(u32 *)(arg0 + 0x14),
                *(s16 *)(arg0 + 0x1C));
    fn_801A4B6C(*(u32 *)(arg0 + 8), d8, d4);
    fn_8019DE54(arg1, arg2, (s32 *)(arg0 + 0x20), (s16 *)(arg0 + 0x24),
                (u16 *)(arg0 + 0x26), (u32 *)(arg0 + 0x28),
                (u32 *)(arg0 + 0x2C), (u32 *)(arg0 + 0x30),
                (u32 *)(arg0 + 0x34));
    fn_8019DCD4(arg1, arg2, (u32 *)(arg0 + 0xC0), arg0 + 0xC4,
                (s16 *)(arg0 + 0xD4), (s16 *)(arg0 + 0xD6));
    *(s16 *)(arg0 + 0x98) = 0;
tail:
    *(s32 *)(arg0 + 0x50) = *(s8 *)(arg0 + 0xE);
    *(s32 *)(arg0 + 0x54) = *(s8 *)(arg0 + 0xF);
    *(s32 *)(arg0 + 0x58) = *(s32 *)(arg0 + 0x10);
    *(s32 *)(arg0 + 0x5C) = *(s32 *)(arg0 + 0x3C);
    *(s32 *)(arg0 + 0x60) = *(s32 *)(arg0 + 0x40);
    *(s32 *)(arg0 + 0x64) = *(s32 *)(arg0 + 0x44);
    *(s32 *)(arg0 + 0x8C) = 0;
    return unk;
}