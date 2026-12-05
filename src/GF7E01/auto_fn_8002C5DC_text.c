#include "types.h"

extern void fn_8015D1C4(void);
extern void fn_80020318(void *);
extern void fn_8015F1BC(f32, f32);
extern void fn_8015D484(void);
extern void fn_8015EA1C(void *, void *);
extern f32 fn_80066520(void *, void *, void *, u32);
extern void fn_8015E8DC(void *, void *, f32);
extern const f32 lbl_803871EC;
extern const f32 lbl_803871F0;
extern const f32 lbl_80387200;
extern const f32 lbl_80387220;
extern const f32 lbl_80387260;
extern u8 lbl_8020A150[];
extern u8 lbl_8020A180[];
extern u8 lbl_802A2B50[];

typedef struct {
    f32 a;
    f32 b;
    f32 c;
    f32 pad;
} V4;

typedef struct {
    f32 a;
    f32 b;
    f32 c;
} V3;

s32 fn_8002C5DC(u8 *a0, u32 a1, f32 *out, u8 *dst) {
    u8 sbuf[0x30] __attribute__((aligned(16)));
    V4 vb;
    V4 va;
    u8 *p26;
    u8 *p25;
    u8 *p24;
    u8 *p23;
    u8 *p27;
    u8 *p28;
    u8 *p31;
    s32 i21;
    s32 i22;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 f28;
    f32 t;

    fn_8015D1C4();
    fn_80020318(a0 + 0x80);
    fn_8015F1BC(*(f32 *)(a0 + 0x200), *(f32 *)(a0 + 0x208));
    fn_8015D484();
    p27 = a0;
    p31 = lbl_8020A150;
    i22 = 0;
    p28 = p31;
    do {
        fn_8015EA1C(p27 + 0x23C, p28);
        i22++;
        p27 += 0xC;
        p28 += 0xC;
    } while (i22 < 4);
    f31 = lbl_80387220;
    f29 = lbl_80387200;
    f30 = lbl_803871EC;
    out[0] = *(f32 *)(lbl_802A2B50 + 0);
    p27 = a0;
    p26 = dst;
    p25 = dst;
    p24 = a0;
    p23 = a0;
    i21 = 0;
    i22 = 0;
    out[1] = *(f32 *)(lbl_802A2B50 + 4);
    out[2] = *(f32 *)(lbl_802A2B50 + 8);
    p28 = lbl_8020A180;
    do {
        *(f32 *)(sbuf + 0) = *(f32 *)(p27 + 0x23C);
        *(f32 *)(sbuf + 4) = f29 + *(f32 *)(p27 + 0x240);
        *(f32 *)(sbuf + 8) = *(f32 *)(p27 + 0x244);
        t = fn_80066520(sbuf, sbuf + 0xC, a0, 8);
        *(f32 *)(p26 + 0) = *(f32 *)(sbuf + 0x20);
        *(f32 *)(p26 + 4) = *(f32 *)(sbuf + 0x24);
        *(f32 *)(p26 + 8) = *(f32 *)(sbuf + 0x28);
        *(s16 *)(p25 + 0x40) = *(s16 *)(sbuf + 0x12);
        t = t + *(f32 *)(p28 + 0);
        f28 = *(f32 *)(p27 + 0x240) - t;
        if (f28 < f30) {
            f28 = f30;
        }
        if (f28 > f31) {
            f28 = f31;
        }
        t = f28;
        if (f31 == f28) {
            if (f31 != *(f32 *)(p24 + 0x390)) {
                f28 = *(f32 *)(p24 + 0x390);
            }
        } else {
            if (lbl_803871EC == f28) {
                if (f31 == *(f32 *)(p24 + 0x390)) {
                    if (f31 == *(f32 *)(p24 + 0x394)) {
                        f28 = f31;
                    }
                }
            }
        }
        *(f32 *)(p24 + 0x394) = *(f32 *)(p24 + 0x390);
        *(f32 *)(p24 + 0x390) = t;
        if (f28 < f31) {
            fn_8015E8DC(&va, a0 + 0x1F4, -f28);
            *(f32 *)(p27 + 0x23C) = *(f32 *)(p27 + 0x23C) + *(f32 *)((u8 *)&va + 0);
            *(f32 *)(p27 + 0x240) = *(f32 *)(p27 + 0x240) + *(f32 *)((u8 *)&va + 4);
            *(f32 *)(p27 + 0x244) = *(f32 *)(p27 + 0x244) + *(f32 *)((u8 *)&va + 8);
            *(f32 *)(p23 + 0x27C) = f28;
            *(f32 *)(out + 1) = lbl_803871F0 * (((lbl_80387220 - f28) / lbl_80387220) * ((lbl_80387220 - f28) / lbl_80387220)) + *(f32 *)(out + 1);
            *(f32 *)(p23 + 0x26C) = lbl_80387220;
            *(s16 *)(p25 + 0x48) = 1;
            i21++;
        } else {
            fn_8015E8DC(&vb, a0 + 0x1F4, lbl_80387260);
            *(f32 *)(p27 + 0x23C) = *(f32 *)(p27 + 0x23C) + *(f32 *)((u8 *)&vb + 0);
            *(f32 *)(p27 + 0x240) = *(f32 *)(p27 + 0x240) + *(f32 *)((u8 *)&vb + 4);
            *(f32 *)(p27 + 0x244) = *(f32 *)(p27 + 0x244) + *(f32 *)((u8 *)&vb + 8);
            *(f32 *)(p23 + 0x27C) = lbl_80387220;
            *(f32 *)(out + 0) = *(f32 *)(p31 + 0) * lbl_80387220 + *(f32 *)(out + 0);
            *(f32 *)(out + 2) = *(f32 *)(p31 + 8) * lbl_80387220 + *(f32 *)(out + 2);
            *(s16 *)(p25 + 0x48) = 0;
        }
        i22++;
        p28 += 4;
        p26 += 0xC;
        p25 += 2;
        p24 += 8;
        p23 += 4;
        p31 += 0xC;
        p27 += 0xC;
    } while (i22 < 4);
    return i21;
}
