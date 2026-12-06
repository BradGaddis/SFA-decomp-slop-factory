#pragma opt_loop_invariants off
#include "types.h"

extern f32 lbl_802FA0B0[16];
extern s32 lbl_80386298;
extern s32 lbl_8038629C;
extern const f32 lbl_80389A14;
extern const f32 lbl_80389A18;
extern const f32 lbl_80389A24;
extern const f32 lbl_80389A28;
extern const f32 lbl_80389A38;
extern const f64 lbl_80389A48;
extern const f32 lbl_80389A68;
extern const f32 lbl_80389A6C;
extern const f32 lbl_80389A88;
extern const f32 lbl_80389A8C;
extern const f32 lbl_80389A90;
extern const f32 lbl_80389A94;
extern const f64 lbl_80389A98;
extern const f32 lbl_80389AA0;

extern void fn_800D6DB4(void *);
extern void fn_800D6D7C(void *, void *, s32);
extern void fn_800D6CA0(void *);
extern f32 fn_8015EFD0(s32);
extern f32 fn_8015F068(s32);
extern f64 fn_801FFD00(f32, f64);
extern f64 fn_801FF45C(f32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D8DC(f32, f32, f32);
extern void fn_800D7534(void);
extern void fn_8018898C(void *, s32);
extern void fn_800F2E50(void *, f32, f32);
extern void fn_800D6B68(void *, void *, f32);

void fn_800F373C(u8 *a) {
    f32 f24;
    f32 f25;
    f32 f26;
    f32 f27;
    f32 f28;
    f32 f30;
    f32 f31;
    f32 t;
    s32 n;
    s32 i;
    u8 *p;
    u8 *q;
    u8 b;

    if (a[0xB] == 0) {
        return;
    }
    fn_800D6DB4(a);
    p = *(u8 **)(a + 0x1C0);
    fn_800D6D7C(a, p + 0x40, *(s32 *)(p + 0x38));
    fn_800D6D7C(a, (void *)lbl_80386298, lbl_8038629C);
    fn_800D6CA0(a);

    if (*(f32 *)(a + 0x1C) > lbl_80389A6C) {
        f27 = lbl_80389A38;
    } else {
        t = lbl_80389A88 * (*(f32 *)(a + 0x1C) - lbl_80389A68);
        f27 = (lbl_80389A14 * fn_8015EFD0((s32)(t * lbl_80389A28))) + lbl_80389A38;
    }
    if (f27 > lbl_80389A14) {
        f28 = lbl_80389A8C;
    } else {
        t = lbl_80389A88 * (f27 - lbl_80389A38);
        f28 = lbl_80389A8C * fn_8015F068((s32)(t / lbl_80389A90));
    }

    f24 = *(f32 *)(a + 0x30);
    t = (lbl_80389A94 * *(f32 *)(a + 0x38)) / *(f32 *)(a + 0x3C);
    f26 = (f32)fn_801FFD00(((lbl_80389A38 - fn_8015EFD0((s32)t)) * lbl_80389A24) * (*(f32 *)(a + 0x34) - f24) + f24, lbl_80389A98);
    if (lbl_80389A38 == f27) {
        f26 = lbl_80389A18;
    }

    f30 = lbl_80389A24;
    f31 = lbl_80389A18;
    f24 = lbl_80389A38;
    f25 = lbl_80389AA0;
    n = (s32)(f32)fn_801FF45C(f27);

    for (i = 0; i < n; i++) {
        if (f26 > (f32)n * f30) {
            f26 -= (f32)n;
        }
        p = *(u8 **)(a + 4);
        b = *(u8 *)(*(u8 **)(p + 0x6C) + 7);
        if (b != 0) {
            q = p + 0x6C + b;
        } else {
            q = 0;
        }
        lbl_802FA0B0[0] = *(f32 *)(q + 0x00);
        lbl_802FA0B0[1] = *(f32 *)(q + 0x04);
        lbl_802FA0B0[2] = *(f32 *)(q + 0x08);
        lbl_802FA0B0[3] = f31;
        lbl_802FA0B0[4] = *(f32 *)(q + 0x0C);
        lbl_802FA0B0[5] = *(f32 *)(q + 0x10);
        lbl_802FA0B0[6] = *(f32 *)(q + 0x14);
        lbl_802FA0B0[7] = f31;
        lbl_802FA0B0[8] = *(f32 *)(q + 0x18);
        lbl_802FA0B0[9] = *(f32 *)(q + 0x1C);
        lbl_802FA0B0[10] = *(f32 *)(q + 0x20);
        lbl_802FA0B0[11] = f31;
        lbl_802FA0B0[12] = *(f32 *)(q + 0x24);
        lbl_802FA0B0[13] = *(f32 *)(q + 0x28);
        lbl_802FA0B0[14] = *(f32 *)(q + 0x2C);
        lbl_802FA0B0[15] = f24;
        p = *(u8 **)(a + 4);
        fn_8015D840(*(f32 *)(p + 0xE8) * (f26 * f28), f31, f31);
        p = *(u8 **)(a + 4);
        {
            f32 v = *(f32 *)(p + 0xE8) * (f24 - f25 * (f32)__fabs(f26));
            fn_8015D8DC(v, v, v);
        }
        fn_800D7534();
        fn_8018898C(lbl_802FA0B0, 0);
        fn_800F2E50(a, f27, f26);
        f26 += f24;
    }
    p = *(u8 **)(a + 4);
    fn_800D6B68(a, p, *(f32 *)(p + 0x188));
}
