#include "types.h"

extern "C" {
__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 lbl_802B2900[];

extern f32 lbl_80385B08;
extern const f32 lbl_80386FBC;
extern const f64 lbl_80386FC0;
extern const f32 lbl_80386FC8;
extern const f32 lbl_80386FE0;
extern const f32 lbl_80386FE8;
extern const f32 lbl_80386FF8;
extern const f32 lbl_80387010;
extern const f32 lbl_80387014;
extern const f32 lbl_80387018;
extern const f32 lbl_8038701C;
extern const f32 lbl_80387020;
extern const f32 lbl_80387024;
extern const f32 lbl_80387028;
extern const f32 lbl_8038702C;
extern const f32 lbl_80387030;
extern const f64 lbl_80387038;
extern f32 lbl_803851B8;
extern f32 lbl_803851BC;
extern f32 lbl_803851C0;
extern f32 lbl_803851C8;
extern f32 lbl_803851CC;

extern void fn_8003CFD0(void *, void *);
extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);
}

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))

extern "C" void fn_800226DC(u8 *p) {
    u8 *r30;
    u8 *r5;
    volatile f32 sp10, spC, sp8;
    f32 f29, f30, f31;
    u8 r6;
    s32 x;

    r5 = (u8 *)U32(p, 0x160);
    r30 = (u8 *)U32(p, 0x10);
    F32(p, 0xC0) = F32(p, 0xC0) + lbl_80385B08;
    r6 = (U8(p, 0x15C) == 7);
    if (!(F32(p, 0xC0) >= F32(p, 0xC4))) {
        u8 flag = 0;
        U32(p, 0x24) = 0;
        U32(p, 0x2C) = 0;
        if (U32(p, 0x150) != 0 && U32(U32(p, 0x150), 0) == U32(p, 0x154)) {
            flag = 1;
        }
        if (!flag) {
            fn_8003CFD0(lbl_802B2900, p);
            return;
        }
    }
    *(u32 *)(void *)&sp8 = U32(r30, 0x80);
    *(u32 *)(void *)&spC = U32(r30, 0x84);
    *(u32 *)(void *)&sp10 = U32(r30, 0x88);
    if (r6) {
        spC += lbl_80386FC8;
    }
    f29 = (f32)U8(r5, 4) / lbl_80386FBC;
    switch (U32(p, 0x158)) {
    case 0: {
        f32 q = F32(p, 0xC0) / F32(p, 0xC4);
        f31 = lbl_80387018 * q + lbl_80387014;
        f30 = -f29 * q + f29;
        break;
    }
    case 1: {
        f32 f4 = F32(p, 0xC4);
        f32 f5 = F32(p, 0xC0);
        f32 f3 = f4 - lbl_80386FF8;
        f31 = lbl_80387018 * (f5 / f4) + lbl_80387014;
        f30 = r6 ? lbl_80386FE8 * lbl_803851C0 : lbl_803851C0;
        if (lbl_80386FE0 > f5) {
            x = (s32)(lbl_8038701C * (f5 / lbl_80386FE0));
            f30 = (f30 - f29) * fn_8015F068(x) + f29;
        } else if (!(f5 < f3)) {
            x = (s32)(lbl_8038701C * ((f5 - f3) / (f4 - f3)));
            f30 += -f30 * fn_8015F068(x);
        }
        {
            f32 a = lbl_80387020 * (lbl_803851B8 * F32(p, 0xC0));
            f32 r1;
            f32 g;
            f32 b;
            f32 k;
            x = (s32)(a / lbl_80387010);
            r1 = fn_8015F068(x);
            g = lbl_803851BC * f30 * -r1;
            b = lbl_80387020 * (lbl_803851B8 * F32(p, 0xC0));
            x = (s32)(b / lbl_80387010);
            k = lbl_803851BC * f30 * fn_8015EFD0(x);
            sp8 += F32(r30, 0x40) * g + F32(r30, 0x50) * k;
            spC += F32(r30, 0x44) * g + F32(r30, 0x54) * k;
            sp10 += F32(r30, 0x48) * g + F32(r30, 0x58) * k;
        }
        break;
    }
    case 2: {
        f32 f3 = F32(p, 0xC0);
        f32 f0;
        f32 f4;
        f32 f5;
        if (f3 < lbl_80387024) {
            f0 = (lbl_803851C8 - lbl_80387014) * (f3 / lbl_80387024) + lbl_80387014;
        } else {
            f0 = lbl_803851C8;
        }
        f4 = F32(p, 0xC4);
        f31 = f0;
        f5 = f4 - lbl_80386FE8;
        f30 = r6 ? lbl_80387028 * lbl_803851CC : lbl_803851CC;
        if (U8(r5, 0) == 0x16) {
            f30 *= lbl_8038702C;
        }
        if (lbl_80386FE0 > f3) {
            x = (s32)(lbl_8038701C * (f3 / lbl_80386FE0));
            f30 = (f30 - f29) * fn_8015F068(x) + f29;
        } else if (f3 >= f5) {
            x = (s32)(lbl_8038701C * ((f3 - f5) / (f4 - f5)));
            f30 += -f30 * fn_8015F068(x);
        }
        break;
    }
    }
    if (U8(lbl_802A2B60, 0x13F) == 1 && U8(U32(p, 0x160), 6) == 0 &&
        F32(p, 0xC0) < lbl_80387030) {
        f30 *= lbl_80386FC8 + (lbl_80387030 - F32(p, 0xC0)) / lbl_80387030;
    }
    if (F32(p, 0xC8) > F32(p, 0xC0)) {
        f32 q = F32(p, 0xC0) / F32(p, 0xC8);
        F32(p, 0x80) = q * (sp8 - F32(p, 0x80)) + F32(p, 0x80);
        F32(p, 0x84) = q * (spC - F32(p, 0x84)) + F32(p, 0x84);
        F32(p, 0x88) = q * (sp10 - F32(p, 0x88)) + F32(p, 0x88);
    } else {
        F32(p, 0x80) = sp8;
        F32(p, 0x84) = spC;
        F32(p, 0x88) = sp10;
    }
    U32(p, 0x94) = (s32)((f32)(s32)((lbl_80387020 * f31) / lbl_80387010) * lbl_80385B08 +
                         (f32)(s32)U32(p, 0x94));
    F32(p, 0x9C) = f30;
    F32(p, 0xA0) = f30;
    F32(p, 0xA4) = f30;
}
