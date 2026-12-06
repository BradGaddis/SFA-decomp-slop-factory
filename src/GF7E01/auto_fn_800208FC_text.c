#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

extern f32 fn_80020510(Vec *out, const Vec *in);
extern void fn_8015E8A8(Vec *out, const Vec *a, const Vec *b);
extern void fn_8015E8DC(Vec *out, const Vec *v, f32 scale);
extern f32 fn_8015ECBC(const void *a, const void *b);
extern void fn_8015EAE8(Vec *out, Vec *in);
extern u32 fn_80031934(u32 arg0, u32 arg1, s32 c, s32 d);
extern f32 fn_800317AC(s32 n, f32 a, f32 b, f32 c, f32 d, f32 e);
extern u32 fn_800319F0(void *out1, void *out2, const void *in);
extern void fn_8015D1C4(u32);
extern void fn_8015D484(u32);
extern void fn_8015D2A4(u32);

extern const f32 lbl_80385B08;
extern f32 lbl_80385CB8;
extern u8 lbl_80385CBC;
extern u8 lbl_80223480[];
extern const f32 lbl_80386F38;
extern const f32 lbl_80386F4C;
extern const f32 lbl_80386F50;
extern const f32 lbl_80386F54;
extern const f32 lbl_80386F58;
extern const f32 lbl_80386F5C;
extern const f32 lbl_80386F60;
extern const f64 lbl_80386F68;

void fn_800208FC(u8 *a0, Vec *a1, u8 *a2, f32 *a3, f32 fa0) {
    Vec m __attribute__((aligned(16)));
    Vec n __attribute__((aligned(16)));
    s32 o14;
    s32 o10;
    f32 f31;
    f32 t;
    f32 u;
    f32 v;
    f32 w;
    f32 e;
    s32 d;
    u32 old94;

    fn_8015E8A8(&m, a1, (Vec *)(a0 + 0x80));
    f31 = fn_80020510(&m, &m);
    fn_800319F0(&o14, &o10, &m);
    if (o14 > *(s32 *)(a2 + 0x38)) {
        o14 = *(s32 *)(a2 + 0x38);
    }
    if (o14 < *(s32 *)(a2 + 0x3c)) {
        o14 = *(s32 *)(a2 + 0x3c);
    }
    *(u32 *)(a0 + 0x90) = fn_80031934(*(u32 *)(a0 + 0x90), (u32)o14, *(s16 *)(a2 + 0x40), 0);
    d = o10 - *(u32 *)(a0 + 0x94);
    d = (u16)d;
    if (d >= 0x8000) {
        d -= 0x10000;
    }
    if ((s8)lbl_80385CBC == 0) {
        lbl_80385CBC = 1;
        lbl_80385CB8 = lbl_80386F4C;
    }
    t = f31 / lbl_80385CB8;
    u = lbl_80386F54 - (f32)__fabs((f32)d / lbl_80386F50);
    v = t;
    if (t > lbl_80386F58) {
        v = lbl_80386F58;
    }
    w = (u * (v - 1.0f)) + 1.0f;
    *(f32 *)(a2 + 0x10) = fn_800317AC(150, *(f32 *)(a2 + 0x10),
                                      (w * lbl_80386F5C) * (*(f32 *)(a2 + 0x14) - *(f32 *)(a2 + 0x18)) + *(f32 *)(a2 + 0x18),
                                      lbl_80386F38, w, *(f32 *)(a2 + 0x18));
    e = ((f32)__fabs(u) * (f32)(*(s32 *)(a2 + 0x34) - *(s32 *)(a2 + 0x30))) + (f32)*(s32 *)(a2 + 0x30);
    if (d < 0) {
        e = -e;
    }
    *(u32 *)(a0 + 0x98) = fn_80031934(*(u32 *)(a0 + 0x98), (s32)(lbl_80386F60 * e), 430, 0);
    old94 = *(u32 *)(a0 + 0x94);
    *(u32 *)(a0 + 0x94) = old94 + (s32)e;
    fn_8015D1C4(old94);
    fn_8015D484(*(u32 *)(a0 + 0x94));
    fn_8015D2A4(*(u32 *)(a0 + 0x90));
    fn_8015EAE8((Vec *)(a2 + 0x20), (Vec *)lbl_80223480);
    fn_8015E8DC(&n, (Vec *)(a2 + 0x20), *(f32 *)(a2 + 0x10) * lbl_80385B08);
    *(f32 *)(a0 + 0x80) += n.x;
    *(f32 *)(a0 + 0x84) += n.y;
    *(f32 *)(a0 + 0x88) += n.z;
    if (a3 != 0) {
        a3[0] = f31;
        a3[1] = fn_8015ECBC(&m, a2 + 0x20);
    }
}
