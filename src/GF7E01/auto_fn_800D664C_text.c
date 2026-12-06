#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u32 w[12];
} Blk30;

typedef struct {
    u8 pad04[4];
    u8 b04;
    u8 pad05;
    u16 w06;
    u8 pad08[0x18];
    void (*f20)(void);
    void (*f24)(void);
    void (*f28)(void);
    void (*f2C)(void);
    u8 pad30[8];
    void *p38;
    u32 w3C;
    u32 w40;
    u16 w44;
    u8 b46;
    u8 b48;
    u8 b49;
    u16 w4A;
    u8 b4C;
    u8 pad4D;
    u16 w4E;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    f32 f68;
    u8 *p6C;
    u8 pad70[0x70];
    void *pE0;
    void *pE4;
    f32 fE8;
    f32 fEC;
    f32 fF0;
    f32 fF4;
    u8 padF8[0xC];
    Vec v104;
    Vec v110;
    Vec v11C;
    Vec v128;
    f32 f134;
    Vec v138;
    Vec v144;
    s16 s150;
    s16 s152;
    s16 s154;
    s16 w156;
    u8 b158;
    u8 pad159[3];
    f32 f15C;
    u8 pad160[0x18];
    Vec v178;
    f32 f184;
    u8 pad188[0x1C];
    u32 w1A4;
    u8 b1A8;
    u8 pad1A9[2];
    u8 b1AB;
    u32 *p1AC;
    s32 w1B0;
    u8 pad1B4[0x20];
    u16 w1D4;
    u8 b1D6;
    u8 pad1D7;
    u8 *p1D8;
    u8 buf1DC[];
} Obj;

extern const f32 lbl_8038946C;
extern const f32 lbl_80389470;
extern const f32 lbl_803894B0;
extern Vec lbl_802D2700;
extern u8 lbl_802D270C[];
extern u8 lbl_8025ACA0[];
extern u8 lbl_802D28C0[];
extern u8 lbl_80213C68[];
extern u8 lbl_802D452C[];
extern u8 lbl_802B2900[];
extern s16 lbl_80386168[3];

extern void fn_800D6B48(void);
extern void fn_800D6B44(void);
extern void fn_800D6B04(void);
extern void fn_800D6B24(void);
extern void *fn_8003D1D4(void *, void *, s32, s32);

void fn_800D664C(Obj *arg0, u32 **arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 *rec;
    u16 *rec16;
    u8 *tab;
    void (**vt)(void *, void *, void *);
    u32 *p4;
    u32 *p5;
    u32 *p6;
    u32 *p7;
    u32 *p9;
    u8 *d;
    void *r;
    s32 i;
    s32 neg1;

    neg1 = -1;
    arg0->p38 = arg1;
    arg0->f20 = fn_800D6B48;
    arg0->f24 = fn_800D6B44;
    arg0->f2C = fn_800D6B24;
    arg0->f28 = fn_800D6B04;
    arg0->b04 = 0x0B;
    arg0->w06 |= 1;
    arg0->w44 = arg4 != 0;
    arg0->b46 = 0;
    arg0->b48 = 0;
    arg0->f50 = lbl_8038946C;
    arg0->f5C = lbl_8038946C;
    arg0->f60 = lbl_80389470;
    arg0->f64 = lbl_80389470;
    arg0->v178.x = lbl_802D2700.x;
    arg0->v178.y = lbl_802D2700.y;
    arg0->v178.z = lbl_802D2700.z;
    arg0->f184 = lbl_803894B0;
    arg0->b49 = 0;
    arg0->w4A = 0;
    arg0->b4C = 0xFF;
    arg0->w4E = 0x64;
    arg0->b1A8 = 0;
    arg0->w1A4 = 0;
    arg0->f54 = lbl_80389470;
    arg0->f58 = lbl_8038946C;
    arg0->f68 = lbl_8038946C;
    arg0->w3C = arg2;
    arg0->w40 = arg3;
    arg0->w156 = neg1;
    arg0->f15C = lbl_8038946C;
    arg0->p1AC = 0;
    arg0->w1B0 = (arg0->p1AC != NULL) ? (s32) *arg0->p1AC : neg1;
    arg0->b1AB = 0;
    arg0->pE0 = lbl_8025ACA0;
    arg0->pE4 = lbl_802D28C0;
    arg0->fE8 = lbl_80389470;
    arg0->p6C = lbl_80213C68 + 0x24;

    d = arg0->p6C;
    if (d[4] != 0) {
        p4 = (u32 *) ((u8 *) arg0 + (d[4] + 0x6C));
    }
    *p4 = 0;
    d = arg0->p6C;
    if (d[5] != 0) {
        p5 = (u32 *) ((u8 *) arg0 + (d[5] + 0x6C));
    }
    *p5 = 0;
    d = arg0->p6C;
    if (d[6] != 0) {
        p6 = (u32 *) ((u8 *) arg0 + (d[6] + 0x6C));
    }
    *p6 = 0;
    d = arg0->p6C;
    if (d[9] != 0) {
        p9 = (u32 *) ((u8 *) arg0 + (d[9] + 0x6C));
    }
    *(Blk30 *) p9 = *(Blk30 *) lbl_802D270C;
    d = arg0->p6C;
    p7 = (d[7] != 0) ? (u32 *) ((u8 *) arg0 + d[7] + 0x6C) : NULL;
    *(Blk30 *) p7 = *(Blk30 *) p9;

    if (&lbl_802D2700 == NULL) {
        arg0->w44 &= ~2;
    } else {
        arg0->w44 |= 2;
        arg0->fEC = lbl_802D2700.x;
        arg0->fF0 = lbl_802D2700.y;
        arg0->fF4 = lbl_802D2700.z;
    }

    arg0->v104.x = lbl_802D2700.x;
    arg0->v104.y = lbl_802D2700.y;
    arg0->v104.z = lbl_802D2700.z;
    arg0->v110.x = arg0->v104.x;
    arg0->v110.y = arg0->v104.y;
    arg0->v110.z = arg0->v104.z;
    arg0->v11C.x = lbl_802D2700.x;
    arg0->v11C.y = lbl_802D2700.y;
    arg0->v11C.z = lbl_802D2700.z;
    arg0->v128.x = arg0->v11C.x;
    arg0->v128.y = arg0->v11C.y;
    arg0->v128.z = arg0->v11C.z;
    arg0->f134 = lbl_8038946C;
    arg0->s150 = lbl_80386168[0];
    arg0->s152 = lbl_80386168[1];
    arg0->s154 = lbl_80386168[2];
    arg0->v138.x = lbl_802D2700.x;
    arg0->v138.y = lbl_802D2700.y;
    arg0->v138.z = lbl_802D2700.z;
    arg0->v144.x = lbl_802D2700.x;
    arg0->v144.y = lbl_802D2700.y;
    arg0->v144.z = lbl_802D2700.z;
    arg0->b158 = 0;

    rec = *(u32 **) arg0->p38;
    rec16 = (u16 *) rec;
    tab = lbl_802D452C + (rec16[0] - 0x29D) * 0x54;
    arg0->w1D4 = *(u32 *) tab;
    arg0->b1D6 = *((u8 *) rec + 3);
    arg0->p1D8 = arg0->buf1DC;
    if ((u32) arg0->w1D4 * arg0->b1D6 > 0x210) {
        r = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
        if (r != NULL) {
            arg0->p1D8 = (u8 *) r + 0x38;
        } else {
            arg0->b1D6 = 0;
        }
    }
    if (arg0->b1D6 != 0) {
        for (i = 0; i < arg0->b1D6; i++) {
            *(u32 *) (arg0->p1D8 + arg0->w1D4 * i) = *(u32 *) (tab + 4);
            vt = *(void (***)(void *, void *, void *)) (arg0->p1D8 + arg0->w1D4 * i);
            vt[2](arg0->p1D8 + arg0->w1D4 * i, arg0, (u8 *) rec + 4);
            rec += 2;
        }
    }
}
