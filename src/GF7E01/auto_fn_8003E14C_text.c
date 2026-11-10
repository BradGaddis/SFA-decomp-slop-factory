#include "types.h"

typedef struct CObj CObj;
typedef struct CArgs CArgs;
typedef struct CVec CVec;

struct CVec {
    void *p0; /* 0x00 */
    void *p1; /* 0x04 */
    void *p2; /* 0x08 */
};

struct CArgs {
    s32 count; /* 0x00 */
    s32 f04;   /* 0x04 */
    void *fn[1]; /* 0x08 */
};

struct CObj {
    u8 pad00[0x06];
    u16 f06;          /* 0x06 */
    u8 pad08[0x38];
    f32 f40;          /* 0x40 */
    f32 f44;          /* 0x44 */
    f32 f48;          /* 0x48 */
    u32 f4C;          /* 0x4C */
    u32 f50;          /* 0x50 */
    u32 f54;          /* 0x54 */
    u32 f58;          /* 0x58 */
    f32 f5C;          /* 0x5C */
    f32 f60;          /* 0x60 */
    u8 pad64[0x04];
    u8 f68;           /* 0x68 */
    u8 pad69[0x07];
    u32 f70;          /* 0x70 */
    u32 f74;          /* 0x74 */
    u32 f78;          /* 0x78 */
    u32 f7C;          /* 0x7C */
    u32 f80;          /* 0x80 */
    u32 f84;          /* 0x84 */
    u32 f88;          /* 0x88 */
    u32 f8C;          /* 0x8C */
    s32 f90;          /* 0x90 */
    u32 f94;          /* 0x94 */
    f32 f98;          /* 0x98 */
    f32 f9C;          /* 0x9C */
    f32 fA0;          /* 0xA0 */
    f32 fA4;          /* 0xA4 */
    f32 fA8;          /* 0xA8 */
    f32 fAC;          /* 0xAC */
    f32 fB0;          /* 0xB0 */
    f32 fB4;          /* 0xB4 */
    f32 fB8;          /* 0xB8 */
    f32 fBC;          /* 0xBC */
    f32 fC0;          /* 0xC0 */
    f32 fC4;          /* 0xC4 */
    f32 fC8;          /* 0xC8 */
    u8 padCC[0x08];
    f32 fD4;          /* 0xD4 */
    s16 fD8;          /* 0xD8 */
    u8 padDA[0x36];
    u32 f110;         /* 0x110 */
    u8 pad114[0x0C];
    f32 f120;         /* 0x120 */
    f32 f124;         /* 0x124 */
    f32 f128;         /* 0x128 */
    u32 f12C;         /* 0x12C */
    u32 f130;         /* 0x130 */
    u32 f134;         /* 0x134 */
    u32 f138;         /* 0x138 */
    f32 f13C;         /* 0x13C */
    f32 f140;         /* 0x140 */
    u8 pad144[0x0C];
    void *f150;       /* 0x150 */
    void *f154;       /* 0x154 */
    void *f158;       /* 0x158 */
    f32 f15C;         /* 0x15C */
    f32 f160;         /* 0x160 */
    u32 f164;         /* 0x164 */
    u8 pad168[0x08];
    s32 f170;         /* 0x170 */
    u8 pad174[0x3C];
    s32 f1B0;         /* 0x1B0 */
    f32 f1B4;         /* 0x1B4 */
    f32 f1B8;         /* 0x1B8 */
    u8 pad1BC[0x04];
    u32 f1C0;         /* 0x1C0 */
    s32 f1C4;         /* 0x1C4 */
    u8 pad1C8[0x0C];
    CObj *f1D4[8];    /* 0x1D4 */
    u32 f1F4;         /* 0x1F4 */
    u8 pad1F8[0x18];
    f32 f210;         /* 0x210 */
    f32 f214;         /* 0x214 */
    f32 f218;         /* 0x218 */
    u8 pad21C[0x04];
    u32 f220;         /* 0x220 */
    u32 f224;         /* 0x224 */
    u32 f228;         /* 0x228 */
    f32 f22C;         /* 0x22C */
    f32 f230;         /* 0x230 */
};

__declspec(section ".data") extern u32 lbl_80226928[];
__declspec(section ".data") extern u8 lbl_802A2D0C[];
__declspec(section ".data") extern u32 lbl_802B2900[];
__declspec(section ".data") extern CObj *lbl_802B2B00[];

extern f32 lbl_80385B08;
extern u32 *lbl_80385D44;
extern s32 lbl_80385D48;
extern const f32 lbl_80387540;
extern const f32 lbl_80387544;
extern const f32 lbl_80387548;
extern const f32 lbl_8038754C;

void *fn_8003D1D4(void *, CObj *, s32, s32);

void fn_8003E14C(s32 idx, CArgs *args, CVec *vec, f32 ratio, u32 arg4) {
    void *obj;
    CObj *o;
    CObj *n;
    s32 i;
    f32 r;

    if (idx >= 5) {
        return;
    }
    if (args->count <= 0) {
        return;
    }
    if (vec->p0 == NULL) {
        return;
    }
    if (vec->p1 == NULL) {
        return;
    }
    if (vec->p2 == NULL) {
        return;
    }
    obj = lbl_802B2B00[idx];
    o = (CObj *)obj;
    if (obj == NULL) {
        return;
    }
    if (idx < 5 && obj != NULL) {
        ((CObj *)obj)->f68 = 4;
    }
    o->f110 = 0;
    for (i = 0; i < o->f170; i++) {
        lbl_80385D44[lbl_80385D48 + 14] = (u32)o->f1D4[i];
        lbl_80385D48++;
    }
    o->f120 = o->f210;
    o->f124 = o->f214;
    o->f128 = o->f218;
    o->f130 = o->f220;
    o->f134 = o->f224;
    o->f138 = o->f228;
    o->f13C = o->f22C;
    o->f140 = o->f230;
    o->f150 = vec->p0;
    o->f154 = vec->p1;
    o->f158 = vec->p2;
    if (lbl_80385B08 >= ratio) {
        r = lbl_80387540;
    } else {
        r = lbl_80385B08 / ratio;
    }
    o->f15C = lbl_80387544;
    o->f160 = r;
    o->f164 = arg4;
    for (i = 0; i < args->count; i++) {
        if ((n = (CObj *)fn_8003D1D4(&lbl_802B2900, o, -1, 0x400)) != NULL) {
            n->f06 |= 0x8000;
            n->f48 = lbl_80387544;
            n->f44 = lbl_80387544;
            n->f40 = lbl_80387544;
            n->f58 = 0;
            n->f54 = 0;
            n->f50 = 0;
            n->f5C = lbl_80387548;
            n->f60 = lbl_80387540;
            n->f70 = 0;
            n->f78 = idx;
            n->f7C = i;
            n->f80 = (u32)vec->p0;
            n->f84 = (u32)vec->p1;
            n->f88 = (u32)vec->p2;
            n->f8C = *(u32 *)vec->p0;
            n->f90 = *(u8 *)(lbl_802A2D0C + 2);
            n->fC0 = lbl_80387544;
            n->fC4 = lbl_80387544;
            n->f94 = lbl_80226928[0];
            n->f98 = *(f32 *)&lbl_80226928[1];
            n->f9C = *(f32 *)&lbl_80226928[2];
            n->fA0 = *(f32 *)&lbl_80226928[3];
            n->fA4 = *(f32 *)&lbl_80226928[4];
            if (n->f90 == 1) {
                n->fA8 = lbl_80387540;
                n->fAC = lbl_80387540;
                n->fB0 = lbl_80387544;
                n->fB4 = lbl_80387540;
                n->fB8 = lbl_80387544;
                n->fBC = lbl_80387544;
            } else {
                n->fA8 = *(f32 *)&lbl_80226928[5];
                n->fAC = *(f32 *)&lbl_80226928[6];
                n->fB0 = *(f32 *)&lbl_80226928[7];
                n->fB4 = *(f32 *)&lbl_80226928[8];
                n->fB8 = *(f32 *)&lbl_80226928[9];
                n->fBC = *(f32 *)&lbl_80226928[10];
            }
            n->fC8 = lbl_8038754C;
            n->fD4 = lbl_80387540;
            n->fD8 = -1;
            ((void (*)(CObj *))args->fn[i])(n);
        }
        o->f1D4[i] = n;
    }
    o->f170 = args->count;
    o->f1B4 = lbl_80387540;
    o->f1B8 = lbl_80387544;
    {
        s32 t = args->f04;
        o->f1C4 = t;
        o->f1B0 = t;
    }
    o->f1D4[o->f1B0]->f74 = 1;
    o->f1F4 = 0;
    o->f1C0 = 0;
}
