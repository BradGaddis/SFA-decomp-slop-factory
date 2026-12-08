#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern u8 lbl_80213D60[];
__declspec(section ".data") extern u8 lbl_8025AE00[];
__declspec(section ".data") extern u8 lbl_802A2B60[];

extern const f32 lbl_8038552C;
extern s32 lbl_8038553C;
extern const f32 lbl_80385540;
extern u8 *lbl_80385DD0;
extern void *lbl_803861F0;
extern u32 lbl_803861F4;
extern s32 lbl_80389574;
extern s32 lbl_80389578;
extern u16 lbl_8038957C;
extern s32 lbl_80389588;
extern s32 lbl_8038958C;
extern s32 lbl_80389590;
extern s32 lbl_80389594;
extern s32 lbl_80389598;
extern s32 lbl_803895A0;
extern s32 lbl_803895A4;
extern const f32 lbl_803895A8;
extern const f32 lbl_803895B0;
extern f32 lbl_803895B4;
extern f32 lbl_803895B8;
extern f32 lbl_803895C4;
extern f32 lbl_803895F4;
extern const f32 lbl_803895F8;
extern f32 lbl_803895FC;
extern f32 lbl_80389600;
extern f32 lbl_80389610;
extern f32 lbl_80389620;
extern f32 lbl_80389624;
extern f32 lbl_80389628;
extern f32 lbl_8038964C;
extern f32 lbl_80389650;
extern f32 lbl_80389654;
extern f32 lbl_80389658;
extern f32 lbl_80389660;
extern f32 lbl_80389678;
extern f32 lbl_80389694;
extern f32 lbl_803896F0;
extern u32 lbl_8038B6C0;
extern u16 lbl_8038B6C4;

extern void fn_800D335C(void *out, void *in, u32 a, u32 line, void *c, void *d,
                         u32 e, u32 f, f32 pri);
extern void fn_800D1B50(void *pair, u32 a, void *s1, void *s2, u32 c);
extern void fn_800D20C8(void *pair, u32 a);
extern void fn_800D214C(void *pair, u32 a);
extern void fn_800D245C(void *pair, f32 pri);
extern void fn_800D1EF8(void *pair, s32 a);
extern void fn_800D1780(void *pair, u32 a, u32 b, u32 c, u32 d, s32 e);
extern void fn_800D1680(void *pair, s32 a, u32 b, f32 pri);
extern void fn_800F287C(void *p);
extern s32 fn_8015F1BC(f32 x, f32 y);
extern u32 fn_801F9500(void);
extern void fn_800ED048(void *p);
extern void fn_800E7128(void *self);

extern void fn_800E5710(void);
extern void fn_800E5730(void);
extern void fn_800E5B60(void);
extern void fn_800E5B80(void);
extern void fn_800E5D70(void);
extern void fn_800E6550(void);
extern void fn_800E4BE8(void);
extern void fn_800E4C08(void);
extern void fn_800E4390(void);
extern void fn_800E3DCC(void);
extern void fn_800E3DEC(void);
extern void fn_800E6A60(void);
extern void fn_800E74B0(void);

typedef struct { u32 a, b; } Pair;
#define W(off) (*(u32 *)(raw + ((off) - 8)))
#define P(off) (*(Pair *)(raw + ((off) - 8)))
typedef struct { u32 w[3]; } Blk3;
typedef struct { u32 w[12]; } Blk12;
#define B3P(off) (*(Blk3 *)(raw + ((off) - 8)))
#define B12P(off) (*(Blk12 *)(raw + ((off) - 8)))
#define UW(off) (*(u16 *)(raw + ((off) - 8)))
#define SF(ptype, off) (*(ptype)(self + (off)))

void fn_800E7584(u32 self, u32 arg1, u32 arg2) {
    u8 raw[0x2A8];
    u8 *g = lbl_80213D60;
    u8 *e = lbl_8025AE00;
    u32 __attribute__((aligned(16))) b;
    u32 q;
    u32 i;
    s32 n;
    s32 idx;
    u8 ok;
    f32 f0;
    f32 f1;
    f32 f2;

    {
        u32 t1 = (u32)(-1 - (s32)arg1);
        b = (t1 | (arg1 + 1)) >> 31;
    }
    if (b != 0) {
        SF(u32 *, 0x20) = 0;
        SF(u32 *, 0x28) = 0;
        SF(u32 *, 0x38) = arg1;
    }
    if (b == 0 && *(u8 *)(lbl_802A2B60 + 0x13F) != 1) {
        return;
    }

    switch (SF(s32 *, 0x38)) {
    case -1:
        break;
    case 0:
        SF(void **, 0x20) = (void *)fn_800E74B0;
        if (*(u8 *)(lbl_802A2B60 + 0x153) < 4) {
            q = self + 0x3C;
            fn_800D335C(&W(0x238), (void *)q, 0, 0x16F, 0, 0, 0, 1, lbl_803896F0);
            P(0x240) = * (Pair *)q;
            fn_800D1B50(&W(0x240), 2, g, 0, 0);
            P(0x248) = * (Pair *)q;
            fn_800D20C8(&W(0x248), 1);
            P(0x250) = * (Pair *)q;
            fn_800D245C(&W(0x250), lbl_80389610);
        }
        break;
    case 1:
        fn_800E7128((void *)self);
        break;
    case 2:
        f0 = lbl_803895A8;
        SF(void **, 0x20) = (void *)fn_800E6A60;
        SF(f32 *, 0x280) = lbl_803895B0;
        SF(f32 *, 0x288) = f0;
        SF(f32 *, 0x5C) = f0;
        SF(u32 *, 0x27C) = 0;
        {
            s32 count = 2 + (4 - (*(u8 *)(lbl_802A2B60 + 0x153) + (*(u8 *)(lbl_802A2B60 + 0x153) >= 4)));
            s32 val;
            i = 0;
            while ((s32)i < count) {
                f2 = *(f32 *)(e + 0xC);
                W(0x220) = lbl_8038B6C0;
                UW(0x224) = lbl_8038B6C4;
                if (f2 < f0) {
                    f32 fx = *(f32 *)(e + 8);
                    f32 fy = *(f32 *)(e + 0);
                    val = fn_8015F1BC(fx, fy);
                } else {
                    val = (s32)((lbl_803895C4 * f2) / lbl_803895B8);
                }
                UW(0x222) = (u16)val;
                fn_800D335C(&W(0x228), (void *)(self + 0x3C), 0, 0x2A4, e, &W(0x220), 4, 1,
                            *(f32 *)(e + 0x10));
                W(0x230) = SF(u32 *, 0x3C);
                W(0x234) = SF(u32 *, 0x40);
                fn_800D214C(&W(0x230), 0);
                self += 8;
                i++;
                e += 0x14;
            }
        }
        break;
    case 3:
        q = self + 0x3C;
        SF(void **, 0x20) = (void *)fn_800E6550;
        SF(f32 *, 0x58) = f1;
        f0 = lbl_803895A8;
        SF(f32 *, 0x60) = f0;
        SF(f32 *, 0x44) = f0;
        SF(f32 *, 0x48) = f0;
        SF(f32 *, 0x4C) = f0;
        SF(f32 *, 0x50) = f0;
        SF(f32 *, 0x54) = f0;
        SF(f32 *, 0x64) = f0;
        B3P(0x274) = *(Blk3 *)(g + 0x334);
        fn_800D335C(&W(0x200), (void *)q, 0, 0x158, &W(0x274), 0, 0, 1, lbl_8038552C);
        P(0x208) = * (Pair *)q;
        fn_800D214C(&W(0x208), 0);
        P(0x210) = * (Pair *)q;
        fn_800D20C8(&W(0x210), 1);
        P(0x218) = * (Pair *)q;
        fn_800D245C(&W(0x218), lbl_80389650);
        break;
    case 4:
        W(0x198) = 0;
        W(0x19C) = -1;
        SF(void **, 0x20) = (void *)fn_800E5D70;
        SF(u32 *, 0x3C) = ((u32)(0x30 - (u32)*(u8 *)(lbl_802A2B60 + 0x13C)) |
                           (u32)((u32)*(u8 *)(lbl_802A2B60 + 0x13C) - 0x30)) >>
                          31;
        if (SF(u32 *, 0x3C) == 0) {
            break;
        }
        q = self + 0x40;
        fn_800D335C(&W(0x1A0), (void *)q, 0, 0x16F, 0, 0, 0, 1, lbl_803895F4);
        P(0x1A8) = * (Pair *)q;
        fn_800D1B50(&W(0x1A8), 0xE, g + 0x340, 0, 0);
        P(0x1B0) = * (Pair *)q;
        fn_800D20C8(&W(0x1B0), 1);
        P(0x1B8) = * (Pair *)q;
        fn_800D245C(&W(0x1B8), lbl_80389620);
        q = self + 0x48;
        fn_800D335C(&W(0x1C0), (void *)q, 0, 0x16F, 0, 0, 0, 1, lbl_80389660);
        P(0x1C8) = * (Pair *)q;
        fn_800D1B50(&W(0x1C8), 8, g + 0x3E8, 0, 0);
        P(0x1D0) = * (Pair *)q;
        fn_800D20C8(&W(0x1D0), 1);
        P(0x1D8) = * (Pair *)q;
        fn_800D245C(&W(0x1D8), lbl_80389620);
        fn_800D335C(&W(0x1E0), &W(0x198), 0, 7, 0, 0, 0, 1, lbl_8038964C);
        P(0x1E8) = P(0x198);
        fn_800D1B50(&W(0x1E8), 0x15, g + 0x448, 0, 0);
        fn_800D335C(&W(0x1F0), &W(0x198), 0, 7, 0, 0, 0, 1, lbl_8038964C);
        P(0x1F8) = P(0x198);
        fn_800D1B50(&W(0x1F8), 4, g + 0x544, 0, 0);
        break;
    case 5: {
        u8 c;

        W(0x160) = 0;
        W(0x164) = -1;
        SF(void **, 0x20) = (void *)fn_800E5B80;
        c = (*(u8 *)(lbl_802A2B60 + 0x13D) == 0);
        W(0x014) = lbl_80389574;
        fn_800F287C(&W(0x014));
        SF(f32 *, 0x3C) = lbl_803895A8;
        if (c != 0) {
            fn_800D335C(&W(0x168), &W(0x160), 0, 0x151, 0, 0, 0, 1, lbl_80389620);
            P(0x170) = P(0x160);
            fn_800D1B50(&W(0x170), 3, g + 0x574, 0, 0);
            P(0x178) = P(0x160);
            fn_800D1780(&W(0x178), 0xEC, 0xFF, 0xD2, 0x8C, -1);
        }
        if (c == 0) {
            break;
        }
        fn_800D335C(&W(0x180), &W(0x160), 0, 0x152, 0, 0, 0, 1, lbl_80389694);
        P(0x188) = P(0x160);
        fn_800D1B50(&W(0x188), 6, g + 0x5AC, 0, 0);
        P(0x190) = P(0x160);
        fn_800D1780(&W(0x190), 0x41, 0xE6, 0x8C, 0x6E, -1);
        break;
    }
    case 6:
        SF(void **, 0x20) = (void *)fn_800E5B60;
        SF(f32 *, 0x3C) = lbl_803895A8;
        break;
    case 7: {
        f32 v;
        f32 w;
        f32 hi;
        f32 lo;
        f32 vn;
        f32 a0;
        f32 a1;
        f32 a2;
        u8 *q2;
        u8 *q3;

        SF(void **, 0x20) = (void *)fn_800E5730;
        if (lbl_8038553C == 0) {
            break;
        }
        f1 = (f32)lbl_8038553C;
        f0 = (f1 > lbl_80389660) ? lbl_80389660 : f1;
        n = (s32)f0;
        lbl_8038553C = n;
        SF(s32 *, 0x40) = n;
        q2 = (u8 *)self;
        q3 = (u8 *)self;
        idx = 0;
        i = 0;
        while ((s32)i < SF(s32 *, 0x40)) {
            f32 v = lbl_80385540;
            f32 vn = -v;
            s32 r;

            r = (s32)fn_801F9500();
            hi = lbl_80389660 + v;
            lo = lbl_80389660 - v;
            a1 = vn + (((v - vn) * (f32)r) / lbl_803895B4);
            r = (s32)fn_801F9500();
            a2 = lo + (((hi - lo) * (f32)r) / lbl_803895B4);
            r = (s32)fn_801F9500();
            a0 = vn + (((v - vn) * (f32)r) / lbl_803895B4);
            *(f32 *)(q2 + 0x44) = a0;
            *(f32 *)(q2 + 0x48) = a2;
            *(f32 *)(q2 + 0x4C) = a1;
            q2 += 0xC;
            *(u16 *)(q3 + 0x134) = 0;
            *(u16 *)(q3 + 0x136) = (u16)(idx / SF(s32 *, 0x40));
            idx += 0x10000;
            *(u16 *)(q3 + 0x138) = 0;
            q3 += 6;
            i++;
        }
        fn_800D335C(&W(0x150), &lbl_803861F0, 0, 0x182, 0, 0, 0, 1, lbl_80389678);
        ok = (lbl_803861F0 != 0) && (*(u32 *)lbl_803861F0 == lbl_803861F4);
        if (ok == 0) {
            break;
        }
        W(0x158) = (u32)lbl_803861F0;
        W(0x15C) = lbl_803861F4;
        fn_800D1B50(&W(0x158), SF(u32 *, 0x40), (void *)(self + 0x44),
                    (void *)(self + 0x134), 0);
        ok = (lbl_803861F0 != 0) && (*(u32 *)lbl_803861F0 == lbl_803861F4);
        q = ok ? (u32)lbl_803861F0 : 0;
        *(u16 *)(q + 0x44) &= ~0x800;
        break;
    }
    case 8:
        SF(void **, 0x20) = (void *)fn_800E5710;
        f0 = lbl_803895A8;
        SF(f32 *, 0x44) = f0;
        SF(f32 *, 0x48) = f0;
        SF(f32 *, 0x4C) = f0;
        if (*(u8 *)(lbl_802A2B60 + 0x153) < 4) {
            q = self + 0x3C;
            fn_800D335C(&W(0x108), (void *)q, 0, 0x29E, 0, 0, 0, 1, lbl_80389650);
            ok = (*(void **)q != 0) && (*(u32 *)*(void **)q == SF(u32 *, 0x40));
            if (ok != 0) {
                P(0x110) = * (Pair *)q;
                fn_800D214C(&W(0x110), 0);
                ok = (*(void **)q != 0) && (*(u32 *)*(void **)q == SF(u32 *, 0x40));
                if (ok != 0) {
                    fn_800ED048(*(void **)q);
                } else {
                    fn_800ED048(0);
                }
            }
        }
        W(0x100) = 0;
        W(0x104) = -1;
        fn_800D335C(&W(0x118), &W(0x100), 0, 0x174, 0, 0, 0, 1, lbl_80389650);
        P(0x120) = P(0x100);
        fn_800D1B50(&W(0x120), 0xA, g + 0x668, g + 0x6E0, 0);
        P(0x128) = P(0x100);
        fn_800D1EF8(&W(0x128), -8);
        P(0x130) = P(0x100);
        fn_800D245C(&W(0x130), lbl_80389650);
        i = 0;
        q = (u32)(e + 0x50);
        do {
            fn_800D335C(&W(0x138), &W(0x100), 0, 0x175, 0, 0, 0, 1, lbl_80389650);
            P(0x140) = P(0x100);
            fn_800D1B50(&W(0x140), 5, (void *)q, g + 0x6E0, 0);
            P(0x148) = P(0x100);
            fn_800D1EF8(&W(0x148), -8);
            i++;
            q += 0x3C;
        } while (i < 2);
        break;
    case 9:
        W(0xD0) = 0;
        W(0xD4) = -1;
        W(0x268) = *(u32 *)(g + 0x998);
        W(0x26C) = *(u32 *)(g + 0x99C);
        W(0x270) = *(u32 *)(g + 0x9A0);
        W(0xD8) = lbl_80389578;
        UW(0xDC) = lbl_8038957C;
        fn_800D335C(&W(0xE0), &W(0xD0), 0, 0x150, &W(0x268), &W(0xD8), 4, 1,
                    lbl_80389654);
        fn_800D335C(&W(0xE8), &W(0xD0), 0, 0x150, 0, 0, 0, 1, lbl_80389658);
        W(0xF0) = W(0xD0);
        W(0xF4) = W(0xD4);
        fn_800D1B50(&W(0xF0), 2, e + 0xC8, e + 0xE0, 0);
        B12P(0x280) = *(Blk12 *)(g + 0x9A4);
        q = (u32)&W(0x280);
        i = 0;
        do {
            fn_800D335C(&W(0xF8), 0, 0, 0x18C, (void *)q, 0, 0, 1, lbl_80389650);
            i++;
            q += 0xC;
        } while (i < 4);
        break;
    case 10:
        W(0x88) = 0;
        W(0x8C) = -1;
        SF(void **, 0x20) = (void *)fn_800E4C08;
        SF(f32 *, 0x3C) = lbl_803895A8;
        fn_800D335C(&W(0x90), &W(0x88), 0, 0x179, 0, 0, 0, 1, lbl_8038964C);
        W(0x98) = W(0x88);
        W(0x9C) = W(0x8C);
        fn_800D1B50(&W(0x98), 6, g + 0x9D4, g + 0xA1C, 0);
        fn_800D335C(&W(0xA0), &W(0x88), 0, 0x17A, 0, 0, 0, 1, lbl_80389650);
        W(0xA8) = W(0x88);
        W(0xAC) = W(0x8C);
        fn_800D1EF8(&W(0xA8), -8);
        W(0xB0) = W(0x88);
        W(0xB4) = W(0x8C);
        fn_800D1B50(&W(0xB0), 3, g + 0xA40, g + 0xA64, 0);
        W(0xB8) = W(0x88);
        W(0xBC) = W(0x8C);
        fn_800D1680(&W(0xB8), -1, W(0x88), lbl_803895FC);
        fn_800D335C(&W(0xC0), &W(0x88), 0, 0x1AF, 0, 0, 0, 1, lbl_80389628);
        W(0xC8) = W(0x88);
        W(0xCC) = W(0x8C);
        fn_800D1B50(&W(0xC8), 3, g + 0xA78, 0, 0);
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        break;
    case 18: {
        u8 *q4;

        SF(void **, 0x20) = (void *)fn_800E4BE8;
        SF(f32 *, 0x3C) = lbl_803895A8;
        SF(f32 *, 0x40) = lbl_803895A8;
        SF(f32 *, 0x44) = lbl_803895A8;
        W(0x010) = lbl_80389588;
        fn_800F287C(&W(0x010));
        W(0x258) = *(u32 *)(g + 0xDCC);
        W(0x260) = *(u32 *)(g + 0xDD4);
        W(0x078) = lbl_8038958C;
        W(0x07C) = lbl_80389590;
        W(0x080) = lbl_80389594;
        W(0x084) = lbl_80389598;
        W(0x25C) = *(u32 *)(g + 0xDD0);
        W(0x264) = *(u32 *)(g + 0xDD8);
        W(0x258) = (u32)&W(0x078);
        W(0x260) = (u32)&W(0x080);
        SF(u32 *, 0xA8) = 0;
        q4 = (u8 *)(self + 0x48);
        i = 0;
        idx = 0;
        while ((s32)i < (s32)W(0x25C)) {
            SF(s32 *, 0xA8) += *(s16 *)(*(u8 **)(*(u8 **)&lbl_80385DD0 + 8) +
                                        (*(u32 *)(W(0x258) + idx) * 0x30) + 0x12);
            *(u32 *)q4 = *(u32 *)(W(0x258) + idx);
            *(u16 *)(q4 + 4) = (u16)SF(u32 *, 0xA8);
            *(u16 *)(q4 + 6) = 0;
            i++;
            idx += 4;
            q4 += 8;
        }
        i = 0;
        idx = 0;
        while ((s32)i < (s32)W(0x264)) {
            SF(s32 *, 0xA8) += *(s16 *)(*(u8 **)(*(u8 **)&lbl_80385DD0 + 8) +
                                        (*(u32 *)(W(0x260) + idx) * 0x30) + 0x12);
            *(u32 *)q4 = *(u32 *)(W(0x260) + idx);
            *(u16 *)(q4 + 4) = (u16)SF(u32 *, 0xA8);
            *(u16 *)(q4 + 6) = 1;
            i++;
            idx += 4;
            q4 += 8;
        }
        break;
    }
    case 19:
        W(0x30) = 0;
        W(0x34) = -1;
        SF(void **, 0x20) = (void *)fn_800E3DEC;
        f0 = lbl_803895A8;
        SF(f32 *, 0x3C) = f0;
        SF(f32 *, 0x40) = f0;
        fn_800D335C(&W(0x38), &W(0x30), 0, 0x178, 0, 0, 0, 1, lbl_803895F8);
        W(0x40) = W(0x30);
        W(0x44) = W(0x34);
        fn_800D1780(&W(0x40), 0xDC, 0xEF, 0xD4, 0x55, -1);
        W(0x48) = W(0x30);
        W(0x4C) = W(0x34);
        fn_800D1B50(&W(0x48), 0xE, g + 0xE70, g + 0xF18, 0);
        W(0x50) = W(0x30);
        W(0x54) = W(0x34);
        fn_800D1680(&W(0x50), -1, W(0x30), lbl_803895FC);
        fn_800D335C(&W(0x58), &W(0x30), 0, 0x178, 0, 0, 0, 1, lbl_80389600);
        W(0x60) = W(0x30);
        W(0x64) = W(0x34);
        fn_800D1780(&W(0x60), 0xDC, 0xEF, 0xD4, 0x55, -1);
        W(0x68) = W(0x30);
        W(0x6C) = W(0x34);
        fn_800D1B50(&W(0x68), 8, g + 0xF6C, g + 0xFCC, 0);
        W(0x70) = W(0x30);
        W(0x74) = W(0x34);
        fn_800D1680(&W(0x70), -1, W(0x30), lbl_803895FC);
        W(0x0C) = lbl_803895A0;
        fn_800F287C(&W(0x0C));
        break;
    case 20:
        break;
    case 21:
        SF(void **, 0x20) = (void *)fn_800E3DCC;
        SF(f32 *, 0x3C) = lbl_803895A8;
        SF(u32 *, 0xD8) = 0;
        break;
    case 22:
    case 23:
    case 24:
        break;
    case 25:
        W(0x18) = 0;
        W(0x1C) = -1;
        SF(void **, 0x20) = (void *)fn_800E4390;
        SF(f32 *, 0x3C) = lbl_803895A8;
        fn_800D335C(&W(0x20), &W(0x18), 0, 0x17A, 0, 0, 0, 1, lbl_80389624);
        W(0x28) = W(0x18);
        W(0x2C) = W(0x1C);
        fn_800D1B50(&W(0x28), 7, g + 0xDDC, 0, 0);
        break;
    case 26:
    case 27:
        break;
    case 28:
        W(0x08) = lbl_803895A4;
        fn_800F287C(&W(0x08));
        break;
    case 29:
    case 30:
    case 31:
        break;
    }
}
