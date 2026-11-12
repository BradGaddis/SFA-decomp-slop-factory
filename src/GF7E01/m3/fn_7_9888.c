#include "types.h"

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    void *f10;
    void *f14;
    void *f18;
} Obj;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    u32 f28;
    u32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    u32 f40;
    u32 f44;
    u32 pad0;
    u32 pad1;
} A48;

extern u8 *lbl_7_bss_20;
extern u8 lbl_7_data_CE8[];
extern u32 lbl_7_data_CF8[];
extern const f32 lbl_7_rodata_2EC;
extern const f32 lbl_7_rodata_2E0;
extern const f64 lbl_7_rodata_320;

extern u32 *fn_8_4E4C(s32, u32 *, void *, void *);
extern void fn_8015CD34();
extern void fn_8015D974(f32 (*)[4]);
extern void fn_80170E18(A48 *);
extern void fn_8015CD98();

void fn_7_9888(s32 arg0, Obj *arg1) {
    A48 a;
    f32 b[4][4] __attribute__((aligned(16)));
    u8 *p;
    u8 *e;
    s32 n;

    p = lbl_7_bss_20;
    n = *(s32 *)(p + 0x74) + 1;
    *(s32 *)(p + 0x74) = n;
    if (n >= (s32)(s8)lbl_7_data_CE8[*(s32 *)(p + 0x68) * 0x10 + 7]) {
        e = &lbl_7_data_CE8[*(s32 *)(lbl_7_bss_20 + 0x68) * 0x10];
        if (*(void **)(e + 0xC) != NULL && (s8)e[8] == 0) {
            (*(void (**)())(e + 0xC))();
        }
    }

    a.f00 = lbl_7_rodata_2E0;
    a.f04 = lbl_7_rodata_2E0;
    a.f08 = lbl_7_rodata_2E0;
    a.f10 = lbl_7_rodata_2E0;
    a.f14 = lbl_7_rodata_2E0;
    a.f18 = (f32)(s32)arg1->f04;
    a.f1C = (f32)(s32)arg1->f08;
    a.f20 = lbl_7_rodata_2EC;
    a.f24 = lbl_7_rodata_2EC;
    a.f28 = 0;
    a.f2C = 0;
    {
        u8 *m = arg1->f10;
        u8 *v = arg1->f14;
        a.f30 = *(f32 *)(m + 0);
        a.f34 = *(f32 *)(m + 4);
        a.f38 = *(f32 *)(m + 8);
        a.f3C = *(f32 *)(m + 0xC) + *(f32 *)(v + 0xC);
        a.f40 = lbl_7_data_CF8[arg1->f0C] | 0x514;
        a.f44 = fn_8_4E4C(arg0, lbl_7_data_CF8, v, m)[arg1->f00];
    }
    fn_8015CD34();

    {
        u8 *r = arg1->f18;
        b[0][0] = *(f32 *)(r + 0);
        b[1][0] = *(f32 *)(r + 4);
        b[2][0] = lbl_7_rodata_2E0;
        b[3][0] = *(f32 *)(r + 0x10);
        b[0][1] = *(f32 *)(r + 8);
        b[1][1] = -*(f32 *)(r + 0xC);
        b[2][1] = lbl_7_rodata_2E0;
        b[3][1] = *(f32 *)(r + 0x14);
        b[0][2] = lbl_7_rodata_2E0;
        b[1][2] = lbl_7_rodata_2E0;
        b[2][2] = lbl_7_rodata_2EC;
        b[3][2] = lbl_7_rodata_2E0;
        b[0][3] = lbl_7_rodata_2E0;
        b[1][3] = lbl_7_rodata_2E0;
        b[2][3] = lbl_7_rodata_2E0;
        b[3][3] = lbl_7_rodata_2EC;
    }
    fn_8015D974(b);
    fn_80170E18(&a);
    fn_8015CD98();
}
