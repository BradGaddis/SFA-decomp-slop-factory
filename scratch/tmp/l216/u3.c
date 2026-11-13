#include "types.h"

extern u8 lbl_19_bss_18[];

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 pad09[0x18 - 9];
} Ctl;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x24 - 0x21];
} Sub;

typedef struct {
    u8 pad00[0x24];
    u8 b24;
    u8 pad25[0x70 - 0x25];
    u8 b70;
    u8 pad71[0xbc - 0x71];
    u8 bbc;
    u8 padbd[0x108 - 0xbd];
    u8 b108;
    u8 pad109[0x154 - 0x109];
    Sub sub[1];
    u8 b178;
    u8 pad179[0x1c4 - 0x179];
    u8 b1c4;
    u8 pad1c5[0x210 - 0x1c5];
    u8 b210;
    u8 pad211[0x2f4 - 0x211];
    u8 t2f4[0x40];
    u8 pad334[0x358 - 0x334];
    Ctl ctl[1];
} Big;

#define G g

u8 fn_19_9340(u16 key) {
    Big *g = (Big *) lbl_19_bss_18;
    u8 v0;
    u8 v1;
    u8 v2;

    if (key == 0x5015) {
        if (G->ctl[0].f06 == 0) {
            v0 = G->b178;
        }
        if (G->ctl[0].f07 == 0) {
            v1 = G->b1c4;
        }
        if (G->ctl[0].f08 == 0) {
            v2 = G->b210;
        }
        return (v2 << 2) | (v1 << 1) | v0;
    }
    if (key == 0x4015) {
        u8 w0;
        u8 w1;
        u8 w2;
        u8 w3;
        u8 w4;
        w0 = G->b24;
        if (G->ctl[0].f00 != 0) {
            w0 = G->ctl[0].f00 - 1;
        }
        w1 = G->b70;
        if (G->ctl[0].f01 != 0) {
            w1 = G->ctl[0].f01 - 1;
        }
        w2 = G->bbc;
        if (G->ctl[0].f02 != 0) {
            w2 = G->ctl[0].f02 - 1;
        }
        w3 = G->b108;
        if (G->ctl[0].f03 != 0) {
            w3 = G->ctl[0].f03 - 1;
        }
        w4 = G->sub[0].pad00[0];
        if (G->ctl[0].f04 != 0) {
            w4 = G->ctl[0].f04 - 1;
        }
        return (G->sub[0].f20 << 7) | (w4 << 4) | (w3 << 3) | (w2 << 2) | (w1 << 1) | w0;
    }
    switch (key & 0xFF) {
        case 0x90:
            return G->t2f4[0x2D];
        case 0x92:
            return G->t2f4[0x39];
    }
    return 0;
}
