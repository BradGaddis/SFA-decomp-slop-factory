#include "types.h"

typedef struct {
    u8 pad[0xB0];
    unsigned b0 : 1;
    unsigned b1 : 1;
    unsigned b2 : 1;
    unsigned b3 : 1;
    unsigned b4 : 1;
    unsigned b5 : 1;
    unsigned b6 : 1;
    unsigned b7 : 1;
} FlagsB0;

extern u8 lbl_13_bss_450[];
extern u16 lbl_13_bss_46C;
extern u8 lbl_13_bss_460[];
extern u8 lbl_13_bss_478[];
extern u8 lbl_13_data_148[];
extern s16 lbl_13_data_150;
extern u32 lbl_13_rodata_3D0[];
extern u8 lbl_13_rodata_4F8[];
extern const f32 lbl_13_rodata_6A0;
extern const f32 lbl_13_rodata_6A4;
extern const f32 lbl_13_rodata_6A8;
extern const f32 lbl_13_rodata_6AC;
extern const f32 lbl_13_rodata_6B0;
extern const f32 lbl_13_rodata_6BC;
extern f32 lbl_13_rodata_6C4;
extern f32 lbl_13_rodata_6D0;
extern const f32 lbl_13_rodata_6E4;
extern f32 lbl_13_rodata_6E8;
extern f32 lbl_13_rodata_708;
extern f32 lbl_13_rodata_728;
extern f32 lbl_13_rodata_73C;
extern f32 lbl_13_rodata_748;
extern f32 lbl_13_rodata_74C;
extern const f32 lbl_13_rodata_750;
extern f32 lbl_13_rodata_754;
extern f32 lbl_13_rodata_758;
extern u8 lbl_80230734[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802A3050[];
extern u8 lbl_802B2900[];
extern s32 lbl_80385AF4;
extern f32 lbl_80385B08;
extern u8 lbl_80386170[];

extern void fn_13_5258(void);
extern void fn_13_57FC(void);
extern void fn_13_5BA0(void *);
extern void fn_8001FDE0(void *);
extern void *fn_8003D1D4(void *, u32, s32, u32);
extern u32 fn_8002010C(void *, u32, u32);
extern s32 fn_800203E4(s32);
extern void fn_80020FD4(void *, s32, void *, void *);
extern s32 fn_8001D1FC(void);
extern void fn_80030C70(void *, void *, s16 *, s16 *, f32 *);
extern void fn_80030D10(void *, s16, s16, f32);
extern u32 fn_80031848(s32, s32, s32, s32);
extern f32 fn_800317AC(s32, f32, f32, f32);
extern void fn_800319F0(void *, void *, void *);
extern void fn_8015D214(void *);
extern void fn_8015EA1C(void *, void *);
extern void fn_8015E8A8(void *, const void *, const void *);
extern void fn_8015E874(void *, void *, void *);
extern void fn_8015E8DC(void *, const void *, f32);
extern u32 fn_8015E904(void *, const void *);
extern f32 fn_8015ECE4(void *);
extern f32 fn_8015EFD0(s32);
extern f32 fn_8015F068(s32);
extern void fn_80106DBC(s32 *, f32 *);
extern void fn_80106DE0();
extern void fn_80094D18();
extern void fn_800940CC(void *, void *, void *);
extern void fn_80094654(void *, f32);
extern s32 fn_80091020(s32, f32);
extern s32 fn_800911D4(u32, u32, u32, u32, f32, f32);
extern void fn_800D335C(void *, void *, void *, u32, void *, u32, u32, u32, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D32DC(void *, u32, f32, f32);
extern void fn_800D22B4(void *, f32, f32);
extern void fn_800D23DC(void *, f32);
extern void fn_800D24DC();
extern void fn_800D1EF8(void *, s8);
extern void fn_800FCC9C(f32);
extern void fn_800FE83C(s32, s32, f32, f32, f32);
extern void memset(void *, s32, u32);

void fn_13_8D0C(u8 *arg0)
{
    u8 *self;
    u8 *base;
    u32 *p;
    f32 t;
    s32 a;
    s32 b;
    s32 dd;
    s16 n;
    s32 i;
    u8 v;
    s32 off;
    f32 f30;
    f32 f31;
    f32 scale;
    u32 *h;
    u32 *h2;
    s16 tmp;
    s32 st;
    s8 sp8[352] __attribute__((aligned(16)));
#define S(o) (*(u32 *)(self + (o)))
#define SF(o) (*(f32 *)(self + (o)))
#define SS(o) (*(s16 *)(self + (o)))
#define SU(o) (*(u16 *)(self + (o)))
#define SU8(o) (*(u8 *)(self + (o)))
#define SS8(o) (*(s8 *)(self + (o)))
#define SO(o) (sp8 + ((o) - 0x10))
#define W(off) (*(s32 *)(SO(off)))
#define WF(off) (*(f32 *)(SO(off)))
#define WP(off) (*(void **)(SO(off)))

    self = arg0;
    base = lbl_13_bss_478;
    p = *(u32 **)lbl_13_bss_450;
    if ((p != NULL) && (*p == *(u32 *)(lbl_13_bss_450 + 4))) {

    } else {
        p = NULL;
    }
    if (p != NULL) {
        fn_8001FDE0(self);
        SF(0x10C) = SF(0x10C) - lbl_80385B08;
        switch (S(0x34)) {
        case 0:
            SS8(0x223) = 0;
            if ((lbl_13_bss_46C > 0x10EA) && (lbl_13_bss_46C < 0x1324)) {
                S(0x34) = 6;
            } else {
                tmp = lbl_13_data_150;
                if ((tmp >= 0) && (SS(0xDE) > 0)) {
                    SS(0x21C) = tmp;
                    lbl_13_data_150 = -1;
                    S(0x34) = 1;
                }
                SS(0x1EE) = 0x7FFF;
                SU(0xE2) = 0;
            }
            break;
        case 1:
            {
            u32 *tab = (u32 *)(base + 0x260);
            s16 *tab2 = (s16 *)(base + 0x2B0);
            S(0x218) = tab[SS(0x21C)];
            SS(0x220) = tab2[SS(0x21C)];
            }
            SS(0x21E) = 0;
            S(0x34) = S(0x34) + 1;
            /* fallthrough */
        case 2:
            if (SS(0x21E) < SS(0x220)) {
                fn_13_5BA0(self);
                S(0x34) = S(0x34) + 1;
            } else {
                S(0x34) = 0;
                break;
            }
            /* fallthrough */
        case 3:
            SF(0x20C) = SF(0x20C) + SF(0x210);
            if (SF(0x20C) > lbl_13_rodata_6BC) {
                SF(0x20C) = lbl_13_rodata_6BC;
            }
            t = (lbl_13_rodata_6BC - (f32)fn_8015EFD0((s32)(lbl_13_rodata_708 * SF(0x20C)))) * lbl_13_rodata_6A4;
            a = S(0x1F0);
            b = S(0x1FC);
            if ((t >= lbl_13_rodata_6BC) != 0) {
            } else {
                dd = (u16)(a - b);
                if ((s32)dd >= 0x8000) {
                    dd -= 0x10000;
                }
                a = (s32)(u16)((s32)(t * (f32)dd) + b);
            }
            S(0x160) = a;
            a = S(0x1F4);
            b = S(0x200);
            if (lbl_13_rodata_6BC <= t) {
            } else {
                dd = (u16)(a - b);
                if ((s32)dd >= 0x8000) {
                    dd -= 0x10000;
                }
                a = (s32)(u16)((s32)(t * (f32)dd) + b);
            }
            S(0x164) = a;
            f31 = SF(0x204);
            SF(0x168) = t * (SF(0x1F8) - f31) + f31;
            if ((SU(0xE2) > SS(0x1EE)) || (SS(0xDE) <= 0)) {
                S(0x34) = 4;
            } else if (SF(0x20C) >= lbl_13_rodata_6BC) {
                S(0x34) = 2;
            }
            break;
        case 4:
            S(0x34) = 4;
            if (SF(0x168) >= lbl_13_rodata_748) {
                SF(0x168) = lbl_13_rodata_748;
            }
            W(0x38) = 0;
            W(0x3C) = -1;
            fn_800D335C(SO(0x40), SO(0x38), self, 0xF1, lbl_802A2B50, 0, 0, 1, lbl_13_rodata_6D0);
            W(0x48) = W(0x38);
            W(0x4C) = W(0x3C);
            fn_800D2EF8(SO(0x48), self + 0x40);
            fn_80094D18(base + 0x192C, 0x1B);
            SF(0x10C) = lbl_13_rodata_6BC;
            SU8(0x222) = 1;
            SS8(0x223) = 1;
            SU8(0x224) = 0;
            S(0x34) = S(0x34) + 1;
            /* fallthrough */
        case 5:
            SU(0xE2) = 0;
            SF(0x168) = lbl_13_rodata_73C * lbl_80385B08 + SF(0x168);
            if (SF(0x168) > lbl_13_rodata_74C) {
                SF(0x168) = lbl_13_rodata_74C;
            }
            if (SF(0x10C) <= lbl_13_rodata_6A0) {
                S(0x34) = 0;
                SU8(0x222) = 0;
            }
            break;
        case 6:
            SS8(0x223) = 1;
            SF(0x184) = lbl_13_rodata_6E4;
            SS(0x1EE) = *(s16 *)((u8 *)lbl_13_data_148 + 2);
            SF(0x208) = lbl_13_rodata_750;
            fn_80094D18(base + 0x192C, 0x18, lbl_13_data_148);
            S(0x34) = S(0x34) + 1;
            /* fallthrough */
        case 7:
            SF(0x208) = SF(0x208) - lbl_13_rodata_6C4 * lbl_80385B08;
            if (SF(0x208) < lbl_13_rodata_754) {
                fn_80094D18(base + 0x192C, 0x1A);
                SF(0x208) = lbl_13_rodata_754;
                SF(0x10C) = lbl_13_rodata_6B0;
                S(0x34) = S(0x34) + 1;
                SF(0x184) = lbl_13_rodata_6A4;
            }
            break;
        case 8:
            if (SF(0x10C) <= lbl_13_rodata_6A0) {
                fn_80094D18(base + 0x192C, 0x15);
                h = fn_8003D1D4(lbl_802B2900, (u32)self, -1, 0x400);
                if (h != NULL) {
                    *(void **)((u8 *)h + 0x20) = (void *)fn_13_57FC;
                    *(void **)((u8 *)h + 0x38) = self;
                    if (self != NULL) {
                        *(u32 *)((u8 *)h + 0x3C) = *(u32 *)self;
                    }
                    *(void **)((u8 *)h + 0x4C) = lbl_13_rodata_4F8;
                    h2 = fn_8003D1D4(lbl_802B2900, S(0x250), -1, 0x400);
                    if (h2 != NULL) {
                        fn_8002010C(h2, 1, 0);
                        *(void **)((u8 *)h2 + 0x20) = (void *)fn_13_5258;
                        *(u16 *)((u8 *)h2 + 6) = *(u16 *)((u8 *)h2 + 6) & 0xFFFE;
                        ((FlagsB0 *)h2)->b7 = 1;
                        *(f32 *)((u8 *)h2 + 0x80) = lbl_13_rodata_6A8;
                        *(f32 *)((u8 *)h2 + 0x88) = lbl_13_rodata_6AC;
                        *(void **)((u8 *)h2 + 0xC8) = self;
                        if (self != NULL) {
                            *(u32 *)((u8 *)h2 + 0xCC) = *(u32 *)self;
                        }
                        *(f32 *)((u8 *)h2 + 0xD0) = lbl_13_rodata_6B0;
                    }
                }
                SF(0x10C) = lbl_13_rodata_6B0;
                S(0x34) = S(0x34) + 1;
            }
            break;
        case 9:
            if (SF(0x10C) <= lbl_13_rodata_6A0) {
                S(0x34) = 0xC;
            }
            break;
        case 12:
            fn_80094D18(base + 0x192C, 0xB);
            S(0x34) = S(0x34) + 1;
            break;
        case 13:
            SF(0x208) = SF(0x208) + lbl_13_rodata_6A4 * lbl_80385B08;
            if (SF(0x208) >= lbl_13_rodata_750) {
                SF(0x208) = lbl_13_rodata_750;
                fn_80094D18(base + 0x192C, 0xD);
                if (lbl_13_bss_46C > 0x1518) {
                    S(0x34) = 0;
                } else {
                    S(0x34) = 6;
                }
            }
            break;
        case 14:
            SU(0xE2) = 0;
            SF(0x10C) = lbl_13_rodata_6B0;
            SU8(0x222) = 1;
            SU8(0x224) = 0;
            W(0x20) = 0;
            W(0x24) = -1;
            fn_800D335C(SO(0x28), SO(0x20), self, 0xF1, lbl_802A2B50, 0, 0, 1, lbl_13_rodata_6D0);
            W(0x30) = W(0x20);
            W(0x34) = W(0x24);
            fn_800D2EF8(SO(0x30), self + 0x40);
            fn_80094D18(base + 0x192C, 0x1B);
            S(0x34) = S(0x34) + 1;
            break;
        case 15:
            SF(0x208) = SF(0x208) + lbl_13_rodata_6A4 * lbl_80385B08;
            if (SF(0x208) > lbl_13_rodata_750) {
                SF(0x208) = lbl_13_rodata_750;
                SU8(0x222) = 0;
                if (SS(0xDE) > 0) {
                    if ((lbl_13_bss_46C > 0x1518) != 0) {
                        S(0x34) = 0;
                    } else {
                        S(0x34) = 6;
                    }
                }
            }
            break;
        }
        st = S(0x34);
        if ((st >= 6) && (st <= 0xF)) {
            fn_80106DBC((s32 *)(SO(0x1C)), (f32 *)(SO(0x18)));
            f31 = WF(0x18) + (f32)W(0x1C);
            WF(0x18) = f31;
            f31 = f31 - SF(0x208);
            WF(0x18) = f31;
            a = (s32)f31;
            W(0x1C) = a;
            WF(0x18) = f31 - (f32)a;
            fn_80106DE0((f32 *)(SO(0xF0)), a);
            SF(0x120) = WF(0xF0);
            SF(0x124) = WF(0xF4);
            SF(0x128) = WF(0xF8);
            if (((s32)S(0x34) <= 0xD) && ((SU(0xE2) > SS(0x1EE)) || (SS(0xDE) <= 0))) {
                S(0x34) = 0xE;
                SU(0xE2) = 0;
            }
            fn_80030C70(self + 0x120, (u8 *)p + 0x40, (s16 *)(SO(0x12)), (s16 *)(SO(0x10)), (f32 *)(SO(0x14)));
            S(0x160) = *(s16 *)(SO(0x12));
            S(0x164) = *(s16 *)(SO(0x10));
            SF(0x168) = WF(0x14);
        } else {
            fn_8015D214((u8 *)p + 0x40);
            fn_80030D10(self + 0x100, (s16)S(0x160), (s16)S(0x164), SF(0x168));
            fn_8015EA1C(self + 0x120, self + 0x100);
            SF(0x184) = lbl_13_rodata_6E4;
        }
        {
        u8 *st = base + 0x192C;
        if (*(s8 *)(st + 0x21) != 0) {
            tmp = *(s16 *)(st + 6);
            i = -1;
            switch (tmp) {
            case 23:
                i = 0x66;
                break;
            case 22:
                i = 0x69;
                break;
            case 21:
                i = 0x67;
                break;
            case 14:
                i = 0x68;
                break;
            case 24:
                i = 0x6B;
                break;
            case 28:
                i = 0x6C;
                break;
            case 31:
                i = 0x6C;
                break;
            case 27:
                i = 0x6D;
                break;
            }
            if (i >= 0) {
                fn_80091020(SS(0x234), lbl_13_rodata_6A0);
                SS(0x234) = fn_800911D4((u32)i, (u32)(self + 0x80), 0, 0, lbl_13_rodata_6BC, lbl_13_rodata_6A0);
            }
        }
        }
        fn_80094654(base + 0x192C, lbl_13_rodata_6BC);
        fn_800940CC(base + 0x10EC, base + 0x192C, lbl_80230734 + 0x148);
        SF(0x140) = *(f32 *)(lbl_13_bss_460 + 0x0);
        SF(0x144) = *(f32 *)(lbl_13_bss_460 + 0x4);
        SF(0x148) = *(f32 *)(lbl_13_bss_460 + 0x8);
        SF(0x14C) = fn_800317AC(0x1AE, SF(0x14C), SF(0x150), lbl_13_rodata_6A0);
        SF(0x154) = fn_800317AC(0x1AE, SF(0x154), SF(0x158), lbl_13_rodata_6A0);
        fn_8015E8A8(SO(0xB8), self + 0x120, self + 0x110);
        scale = SF(0x14C) * lbl_80385B08;
        WF(0xB8) = WF(0xB8) * scale;
        WF(0xBC) = WF(0xBC) * scale;
        WF(0xC0) = WF(0xC0) * scale;
        fn_8015E8A8(SO(0xC4), self + 0x140, self + 0x130);
        fn_8015E874(SO(0xC4), SO(0xC4), SO(0xB8));
        fn_8015ECE4(SO(0xC4));
        scale = *(f32 *)SO(0xC4);
        if (scale > SF(0x154)) {
            fn_8015E8DC(SO(0xC4), SO(0xC4), SF(0x154) / scale);
        }
        SF(0x130) = SF(0x130) + WF(0xC4);
        SF(0x134) = SF(0x134) + WF(0xC8);
        SF(0x138) = SF(0x138) + WF(0xCC);
        fn_8015E8DC(SO(0xC4), self + 0x130, lbl_80385B08);
        SF(0x110) = SF(0x110) + WF(0xC4);
        SF(0x114) = SF(0x114) + WF(0xC8);
        SF(0x118) = SF(0x118) + WF(0xCC);
        fn_8015E8A8(SO(0xE0), (u8 *)p + 0x80, self + 0x110);
        fn_8015E904(SO(0xE0), SO(0xE0));
        fn_800319F0(self + 0x90, self + 0x94, SO(0xE0));
        SF(0x180) = fn_800317AC(0x1AE, SF(0x180), SF(0x184), lbl_13_rodata_6A0);
        SF(0x178) = SF(0x178) - lbl_80385B08;
        if (SF(0x178) <= lbl_13_rodata_6A0) {
            SF(0x178) = lbl_13_rodata_758 * (f32)fn_800203E4(0x7D0) + lbl_13_rodata_6A4;
            SS(0x174) = (s16)(fn_800203E4(0x1FFF) + 0x2000);
            tmp = SS(0x174);
            if (tmp & 1) {
                SS(0x174) = -tmp;
            }
        }
        SF(0x17C) = SF(0x17C) - lbl_80385B08;
        if (SF(0x17C) <= lbl_13_rodata_6A0) {
            SF(0x17C) = lbl_13_rodata_758 * (f32)fn_800203E4(0x7D0) + lbl_13_rodata_6A4;
            SS(0x176) = (s16)(fn_800203E4(0x1FFF) + 0x800);
            tmp = SS(0x176);
            if (tmp & 1) {
                SS(0x176) = -tmp;
            }
        }
        SS(0x170) = fn_80031848(SS(0x170), SS(0x174), 0x25, 0);
        SS(0x172) = fn_80031848(SS(0x172), SS(0x176), 0x25, 0);
        SS(0x16C) = SS(0x16C) + SS(0x170) / lbl_80385AF4;
        SS(0x16E) = SS(0x16E) + SS(0x172) / lbl_80385AF4;
        f30 = SF(0x180);
        f31 = fn_8015EFD0(SS(0x16C));
        WF(0xE0) = f30 * fn_8015EFD0(SS(0x16E)) * f31;
        /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        f31 = fn_8015EFD0(SS(0x16C));
        WF(0xE8) = f30 * fn_8015F068(SS(0x16E)) * f31;
        WF(0xE4) = f30 * fn_8015F068(SS(0x16C));
        fn_8015E874(self + 0x80, self + 0x110, SO(0xE0));
        if ((SS(0x188) != 0) && (SS(0xDE) > 0)) {
            SF(0xE8) = lbl_13_rodata_6BC;
            SS(0xDE) = SS(0xDE) - (SS(0x188) + 9) / 10;
            SU(0xE2) = SU(0xE2) + (SS(0x188) + 9) / 10;
            if (SS(0xDE) <= 0) {
                if (fn_8001D1FC() == -1) {
                    SS(0xDE) = 1;
                } else {
                    SS(0xDE) = 0;
                    fn_80020FD4(self, 6, self + 0x18C, self + 0x1B8);
                    SF(0x238) = lbl_13_rodata_6A0;
                }
            }
            memset(self + 0x18C, 0, 0x2C);
            memset(self + 0x1B8, 0, 0x24);
            SS(0x188) = 0;
        }
        if (SS(0xDE) <= 0) {
            SF(0x238) = SF(0x238) - lbl_80385B08;
            if (SF(0x238) <= lbl_13_rodata_6A0) {
                W(0xB0) = 0;
                W(0xB4) = -1;
                fn_800203E4(0x64);
                fn_800203E4(0x64);
                fn_800203E4(0x64);
                SF(0x238) = lbl_13_rodata_6A4 + (f32)fn_800203E4(0x32) / lbl_13_rodata_73C;
                fn_800D335C(SO(0xA8), SO(0xB0), self, 0x265, lbl_802A2B50, 0, 0, 1, lbl_13_rodata_6D0);
                W(0xA0) = W(0xB0);
                W(0xA4) = W(0xB4);
                fn_800D2EF8(SO(0xA0), self + 0x40);
            }
        }
        if (SS(0xE0) > 0) {
            fn_800FCC9C((f32)SS(0xE0) / (f32)SS(0xDE));
        }
        *(s16 *)(lbl_802A2D20 + 0xCC) = SS(0xDE);
        *(s16 *)(lbl_802A2D20 + 0xD0) = SS8(0x222);
        if (SS8(0x224) != 0) {
            h = *(u32 **)(self + 0x228);
            v = 0;
            if ((h != NULL) && (*h == S(0x22C))) {
                v = 1;
            }
            if ((v == 0)) {
                n = SS(0x220);
                i = 0;
                off = 0;
                while ((i < n) && (*(s16 *)(S(0x218) + off + 0x12) != 0xA)) {
                    off += 0x18;
                    i++;
                }
                if (i < n) {
                    f30 = *(f32 *)(S(0x218) + i * 0x18 + 0xC);
                    f31 = (f32)*(s16 *)(lbl_802A3050 + SS(0xF6) * 0x28 + 0x24) / lbl_13_rodata_73C;
                    W(0xD0) = lbl_13_rodata_3D0[0];
                    W(0xD4) = lbl_13_rodata_3D0[1];
                    W(0xD8) = lbl_13_rodata_3D0[2];
                    fn_800D335C(SO(0x98), self + 0x228, self, 0x263, SO(0xD0), 0, 0, 1, lbl_13_rodata_6A0);
                    W(0x90) = *(s32 *)(self + 0x228);
                    W(0x94) = S(0x22C);
                    fn_800D2EF8(SO(0x90), self + 0x40);
                    W(0x88) = *(s32 *)(self + 0x228);
                    W(0x8C) = S(0x22C);
                    fn_800D24DC(SO(0x88), f31 / f30);
                    h2 = *(u32 **)(self + 0x228);
                    W(0x80) = (s32)h2;
                    W(0x84) = S(0x22C);
                    fn_800D22B4(SO(0x80), lbl_13_rodata_6A0, lbl_13_rodata_6E8 / f30);
                    h2 = *(u32 **)(self + 0x228);
                    v = 0;
                    if ((h2 != NULL) && (*h2 == S(0x22C))) {
                        v = 1;
                    }
                    if (v) {
                        v = 0;
                        if ((h2 != NULL) && (*h2 == S(0x22C))) {
                            v = 1;
                        }
                        if (v) {

                        } else {
                            h2 = NULL;
                        }
                        fn_800D335C(SO(0x78), lbl_80386170, h2, 0x266, SO(0xD0), 0, 0, 1, lbl_13_rodata_6B0);
                        W(0x70) = *(s32 *)(lbl_80386170 + 0);
                        W(0x74) = *(s32 *)(lbl_80386170 + 4);
                        fn_800D2EF8(SO(0x70), self + 0x40);
                        W(0x68) = *(s32 *)(lbl_80386170 + 0);
                        W(0x6C) = *(s32 *)(lbl_80386170 + 4);
                        fn_800D32DC(SO(0x68), 1, lbl_13_rodata_6A0, lbl_13_rodata_728);
                        W(0x60) = *(s32 *)(lbl_80386170 + 0);
                        W(0x64) = *(s32 *)(lbl_80386170 + 4);
                        fn_800D1EF8(SO(0x60), 5);
                    }
                }
            }
        } else {
            h = *(u32 **)(self + 0x228);
            v = 0;
            if ((h != NULL) && (*h == S(0x22C))) {
                v = 1;
            }
            if (v) {
                W(0x58) = *(s32 *)(self + 0x228);
                W(0x5C) = S(0x22C);
                fn_800D23DC(SO(0x58), lbl_13_rodata_6D0);
                h2 = *(u32 **)(self + 0x228);
                W(0x50) = (s32)h2;
                W(0x54) = S(0x22C);
                fn_800D32DC(SO(0x50), 0, lbl_13_rodata_6A0, lbl_13_rodata_73C);
                *(u32 **)(self + 0x228) = NULL;
                h = *(u32 **)(self + 0x228);
                if (h != NULL) {
                    S(0x22C) = *h;
                } else {
                    S(0x22C) = 0xFFFFFFFF;
                }
            }
        }
        fn_800FE83C(S(0x94), 0x17, SF(0x80), SF(0x84), SF(0x88));
    }
}
