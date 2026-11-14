#include "types.h"

typedef struct {
    u8 x;
    u8 y;
    s16 z;
    s16 w;
} Ent;

typedef struct {
    u32 a;
    s16 b;
    u16 pad;
    f32 c;
    Ent e[8];
    u8 t0;
    u8 t1;
    u8 t2;
} Tbl;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    s16 s4;
    s16 s6;
    u8 pad[8];
} Blk;

typedef struct {
    u8 pad00[0xC];
    u32 f0C;
    u8 pad10[8];
    s16 s18;
    f32 f1C;
    u8 b20;
    u8 b21;
    u8 pad22[2];
    Blk blk[8];
    u8 padA4[4];
    u8 bA8;
    u8 padA9;
    s16 sAA;
    s16 sAC;
    u8 bAE[4];
    u8 padB2[0xA];
    u32 wBC;
    u32 wC0;
    u32 wC4;
    u32 wC8;
} G;

extern "C" G lbl_802A2D20;
extern "C" Tbl lbl_802A2DFC;
extern "C" void *memset(void *, int, u32);

extern "C" void fn_8001DF1C(void) {
    s32 i = 0;

    memset(&lbl_802A2D20.blk[0], 0, 0x80);
    lbl_802A2D20.bA8 = 0;
    lbl_802A2D20.sAA = 0;
    lbl_802A2D20.sAC = 0;
    memset(lbl_802A2D20.bAE, 0, 4);

    lbl_802A2D20.wBC = 0;
    lbl_802A2D20.wC0 = 0;
    lbl_802A2D20.wC4 = 0;
    lbl_802A2D20.wC8 = 0;
    lbl_802A2D20.b20 = 0;
    lbl_802A2D20.b21 = 0;
    lbl_802A2D20.f0C = lbl_802A2DFC.a;
    lbl_802A2D20.s18 = lbl_802A2DFC.b;
    lbl_802A2D20.f1C = lbl_802A2DFC.c;

    while (i < 8) {
        memset(&lbl_802A2D20.blk[i], 0, 0x10);
        lbl_802A2D20.blk[i].b1 = lbl_802A2DFC.e[i].x;
        lbl_802A2D20.blk[i].b3 = lbl_802A2DFC.e[i].y;
        lbl_802A2D20.blk[i].s4 = lbl_802A2DFC.e[i].z;
        lbl_802A2D20.blk[i].s6 = lbl_802A2DFC.e[i].w;
        i++;
    }

    lbl_802A2D20.bAE[0] = lbl_802A2DFC.t0;
    lbl_802A2D20.bAE[1] = lbl_802A2DFC.t1;
    lbl_802A2D20.bAE[2] = lbl_802A2DFC.t2;
}
