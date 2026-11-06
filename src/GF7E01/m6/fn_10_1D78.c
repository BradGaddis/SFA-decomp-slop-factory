#include "types.h"

typedef struct S1D78 {
    u8  pad0[0x98];
    s32 f98;
    u8  pad1[0xC];       /* 0x9C..0xA7 */
    f32 fa8;
    u8  pad2[4];         /* 0xAC..0xAF */
    f32 fb0;
    u8  pad3[0x4C];      /* 0xB4..0xFF */
    f32 f100[4];         /* 0x100..0x10F */
    f32 f110[4];         /* 0x110..0x11F */
    u8  pad4[0xE0];      /* 0x120..0x1FF */
    f32 f200;
    f32 f204;
    f32 f208;
    u8  pad5[4];         /* 0x20C..0x20F */
    f32 f210[4];         /* 0x210..0x21F */
    f32 f220[4];         /* 0x220..0x22F */
    s32 f230;
    s32 f234;
    s32 f238;
    u8  pad6[0x14];      /* 0x23C..0x24F */
    s32 f250;
    s32 f254;
} S1D78;

extern u8  lbl_8029A8B0[];
extern const f32 lbl_10_rodata_38C;
extern const f32 lbl_10_rodata_42C;
extern const f32 lbl_10_rodata_498;
extern const f32 lbl_10_rodata_558;
extern const f32 lbl_10_rodata_55C;
extern const f32 lbl_10_rodata_560;
extern const f32 lbl_10_rodata_564;
extern const f32 lbl_10_rodata_568;
extern const f32 lbl_10_rodata_56C;

extern f32  fn_8015EFD0(s32 a);
extern f32  fn_8015F068(s32 a);
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_8015CD34(void);
extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);
extern s32  fn_8015D484(s32);
extern void fn_8015D2A4(s32);
extern void fn_8015E974(void *, void *);
extern void fn_8015CD98(void);
extern void fn_801800C4(void *, void *, void *);
extern void fn_800138A0(void *, void *, s32, void *);
extern void fn_80011CCC(void *, void *);
extern void *memcpy(void *, const void *, u32);
extern f32  fn_800182F0(void *, s32);
extern void fn_8008ADC0(s32, f32);

#define WRAP30(v) ((v) < -0x1E ? (v) + 0x1E : ((v) > 0x1E ? (v) - 0x1E : 0))

void fn_10_1D78(S1D78 *p) {
    s16 ang[3];
    f32 vec[3];
    u8  b3[0x80] __attribute__((aligned(16)));
    u8  b2[0x50] __attribute__((aligned(16)));
    u8  b1[0x30] __attribute__((aligned(16)));
    u8  b0[0x40] __attribute__((aligned(16)));
    s32 t;
    f32 r;

    t = WRAP30(*(s16 *)(lbl_8029A8B0 + 0x56));
    p->f234 = (s32)((f32)p->f234 - lbl_10_rodata_558 * (f32)t);

    t = WRAP30(*(s16 *)(lbl_8029A8B0 + 0x58));
    p->f230 = (s32)((f32)p->f230 - lbl_10_rodata_558 * (f32)t);

    t = WRAP30(*(s16 *)(lbl_8029A8B0 + 0x70));
    p->f204 = (f32)p->f204 - lbl_10_rodata_55C * (f32)t;

    t = WRAP30(*(s16 *)(lbl_8029A8B0 + 0x6E));
    p->f204 = (f32)p->f204 + lbl_10_rodata_55C * (f32)t;

    t = WRAP30(*(s16 *)(lbl_8029A8B0 + 0x5A));
    if (t != 0) {
        p->f200 += lbl_10_rodata_560 * ((f32)t * fn_8015EFD0(p->f234));
        p->f208 -= lbl_10_rodata_560 * ((f32)t * fn_8015F068(p->f234));
    }

    t = WRAP30(*(s16 *)(lbl_8029A8B0 + 0x5C));
    if (t != 0) {
        p->f200 -= lbl_10_rodata_560 * ((f32)t * fn_8015F068(p->f234));
        p->f208 -= lbl_10_rodata_560 * ((f32)t * fn_8015EFD0(p->f234));
    }

    fn_8017703C(lbl_10_rodata_38C, lbl_10_rodata_38C, lbl_10_rodata_564,
                lbl_10_rodata_568, lbl_10_rodata_38C, lbl_10_rodata_42C);
    fn_8015CD34();
    fn_8015D1C4();
    fn_8015D840(p->f200, p->f204, p->f208);
    fn_8015D484(p->f234);
    fn_8015D2A4(p->f230);
    fn_8015E974(p->f210, p->f100);
    fn_8015D1C4();
    fn_8015D484(p->f234);
    fn_8015D2A4(p->f230);
    fn_8015E974(p->f220, p->f110);
    fn_8015CD98();
    fn_801800C4(&p->f200, p->f210, p->f220);

    vec[0] = p->f200;
    vec[1] = p->f204;
    vec[2] = p->f208;
    ang[0] = p->f230;
    ang[1] = p->f234;
    ang[2] = p->f238;
    fn_800138A0(b1, ang, 0, vec);
    fn_80011CCC(b0, b1);
    memcpy(b3, b0, 0x40);

    *(f32 *)(b2 + 0x3C) = lbl_10_rodata_56C;
    *(f32 *)(b2 + 0x2C) = lbl_10_rodata_38C;
    *(f32 *)(b2 + 0x30) = lbl_10_rodata_38C;
    *(f32 *)(b2 + 0x34) = lbl_10_rodata_564;
    *(f32 *)(b2 + 0x38) = lbl_10_rodata_568;
    r = fn_800182F0(b2, 0);
    if (!(p->f250 & 0x200)) {
        fn_8008ADC0(0, r);
    }
}
