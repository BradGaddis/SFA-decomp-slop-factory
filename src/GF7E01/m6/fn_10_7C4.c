#include "types.h"

typedef struct S7C4 {
    u8   pad0[0x6];
    u16  f06;
    u8   pad1[0x18];      /* 0x08..0x1F */
    void *f20;
    void *f24;
    void *f28;
    void *f2c;
    u8   pad2[0x8];       /* 0x30..0x37 */
    s32  f38;
    u8   pad3[0x3E];      /* 0x3C..0x79 */
    u8   f7a;
    u8   f7b;
    u8   f7c;
    u8   f7d;
    u8   pad4[0xC];       /* 0x7E..0x89 */
    u8   f8a;
    u8   f8b;
    u8   f8c;
    s8   f8d;
    u8   pad5[0x16];      /* 0x8E..0xA3 */
    s32  fa4;
    u8   pad6[0x38];      /* 0xA8..0xDF */
    s32  fe0;
    u8   pad7[8];         /* 0xE4..0xEB */
    s32  fec;
    u8   pad8[4];         /* 0xF0..0xF3 */
    s32  ff4;
    u8   pad9[8];         /* 0xF8..0xFF */
    f32  f100;
    f32  f104;
    f32  f108;
    u8   pad10[4];        /* 0x10C..0x10F */
    f32  f110;
    f32  f114;
    f32  f118;
    f32  f11c;
    u8   pad11[0x11C];    /* 0x120..0x23B */
    s32  f23c;
    u8   pad12[0x10];     /* 0x240..0x24F */
    s32  f250;
    u8   pad13[4];        /* 0x254..0x257 */
    u8   f258;
} S7C4;

extern u8  lbl_802B2900[];
extern s32 lbl_80385B0C;
extern u32 lbl_80385B74[];
extern u32 lbl_80385BE4;
extern S7C4 *lbl_10_bss_0;
extern u8  lbl_10_data_38[];
extern const f32 lbl_10_rodata_38C[];
extern const f32 lbl_10_rodata_42C;
extern const f32 lbl_10_rodata_430;
extern const f32 lbl_10_rodata_434;
extern u8  lbl_10_rodata_3F8[];

extern S7C4 *fn_8003D1D4(u8 *name, s32 a, s32 idx, s32 size);
extern void fn_80015E80(void);
extern void fn_80177E2C(s32, s32);
extern void fn_80177EC8(s32, f32, f32, f32);
extern void fn_80177EF0(s32, f32, f32, f32);
extern void fn_80177E7C(s32, f32, f32, f32);
extern void fn_80177F38(f32, f32, f32);
extern void fn_80177F18(s32, s32);
extern void fn_80177DE8(s32, s32);
extern void fn_801FA8E4(void *dst, s32 d);
extern s32 fn_8017A6CC(void);
extern s32 fn_801776B8(void);
extern void fn_801F75F0(u8 *msg, s32, s32, ...);
extern s32 fn_800AC854(s32);
extern void fn_10_2368(S7C4 *p);
extern void fn_800B0F7C(s32);
extern void fn_800B0EC4(void *);
extern void fn_800B0EB0(void *);
extern void fn_800B0E88(void *);
extern void fn_800B0ED8(s32);
extern void fn_800B14B4(s32);
extern void fn_10_178(void);
extern void fn_10_12B4(void);
extern void fn_10_1078(void);
extern void fn_10_BD8(void);
extern void fn_10_A58(void);
extern void fn_10_11F0(void);
extern void fn_10_110C(void);
extern void fn_10_2280(void);

s32 fn_10_7C4(S7C4 *a, s32 b, s32 c, s32 d) {
    s32 vd;
    s32 vc;
    s32 vb;
    s32 x;
    s32 y;

    vd = d;
    vc = c;
    vb = b;
    a = fn_8003D1D4(lbl_802B2900, (s32) a, -1, 0x400);
    if (a == 0) {
        goto fail;
    }
    a->f20 = (void *) fn_10_12B4;
    a->f24 = (void *) fn_10_1078;
    a->f2c = (void *) fn_10_BD8;
    a->f28 = (void *) fn_10_A58;
    a->f06 |= 1;
    lbl_80385B0C = 0;
    fn_80015E80();
    fn_80177E2C(0, 1);
    fn_80177EC8(0, lbl_10_rodata_42C, lbl_10_rodata_42C, lbl_10_rodata_42C);
    fn_80177EF0(0, lbl_10_rodata_42C, lbl_10_rodata_42C, lbl_10_rodata_42C);
    fn_80177E7C(0, lbl_10_rodata_430, lbl_10_rodata_430, lbl_10_rodata_430);
    fn_80177F38(lbl_10_rodata_434, lbl_10_rodata_434, lbl_10_rodata_434);
    fn_80177F18(0, 0x40);
    fn_80177DE8(0, 1);
    a->f100 = lbl_10_rodata_38C[0];
    a->f104 = lbl_10_rodata_38C[0];
    a->f108 = lbl_10_rodata_430;
    a->f110 = lbl_10_rodata_38C[0];
    a->f114 = lbl_10_rodata_42C;
    a->f118 = lbl_10_rodata_38C[0];
    a->f8a = vb;
    a->f7a = 1;
    a->f7b = 0;
    a->f7d = 0;
    a->ff4 = 0x14;
    a->fe0 = 0;
    a->fec = 0;
    a->f11c = lbl_10_rodata_42C;
    a->fa4 = -1;
    fn_801FA8E4(&a->f258, vd);
    lbl_10_bss_0 = a;
    y = fn_8017A6CC();
    x = fn_801776B8();
    fn_801F75F0(lbl_10_rodata_3F8, x, y);
    lbl_10_bss_0->f23c = lbl_80385B74[0] + lbl_80385BE4;
    a->f38 = fn_800AC854(0);
    fn_10_2368(a);
    fn_800B0F7C(1);
    fn_800B0EC4((void *) fn_10_11F0);
    fn_800B0EB0((void *) fn_10_110C);
    fn_800B0E88((void *) fn_10_2280);
    a->f250 = vc;
    if (a->f250 & 0x100) {
        a->f8d = lbl_10_data_38[vb * 0x40 + 4];
    } else {
        a->f8d = 1;
    }
    fn_800B0ED8(a->f8d);
    fn_800B14B4(a->f250);
    fn_10_178();
    return (s32) a;
fail:
    return 0;
}
