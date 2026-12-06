#include "types.h"

typedef struct {
    u8 pad00[0x34];
    s32 f34;    /* 0x34 */
    u8 pad38[0xA6];
    s16 fDE;    /* 0xDE */
    u8 padE0[0x25C];
    s8 f33C;    /* 0x33C */
    s8 f33D;
    s8 f33E;    /* 0x33E */
    u8 pad33F;
    u8 pad340[0x5C];
    f32 f39C;   /* 0x39C */
} Ent;

typedef struct {
    u8 pad00[0x38];
    u32 *f38;   /* 0x38 */
    u32 f3C;    /* 0x3C */
    f32 f40;    /* 0x40 */
    u8 pad44[4];
    s32 f48;    /* 0x48 */
} Obj;

typedef struct {
    u8 pad000[0x228];
    s16 f228;   /* 0x228 */
    u8 pad22A[2];
    f32 f22C;   /* 0x22C */
    f32 f230;   /* 0x230 */
    f32 f234;   /* 0x234 */
} Data;

typedef struct {
    u32 x, y, z;
} VecU;

typedef struct {
    f32 x;      /* 0x00 */
    f32 y;      /* 0x04 */
    f32 z;      /* 0x08 */
} __attribute__((aligned(16))) Vec;

extern Data lbl_16_data_0;
extern s32 lbl_16_bss_2B8;
extern s8 lbl_16_bss_2BC;
extern Vec lbl_16_rodata_21C;
extern Vec lbl_16_rodata_210;
extern f32 lbl_16_rodata_23C;
extern f32 lbl_16_rodata_244;
extern f32 lbl_16_rodata_2A0;
extern f32 lbl_16_rodata_2A4;
extern f32 lbl_80385B08;

extern u32 fn_8001DB04(s32);
extern f32 fn_8015EFD0(s32);
extern f32 fn_8015F068(s32);
extern void fn_800CF3D0(Ent *, s32, void *, void *, s32, f32);
extern void fn_8015D214(void *);
extern void fn_8015D484(s32);
extern void fn_8015EA1C(void *, const Vec *, u32, s32 *);
extern void fn_8015EAE8(void *, void *);
extern void fn_80026DFC(Obj *, void *, void *, s32, u32);

void fn_16_1B9C(Obj *arg0) {
    u32 *p;
    Ent *e;
    Data *d = &lbl_16_data_0;
    Vec v1;
    Vec vout;
    Vec v0;
    f32 f;
    u32 r;
    u32 q;

    p = arg0->f38;
    if (p != 0 && *p == arg0->f3C) {
        e = (Ent *) p;
    } else {
        e = 0;
    }
    if (e == 0) {
        return;
    }
    if (e->f34 != 2) {
        return;
    }
    if (e->f33C != 0) {
        return;
    }
    if (e->f39C >= d->f234) {
        return;
    }
    if (e->f33E == 0) {
        return;
    }
    if (e->fDE <= 0) {
        return;
    }
    arg0->f40 = arg0->f40 - lbl_80385B08;
    if (!(arg0->f40 <= lbl_16_rodata_23C)) {
        return;
    }
    if ((r = fn_8001DB04(0)) != 0) {
        if (lbl_16_bss_2BC == 0) {
            lbl_16_bss_2BC = 1;
            lbl_16_bss_2B8 = 0;
        }
        v1.x = lbl_16_rodata_23C;
        v1.y = lbl_16_rodata_2A0;
        v1.z = lbl_16_rodata_23C;
        *(VecU *) &v0 = *(VecU *) &lbl_16_rodata_21C;
        f = lbl_16_rodata_210.x * fn_8015EFD0(lbl_16_bss_2B8);
        v0.y = lbl_16_rodata_210.y;
        v0.x = f;
        v0.z = lbl_16_rodata_210.x * -fn_8015F068(lbl_16_bss_2B8);
        fn_800CF3D0(e, 0x65, (u8 *) e + 0x40, &v0, 1, lbl_16_rodata_244);
        fn_8015D214(&((Obj *) e)->f40);
        fn_8015D484(lbl_16_bss_2B8);
        q = (u32) (lbl_16_bss_2B8 + 0x10000);
        lbl_16_bss_2B8 = (s32) (u16) (q - 0x6000);
        fn_8015EA1C(&vout, &lbl_16_rodata_210, q, &lbl_16_bss_2B8);
        fn_8015EAE8(&v1, &v1);
        fn_80026DFC(arg0, &vout, &v1, 0x65, r);
        arg0->f48 = arg0->f48 - 1;
    } else {
        arg0->f48 = 0;
    }
    if (arg0->f48 > 0) {
        arg0->f40 = d->f230;
        return;
    }
    arg0->f40 = lbl_16_rodata_244 + e->f39C / lbl_16_rodata_2A4;
    arg0->f48 = (s32) ((f32) d->f228 - e->f39C / d->f22C);
}
