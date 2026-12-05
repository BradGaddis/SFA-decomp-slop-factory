#include "types.h"

extern M2C_UNK fn_6_C1B8();

__declspec(section ".data") extern const f32 lbl_6_rodata_980;
__declspec(section ".data") extern const f32 lbl_6_rodata_984;
__declspec(section ".data") extern const f32 lbl_6_rodata_988;
__declspec(section ".data") extern const f32 lbl_6_rodata_98C;
__declspec(section ".data") extern const f32 lbl_6_rodata_990;
__declspec(section ".data") extern const f32 lbl_6_rodata_994;
__declspec(section ".data") extern const f32 lbl_6_rodata_998;
__declspec(section ".data") extern const f32 lbl_6_rodata_99C;
__declspec(section ".data") extern const f32 lbl_6_rodata_9A0;
__declspec(section ".data") extern const f32 lbl_6_rodata_9A4;
__declspec(section ".data") extern const f32 lbl_6_rodata_9A8;
__declspec(section ".data") extern const f32 lbl_6_rodata_9AC;
__declspec(section ".data") extern const f32 lbl_6_rodata_9B0;
__declspec(section ".data") extern const f32 lbl_6_rodata_9B4;
__declspec(section ".data") extern const f32 lbl_6_rodata_9B8;
__declspec(section ".data") extern const f32 lbl_6_rodata_9BC;
__declspec(section ".data") extern const f32 lbl_6_rodata_9C0;
__declspec(section ".data") extern const f32 lbl_6_rodata_9C4;
__declspec(section ".data") extern const f32 lbl_6_rodata_9C8;
__declspec(section ".data") extern const f32 lbl_6_rodata_9CC;
extern u8 lbl_6_rodata_9D8;

extern void fn_801775E4();
extern void fn_80177604();
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_80180218(s32, f32, f32, f32);
extern f32 fn_8015EFD0(s32);
extern void fn_800A12A8(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_800A70F4(f32, f32);
extern void fn_800A7134(f32, f32, f32, f32);
extern f32 fn_800A0DB8(f32);
extern void fn_801F7320(void *, void *, ...);

typedef struct {
    u8 unk0[8];
    u8 unk8;
    u8 unk9[7];
} Elem16;

void fn_6_113E0(u8 *p)
{
    u8 sp8[16];
    u8 *v;
    Elem16 *arr;
    s32 i;
    s32 j;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 f28;
    f32 f4;

    v = *(u8 **)(p + 0x1D4);
    arr = *(Elem16 **)(v + 0x10);
    arr[*(s32 *)(p + 0x98)].unk8 = 1;
    fn_801775E4();
    fn_8017703C(lbl_6_rodata_980, lbl_6_rodata_980, lbl_6_rodata_984,
                lbl_6_rodata_988, lbl_6_rodata_980, lbl_6_rodata_98C);
    fn_80180218(0x2000, lbl_6_rodata_990, lbl_6_rodata_994, lbl_6_rodata_998);
    if (*(s32 *)(p + 0x88) != 1) {
        goto done;
    }
    switch (*(s8 *)(p + 0x50)) {
    case 0x5B: {
        f32 t = *(f32 *)(p + 0x5C);
        if (t >= lbl_6_rodata_99C) {
            s32 iv = (s32)((lbl_6_rodata_9A4 * (t - lbl_6_rodata_99C)) / lbl_6_rodata_9A8);
            f29 = lbl_6_rodata_9A0 * fn_8015EFD0(iv) + lbl_6_rodata_9A0;
            if (*(f32 *)(p + 0x5C) > lbl_6_rodata_9AC) {
                *(f32 *)(p + 0x5C) = *(f32 *)(p + 0x5C) - lbl_6_rodata_9A8;
            }
        } else {
            f29 = t / lbl_6_rodata_99C;
            if (f29 > lbl_6_rodata_98C) {
                f29 = lbl_6_rodata_98C;
            }
        }
        f28 = lbl_6_rodata_98C - (f32)(s8)*(u8 *)(p + 0x54) / lbl_6_rodata_9A8;
        if (f28 > lbl_6_rodata_98C) {
            f28 = lbl_6_rodata_98C;
        }
        f31 = *(f32 *)(p + 0xB8);
        fn_800A12A8(0x10020087, 0xF6, 0x13C, 0xFF, 0xFF, 0xFF, 0, 8, f29, f28, f28);
        fn_800A12A8(0x10020087, 0xF6, 0x13C, 0xFF, 0xFF, 0xFF, 0x4000, 8, f29, f28, f28);
        fn_800A12A8(0x10020087, 0xF6, 0x13C, 0xFF, 0xFF, 0xFF, 0x8000, 8, f29, f28, f28);
        fn_800A12A8(0x10020087, 0xF6, 0x13C, 0xFF, 0xFF, 0xFF, 0xC000, 8, f29, f28, f28);
        fn_800A1160(0x10020088, 0xEA, 0x130, f31);
        f30 = lbl_6_rodata_9B0;
        for (i = 0xF; i > 0; i--) {
            fn_800A1160(0x10020089, (s32)f30, 0x13F, f31);
            f30 += lbl_6_rodata_9B4;
        }
        fn_800A1160(0x1002008A, (s32)f30, 0x13F, f31);
        fn_800A1160(0x1002008D, 0x10D, 0x134, lbl_6_rodata_98C);
    }
    }
    {
        int st = *(u8 *)(p + 0x50);
        switch (st) {
        case 0x5D:
        case 0x5E:
    fn_800A70F4(lbl_6_rodata_98C, lbl_6_rodata_98C);
    fn_800A7134(lbl_6_rodata_98C, lbl_6_rodata_98C, lbl_6_rodata_98C, *(f32 *)(p + 0xB8));
    f29 = lbl_6_rodata_9B4;
    for (i = 0; i < 4; i++) {
        s32 r31 = 0x128 + i * 0x20;
        s32 r30 = 0x11C + i * 0x20;
        s32 r29 = 0x12B + i * 0x20;
        s32 r28 = 0x11D + i * 0x20;
        if (i == (s8)*(u8 *)(p + 0x52)) {
            if (*(u8 *)(p + 0x50) == 0x5E) {
                u8 bv = *(u8 *)(p + i + 0x54);
                f30 = lbl_6_rodata_98C + (lbl_6_rodata_9BC - (f32)(s8)bv / lbl_6_rodata_9C0);
                if (f30 > lbl_6_rodata_9B8) {
                    f30 = lbl_6_rodata_9B8;
                }
                f31 = lbl_6_rodata_98C - (lbl_6_rodata_98C - (f32)(s8)bv / lbl_6_rodata_99C);
                if (f31 < lbl_6_rodata_980) {
                    f31 = lbl_6_rodata_980;
                }
            } else {
                f32 t = *(f32 *)(p + 0x5C);
                if (t >= lbl_6_rodata_99C) {
                    s32 iv = (s32)((lbl_6_rodata_9A4 * (t - lbl_6_rodata_99C)) / lbl_6_rodata_9A8);
                    f31 = lbl_6_rodata_9A0 * fn_8015EFD0(iv) + lbl_6_rodata_9A0;
                    if (*(f32 *)(p + 0x5C) > lbl_6_rodata_9AC) {
                        *(f32 *)(p + 0x5C) = *(f32 *)(p + 0x5C) - lbl_6_rodata_9A8;
                    }
                } else {
                    f31 = t / lbl_6_rodata_99C;
                    if (f31 > lbl_6_rodata_98C) {
                        f31 = lbl_6_rodata_98C;
                    }
                }
                f30 = lbl_6_rodata_98C - (f32)(s8)*(u8 *)(p + i + 0x54) / lbl_6_rodata_9A8;
                if (f30 > lbl_6_rodata_98C) {
                    f30 = lbl_6_rodata_98C;
                }
            }
            f4 = lbl_6_rodata_98C;
        } else {
            u8 *e = p + i;
            s8 vv;
            f31 = lbl_6_rodata_98C - (f32)(s8)*(u8 *)(e + 0x54) / lbl_6_rodata_99C;
            if (f31 > lbl_6_rodata_98C) {
                f31 = lbl_6_rodata_98C;
            }
            f30 = fn_800A0DB8(lbl_6_rodata_9A0 * f31 + lbl_6_rodata_9A0);
            vv = (s8)*(u8 *)(e + 0x58);
            f31 = f31 * ((f32)vv / lbl_6_rodata_99C);
            f4 = (f32)vv / lbl_6_rodata_9C4;
        }
        f28 = f4 * *(f32 *)(p + 0xB8);
        fn_800A12A8(0x10020087, 0xF0, r31, 0xFF, 0xFF, 0xFF, 0, 8, f31, f30, f30);
        fn_800A12A8(0x10020087, 0xF0, r31, 0xFF, 0xFF, 0xFF, 0x4000, 8, f31, f30, f30);
        fn_800A12A8(0x10020087, 0xF0, r31, 0xFF, 0xFF, 0xFF, 0x8000, 8, f31, f30, f30);
        fn_800A12A8(0x10020087, 0xF0, r31, 0xFF, 0xFF, 0xFF, 0xC000, 8, f31, f30, f30);
        fn_800A1160(0x10020088, 0xE4, r30, f28);
        f30 = lbl_6_rodata_9C8;
        for (j = 0x13; j > 0; j--) {
            fn_800A1160(0x10020089, (s32)f30, r29, f28);
            f30 += f29;
        }
        fn_800A1160(0x1002008A, (s32)f30, r29, f28);
        fn_801F7320(sp8, (void *)&lbl_6_rodata_9CC, i + 1);
        fn_6_C1B8(0xE4, r28, 0xB8, sp8);
    }
        }
    }
done:
    fn_80177604();
}
#include "types.h"

/* 16-byte element of the sub-object table at *(u32 *)(p + 0x1D4) + 0x10:
   +0x00 u8, +0x02 s16 count, +0x08 flag (see fn_6_113E0). */
typedef struct {
    s16 f0;
    s16 f2;
    u8 pad[12];
} Elem;

/* Byte view of the object from 0x54 so the 4-element s8 arrays can be indexed
   without folding the array offset into the index register. */
typedef struct {
    u8 pad[0x54];
    u8 f54[4];
    u8 f58[4];
} Tail;

extern u8 lbl_802995E0[];
extern u8 lbl_802A2D0C[];
extern u8 lbl_802B2900[];

__declspec(section ".data") extern const f32 lbl_6_rodata_980;
__declspec(section ".data") extern const f32 lbl_6_rodata_98C;
__declspec(section ".data") extern const f32 lbl_6_rodata_99C;
__declspec(section ".data") extern const f32 lbl_6_rodata_9A0;
__declspec(section ".data") extern const f32 lbl_6_rodata_9A4;
__declspec(section ".data") extern const f32 lbl_6_rodata_9C0;
__declspec(section ".data") extern const f32 lbl_6_rodata_9E0;
__declspec(section ".data") extern const f32 lbl_6_rodata_9E4;
__declspec(section ".data") extern const f32 lbl_6_rodata_9E8;
__declspec(section ".data") extern const f32 lbl_6_rodata_9EC;

extern f32 lbl_80385AF8;
extern f32 lbl_80385B00;

extern f32 fn_8015EFD0(s32);
extern s32 fn_800A0DEC(void);
extern void fn_800A0E08(s32);
extern void fn_800A0E4C(s32, s32);
extern u32 fn_800C567C(u32, u32, s32, s32, s32);
extern s32 fn_8_40D0(u32, s32);
extern void fn_8_4144(u32, s32, s32, s32);
extern void fn_8_4174(u32, s32, s32);
extern void fn_8_4DDC(u32);
extern void fn_6_D4AC(u8 *, s32, const f32 *, f32);
extern void fn_6_D510(u8 *, s32);
extern u32 fn_6_D5D4(s32, s32);
extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern void fn_8003CE84(u32, u32);
extern void fn_8003CFD0(u32, u32);
extern void fn_6_FA40(void);
extern void fn_6_6918(void);
extern void fn_6_153D8(void);

void fn_6_11B9C(u8 *p)
{
    f32 t;
    s32 n;
    u8 *v;
    u8 *q;
    u8 *g;
    u8 *h;
    Elem *arr;
    s32 i;
    s8 f;
    s8 t8;

    if (*(s32 *)(p + 0x88) == 1) {
        t = *(f32 *)(p + 0xB8) + (lbl_80385B00 / lbl_6_rodata_99C);
        *(f32 *)(p + 0xB8) = t;
        if (t > lbl_6_rodata_98C)
            *(f32 *)(p + 0xB8) = lbl_6_rodata_98C;
    }

    n = *(s32 *)(p + 0xB0) + (s32)(lbl_6_rodata_9A4 / lbl_80385AF8);
    *(s32 *)(p + 0xB0) = n;
    *(f32 *)(p + 0xB4) = lbl_6_rodata_9A0 * fn_8015EFD0(n) + lbl_6_rodata_9A0;
    *(f32 *)(p + 0x5C) = *(f32 *)(p + 0x5C) + lbl_80385B00;

    t = *(f32 *)(p + 0x68);
    if (t >= lbl_6_rodata_980) {
        *(f32 *)(p + 0x68) = t + lbl_80385B00;
        *(f32 *)(p + 0x74) = lbl_6_rodata_98C -
            (lbl_6_rodata_9A0 *
             fn_8015EFD0((s32)((lbl_6_rodata_9A4 * *(f32 *)(p + 0x68)) /
                               lbl_6_rodata_9E0)) + lbl_6_rodata_9A0);
    }

    if (*(f32 *)(p + 0x60) != lbl_6_rodata_980) {
        t = *(f32 *)(p + 0x60) - lbl_80385B00;
        *(f32 *)(p + 0x60) = t;
        if (t < lbl_6_rodata_980)
            *(f32 *)(p + 0x60) = lbl_6_rodata_980;
    }

    /* decay the two 4-entry s8 counters, clamping at zero */
    for (i = 0; i < 4; i++) {
        q = p + i;
        f = (s8)((f32)(s8)*(u8 *)(q + 0x54) - lbl_80385B00);
        *(u8 *)(q + 0x54) = (u8)f;
        if (f < 0)
            *(u8 *)(q + 0x54) = 0;
        f = (s8)((f32)(s8)*(u8 *)(q + 0x58) - lbl_80385B00);
        *(u8 *)(q + 0x58) = (u8)f;
        if (f < 0)
            *(u8 *)(q + 0x58) = 0;
    }

    v = *(u8 **)(p + 0x1D4);
    if (v != 0 && *(u32 *)v != 0) {
        arr = (Elem *)*(u32 *)(v + 0x10);
        n = arr[*(s32 *)(p + 0x98)].f2 - 1;
        if (*(s32 *)(p + 0x90) >= n) {
            fn_8_4144(*(u32 *)(*(u32 *)(p + 0x1D4)), 0, n, 0);
            fn_8_4174(*(u32 *)(*(u32 *)(p + 0x1D4)), 0, 0);
            if (*(s32 *)(p + 0x88) == 0 && *(s32 *)(p + 0x98) == 0)
                *(f32 *)(p + 0xB8) = lbl_6_rodata_980;
            *(s32 *)(p + 0x88) = 1;
        }
        *(s32 *)(p + 0x90) = fn_8_40D0(*(u32 *)(*(u32 *)(p + 0x1D4)), 0);
    }

    g = lbl_802A2D0C;
    if (g[4] != 0 && fn_800A0DEC() != 5 &&
        *(f32 *)(p + 0x70) >= lbl_6_rodata_980) {
        t = *(f32 *)(p + 0x70) + lbl_80385B00;
        *(f32 *)(p + 0x70) = t;
        if (t > lbl_6_rodata_9E4) {
            *(f32 *)(p + 0x70) = lbl_6_rodata_9E8;
            *(u8 *)(p + 0x53) = 0;
            fn_800A0E08(0xA);
            fn_800A0E4C(0x4A, -1);
        }
    }

    switch (*(u8 *)(p + 0x50)) {
    case 2:
        h = lbl_802995E0;
        if (*(s8 *)(h + 1) == 0) {
            *(u32 *)(p + 0x164) = fn_800C567C((u32)p, *(u32 *)(p + 0x4C),
                                              0xC, 0xC, 0xD);
            *(u8 *)(p + 0x50) = 4;
            *(u8 *)(h + 1) = 1;
            return;
        }
        *(u8 *)(p + 0x50) = 0x5A;
        if (*(s8 *)(p + 0x53) == 0)
            *(f32 *)(p + 0x70) = lbl_6_rodata_980;
        *(f32 *)(p + 0x64) = lbl_6_rodata_9EC;
        *(f32 *)(p + 0x74) = lbl_6_rodata_980;
        *(f32 *)(p + 0xB8) = lbl_6_rodata_980;
        *(f32 *)(p + 0x68) = lbl_6_rodata_9E8;
        fn_6_D4AC(p, 8, &lbl_6_rodata_980, lbl_6_rodata_980);
        fn_6_D510(p, 0);
        break;
    case 4:
        if (*(u32 *)(*(u32 *)(p + 0x164)) + 0x10000 == 0xFFFF)
            *(u8 *)(p + 0x50) = 2;
        break;
    case 3:
        *(u8 *)(p + 0x50) = 0x5A;
        *(f32 *)(p + 0x64) = lbl_6_rodata_9EC;
        *(f32 *)(p + 0x74) = lbl_6_rodata_980;
        *(f32 *)(p + 0xB8) = lbl_6_rodata_980;
        *(f32 *)(p + 0x68) = lbl_6_rodata_9E8;
        fn_6_D4AC(p, 8, &lbl_6_rodata_9EC, lbl_6_rodata_980);
        fn_6_D510(p, 1);
        break;
    case 0x5A:
        if (*(s32 *)(p + 0x88) != 1)
            break;
        *(f32 *)(p + 0x68) = lbl_6_rodata_980;
        *(f32 *)(p + 0x5C) = lbl_6_rodata_980;
        *(u8 *)(p + 0x54) = 0x1E;
        *(u8 *)(p + 0x50) = 0x5B;
        /* fall through */
    case 0x5B:
        if (*(s32 *)(p + 0x88) != 1)
            break;
        if (fn_6_D5D4(0, 0x1100) != 0) {
            fn_80091E9C(0xEE, 0, 0, 0, lbl_6_rodata_98C, lbl_6_rodata_980);
            *(u8 *)(p + 0x50) = 0x5C;
            fn_6_D510(p, 2);
        }
        t = *(f32 *)(p + 0x64) - lbl_80385B00;
        *(f32 *)(p + 0x64) = t;
        if (t < lbl_6_rodata_980) {
            *(s8 *)(p + 0x52) = -1;
            *(u8 *)(p + 0x50) = 0x5F;
        }
        break;
    case 0x5C:
        if (*(s32 *)(p + 0x88) != 1)
            break;
        *(u8 *)(p + 0x52) = 0;
        *(u8 *)(p + 0x50) = 0x5D;
        *(f32 *)(p + 0x5C) = lbl_6_rodata_980;
        q = p + 0x54;
        q[(s8)*(u8 *)(p + 0x52)] = 0x1E;
        break;
    case 0x5D:
        if (fn_6_D5D4(0, 4) != 0) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_98C, lbl_6_rodata_980);
            *(f32 *)(p + 0x5C) = lbl_6_rodata_980;
            q = p;
            q[(s8)*(u8 *)(p + 0x52) + 0x58] = 0x14;
            t8 = *(u8 *)(p + 0x52) + 1;
            *(u8 *)(p + 0x52) = t8;
            *(u8 *)(p + 0x52) = t8 % 4;
            q = p + 0x54;
            q[(s8)*(u8 *)(p + 0x52)] = 0x1E;
            *(s32 *)(p + 0xB0) = 0;
        } else if (fn_6_D5D4(0, 8) != 0) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_98C, lbl_6_rodata_980);
            *(f32 *)(p + 0x5C) = lbl_6_rodata_980;
            q = p;
            q[(s8)*(u8 *)(p + 0x52) + 0x58] = 0x14;
            *(u8 *)(p + 0x52) = ((s8)*(u8 *)(p + 0x52) + 3) % 4;
            q = p + 0x54;
            q[(s8)*(u8 *)(p + 0x52)] = 0x1E;
            *(s32 *)(p + 0xB0) = 0;
        } else if (fn_6_D5D4(0, 0x100) != 0) {
            if (*(s8 *)(p + 0x53) == 0)
                fn_800A0E08(0xA);
            fn_80091E9C(0xEE, 0, 0, 0, lbl_6_rodata_98C, lbl_6_rodata_980);
            *(f32 *)(p + 0x5C) = lbl_6_rodata_980;
            q = p + 0x54;
            q[(s8)*(u8 *)(p + 0x52)] = 0x1E;
            *(u8 *)(p + 0x50) = 0x5E;
        }
        break;
    case 0x5E:
        t = *(f32 *)(p + 0x5C);
        if (t >= lbl_6_rodata_99C) {
            fn_6_D510(p, 3);
            *(u8 *)(p + 0x50) = 0x5F;
        } else if (t >= lbl_6_rodata_9C0 &&
                   g[4] != 0 &&
                   *(s8 *)(p + 0x52) != -1 &&
                   *(s8 *)(p + 0x53) == 0) {
            *(u8 *)(p + 0x53) = 1;
            fn_800A0E4C(1, -1);
        }
        break;
    case 0x5F:
        if (*(s32 *)(p + 0x88) != 1)
            break;
        switch (*(s8 *)(p + 0x52)) {
        case -1:
            *(u8 *)(lbl_802995E0 + 0x1B) = 3;
            fn_8003CE84((u32)lbl_802B2900, (u32)p);
            fn_8003CFD0((u32)lbl_802B2900, (u32)p);
            return;
        case 0:
            *(s32 *)(p + 0xAC) = 0xA;
            *(u32 *)(p + 0x20) = (u32)&fn_6_FA40;
            *(u8 *)(p + 0x50) = 2;
            break;
        case 1:
            *(s32 *)(p + 0xAC) = 0;
            *(u32 *)(p + 0x20) = (u32)&fn_6_6918;
            *(u8 *)(p + 0x50) = 2;
            break;
        case 2:
            *(s32 *)(p + 0xAC) = 0x14;
            *(u32 *)(p + 0x20) = (u32)&fn_6_153D8;
            *(u8 *)(p + 0x50) = 2;
            break;
        case 3:
            *(s32 *)(p + 0xAC) = 0x28;
            *(u32 *)(p + 0x20) = (u32)&fn_6_153D8;
            *(u8 *)(p + 0x50) = 2;
            break;
        }
        break;
    case 0x60:
        if (*(u16 *)(p + 8) == 0)
            *(u8 *)(p + 0x50) = 2;
        break;
    }

    if (*(u32 *)(p + 0x1D4) != 0 && *(u32 *)(*(u32 *)(p + 0x1D4)) != 0) {
        fn_8_4DDC(*(u32 *)(*(u32 *)(p + 0x1D4)));
        fn_8_4DDC(*(u32 *)(*(u32 *)(p + 0x1D4)));
    }
}
