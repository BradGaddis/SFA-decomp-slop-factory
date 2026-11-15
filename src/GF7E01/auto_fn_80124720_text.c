#include "types.h"

typedef struct S {
    u8 pad_000[0xA8];
    u32 f_0A8;
    u8 pad_0AC[0x44];
    f32 f_0F0;
    u8 pad_0F4[0x9C];
    u8 f_190[0x10];
    u8 f_1A0[0x18];
    u8 f_1B8[0x38];
    f32 f_1F0;
    f32 f_1F4;
    f32 f_1F8;
    u8 pad_1FC[0x60];
    s16 f_25C;
    s16 f_25E;
    s16 f_260;
    u8 pad_262[0x32];
    s8 f_294;
    u8 f_295;
} S;

extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015D2A4(s32);
extern void fn_8015D484(s32);
extern void fn_80019808(u32, void *, void *);
extern void fn_80019898(u32, u32);
extern void fn_800198B8(void);
extern void fn_80019B90(void);
extern void fn_80019BE0(void);
extern void fn_80019C50(void *);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D214(void *);
extern void fn_8015D25C(void *);
extern void fn_8015D840(f32, f32, f32);
extern void fn_801621B0(u32, f32);

extern const f32 lbl_8038A874;
extern const f32 lbl_8038A890;
extern u8 lbl_802600F0[];

void fn_80124720(S *p) {
    u8 sp10[0x40] __attribute__((aligned(16)));
    S *q;
    u8 *base;
    f32 *f;
    u8 *o;
    u8 *e;
    f32 v;
    f32 t;
    s32 i;
    s16 id;

    base = lbl_802600F0;
    q = p;
    p->f_295 = 0;
    v = fn_80070990(p->f_0A8, (u8 *) p + 0x40, p->f_0F0);
    fn_8015D214((u8 *) p + 0x40);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019A1C(1);
    fn_80019C50(p->f_190);
    fn_80019808(0, p->f_1B8, p->f_1A0);
    fn_80019898(0, 1);
    if (v > lbl_8038A874) {
        fn_801621B0(p->f_0A8, v);
        p->f_295 += 1;
    }
    f = (f32 *) (base + 0x1DC);
    o = base + 0x1D0;
    i = 0;
    do {
        fn_8015CD34();
        fn_8015D840(f[0], f[1], f[2]);
        fn_801621B0(*(u32 *) o, v);
        fn_8015CD98();
        i++;
        o += 4;
        f += 3;
    } while (i < 3);
    if (p->f_294 != 0) {
        fn_801621B0(0x906, v);
    }
    t = lbl_8038A874;
    e = (u8 *) q;
    o = (u8 *) q;
    f = (f32 *) (base + 0x200);
    i = 0;
    do {
        fn_8015CD34();
        fn_8015D840(*(f32 *) (e + 0x1F0), *(f32 *) (e + 0x1F4), *(f32 *) (e + 0x1F8));
        id = *(s16 *) (o + 0x260);
        if (id != 0) {
            fn_8015D2A4(id);
        }
        id = *(s16 *) (o + 0x25C);
        if (id != 0) {
            fn_8015D2A4(id);
        }
        id = *(s16 *) (o + 0x25E);
        if (id != 0) {
            fn_8015D484(id);
        }
        fn_8015D25C(sp10);
        v = fn_80070990(*(u32 *) f, sp10, lbl_8038A890);
        if (v > t) {
            fn_801621B0(*(u32 *) f, v);
            p->f_295 += 1;
        }
        fn_8015CD98();
        i++;
        o += 6;
        f += 1;
        e += 0xC;
    } while (i < 9);
    fn_800198B8();
    fn_800198B8();
    fn_80019B90();
}
