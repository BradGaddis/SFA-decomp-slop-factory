#include "types.h"

typedef struct {
    void *p;
    s32   v;
} Hd;

extern f32 lbl_12_rodata_D54[];
extern const f32 lbl_12_rodata_D58;
extern const f32 lbl_12_rodata_DA0;
extern const f32 lbl_12_rodata_DA8;
extern const f32 lbl_12_rodata_DB8;
extern const f32 lbl_12_rodata_DDC;
extern const f32 lbl_12_rodata_DE0;
extern const f32 lbl_12_rodata_DE4;
extern const f32 lbl_12_rodata_DE8;
extern const f32 lbl_12_rodata_DEC;
extern const f32 lbl_12_rodata_DF0;
extern f32 lbl_12_rodata_DF4[];
extern f32 lbl_12_rodata_DF8[];
extern const f32 lbl_12_rodata_DFC;
extern const f32 lbl_12_rodata_E00;
extern f32 lbl_12_rodata_E04[];
extern f32 lbl_12_rodata_E08[];
extern const f32 lbl_12_rodata_E0C;
extern const f32 lbl_12_rodata_E10;
extern const f32 lbl_12_rodata_E14;
extern u8 lbl_12_data_109C[];
extern f32 lbl_12_bss_2D4[];
extern Hd lbl_80386170;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern s32 lbl_80385AFC;
extern u8 lbl_802B2900[];

extern void fn_80089FA4(f32 *);
extern void fn_800139B8(void *, void *, s32, void *);
extern void fn_800134B4(void *, void *, void *);
extern void fn_80011CCC(void *, void *);
extern void fn_800D1780(void *, s32, s32, s32, s32, s32);
extern void fn_800D335C(void *, void *, void *, f32, s32, s32, s32, s32, s32);
extern void fn_800D2EF8(void *, void *);
extern s32 fn_801F9500(void);
extern void fn_800EFBD0(void *, s32, f32, f32);
extern void fn_800EF1A0(void *, s32, void *, s32, s32, f32);
extern void fn_800EF830(void *, s32, f32, f32);
extern void fn_80013160(void *, void *, void *);
extern u32 fn_8001F670(u32, u32);
extern void fn_8003CFD0(void *, void *);

void fn_12_20D20(u8 *self) {
    Hd c;
    Hd o;
    Hd b;
    Hd a;
    f32 v[3];
    u8 m64[0x30];
    u8 m34[0x30];
    f32 t;
    f32 f;
    f32 d;
    f32 e;
    f32 hi;
    s32 i1;
    s32 i2;
    s32 rnd;
    u8 ok;
    u32 *q;
    void *p;
    void *h;

    *(f32 *) (self + 0xD8) += *(f32 *) (self + 0xCC);
    *(f32 *) (self + 0xDC) += *(f32 *) (self + 0xD0);
    *(f32 *) (self + 0xE0) += *(f32 *) (self + 0xD4);
    fn_80089FA4(v);
    *(f32 *) (self + 0xD8) += v[0];
    *(f32 *) (self + 0xDC) += v[1];
    *(f32 *) (self + 0xE0) += v[2];
    *(s16 *) (self + 0xF0) += *(s16 *) (self + 0xEA);
    *(s16 *) (self + 0xF2) += *(s16 *) (self + 0xEC);
    *(s16 *) (self + 0xF4) += *(s16 *) (self + 0xEE);
    *(f32 *) (self + 0x12C) = (lbl_12_rodata_D54[0] - *(f32 *) (self + 0x12C)) * lbl_12_rodata_DB8 * lbl_80385B00 + *(f32 *) (self + 0x12C);
    fn_800139B8(m64, self + 0xF0, 0, self + 0xD8);
    fn_800139B8(m34, self + 0xE4, 0, self + 0xC0);
    fn_800134B4(self + 0xF8, m64, m34);
    fn_80011CCC(self + 0x40, self + 0xF8);

    t = *(f32 *) (self + 0x124);
    t = t < lbl_12_rodata_DA8 ? lbl_12_rodata_DA8 : (t > lbl_12_rodata_DDC ? lbl_12_rodata_DDC : t);
    f = (lbl_12_rodata_DDC * lbl_12_rodata_DA8 - t * lbl_12_rodata_DA8) / (lbl_12_rodata_DA8 * lbl_12_rodata_DA8);
    i1 = (s32) (lbl_12_rodata_DE4 * f + lbl_12_rodata_DE0);
    i2 = (s32) (lbl_12_rodata_DEC * f + lbl_12_rodata_DE8);
    c = *(Hd *) (self + 0x130);
    fn_800D1780(&c, 0xFF, i1, 0x80, i2, -1);

    if (*(f32 *) (self + 0x124) < lbl_12_rodata_DF0) {
        *(f32 *) (self + 0x138) -= lbl_80385B08;
        if (*(f32 *) (self + 0x138) < lbl_12_rodata_D58) {
            rnd = fn_801F9500();
            *(f32 *) (self + 0x138) += lbl_12_rodata_DF4[0] + (lbl_12_rodata_DF4[0] * (f32) rnd) / lbl_12_rodata_DF8[0];
            fn_800D335C(&o, &lbl_80386170, self, lbl_12_rodata_D54[0], 0x2A0, 0, 0, 0, 1);
            ok = 0;
            if (lbl_80386170.p != 0 && *(u32 *) lbl_80386170.p == (u32) lbl_80386170.v) {
                ok = 1;
            }
            if (ok != 0) {
                t = *(f32 *) (self + 0x124);
                hi = lbl_12_rodata_DF0;
                t = t < lbl_12_rodata_DA8 ? lbl_12_rodata_DA8 : (t > hi ? hi : t);
                f = (hi - t) / lbl_12_rodata_DDC;
                i1 = (s32) (lbl_12_rodata_DFC * f + lbl_12_rodata_DFC);
                i2 = (s32) (lbl_12_rodata_E00 * f);
                b = lbl_80386170;
                fn_800D1780(&b, 0xFF, i1, 0xA0, i2, -1);
                a = lbl_80386170;
                fn_800D2EF8(&a, self + 0x40);
                q = lbl_80386170.p;
                ok = 0;
                if (q != 0 && *q == (u32) lbl_80386170.v) {
                    ok = 1;
                }
                q = ok != 0 ? q : 0;
                h = *(void **) ((u8 *) q + 0x1D8);
                rnd = fn_801F9500();
                fn_800EFBD0(h, 2, lbl_12_rodata_E0C, lbl_12_rodata_E04[0] + (lbl_12_rodata_E08[0] * (f32) rnd) / lbl_12_rodata_DF8[0]);
                fn_800EF1A0(h, 2, lbl_12_data_109C, 9, 1, lbl_12_rodata_DA0);
                fn_800EF830(h, 0xC, lbl_12_rodata_E04[0], lbl_12_rodata_D54[0]);
            }
        }
    }

    v[0] = lbl_12_bss_2D4[0] - *(f32 *) (self + 0x11C);
    v[1] = lbl_12_bss_2D4[1] - *(f32 *) (self + 0x120);
    v[2] = lbl_12_bss_2D4[2] - *(f32 *) (self + 0x124);
    fn_80013160(v, v, self + 0xF8);
    d = v[0] * v[0];
    e = v[2] * v[2];
    if (d + e < lbl_12_rodata_E10) {
        fn_8001F670(*(u32 *) (self + 0x10), 0xA2);
    }
    if (*(f32 *) (self + 0x124) < lbl_12_rodata_E14) {
        fn_8003CFD0(lbl_802B2900, self);
    } else {
        *(s32 *) (self + 0x128) -= lbl_80385AFC;
        if (*(s32 *) (self + 0x128) <= 0) {
            fn_8003CFD0(lbl_802B2900, self);
        }
    }
}