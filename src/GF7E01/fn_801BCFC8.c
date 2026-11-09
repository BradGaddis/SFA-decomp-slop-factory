#include "types.h"

typedef struct {
    /* 0x000 */ u8 pad_000[0x1D0];
    /* 0x1D0 */ s32 w;
    /* 0x1D4 */ s32 h;
    /* 0x1D8 */ u8 pad_1D8[0xAC];
    /* 0x284 */ u8 *src;
    /* 0x288 */ u8 pad_288[0x0C];
    /* 0x294 */ u8 *p294;
    /* 0x298 */ u32 v298;
    /* 0x29C */ u8 *p29C;
    /* 0x2A0 */ s16 v2A0;
    /* 0x2A2 */ s16 v2A2;
} Img;

void fn_801BCFC8(Img *a) {
    s32 cw;
    s32 hh;
    s32 ww;
    s32 ch;

    cw = (a->w + 0xF) / 16 * 16;
    hh = (cw + 0x1F) / 32 * 32;
    a->v2A2 = hh;
    ww = (cw / 2 + 0x1F) / 32 * 32;
    a->v2A0 = ww;
    ch = (a->h + 0xF) / 16 * 16;
    a->p29C = a->src;
    a->p294 = a->p29C + ch * hh;
    a->v298 = (u32)(a->p294 + ch / 2 * ww);
}
