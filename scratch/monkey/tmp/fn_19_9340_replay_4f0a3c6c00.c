#include "types.h"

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
    u8 pad09[0x358 - 9];
} Ctl;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x154 - 0x21];
} Sub;

typedef struct {
    u8 pad00[0x2D];
    u8 f2D;
    u8 pad2E[0x39 - 0x2E];
    u8 f39;
    u8 pad3A[0x2F4 - 0x3A];
} Vec;

extern Ctl lbl_19_bss_18[];

u8 fn_19_9340(u16 key) {
    u8 *b = (u8 *) lbl_19_bss_18;
    Ctl *c = lbl_19_bss_18;
    u8 v0;
    u8 v1;
    u8 v2;

    if (key == 0x5015) {
        if (c[1].f06 == 0) {
            v0 = b[0x178];
        }
        if (c[1].f07 == 0) {
            v1 = b[0x1C4];
        }
        if (c[1].f08 == 0) {
            v2 = b[0x210];
        }
        return (v2 << 2) | (v1 << 1) | v0;
    }
    if (key == 0x4015) {
        u8 w0;
        u8 w1;
        u8 w2;
        u8 w3;
        u8 w4;
        w0 = b[0x24];
        if (c[1].f00 != 0) {
            w0 = c[1].f00 - 1;
        }
        w1 = b[0x70];
        if (c[1].f01 != 0) {
            w1 = c[1].f01 - 1;
        }
        w2 = b[0xBC];
        if (c[1].f02 != 0) {
            w2 = c[1].f02 - 1;
        }
        w3 = b[0x108];
        if (c[1].f03 != 0) {
            w3 = c[1].f03 - 1;
        }
        w4 = b[0x154];
        if (c[1].f04 != 0) {
            w4 = c[1].f04 - 1;
        }
        return (((Sub *) b)[1].f20 << 7) | (w4 << 4) | (w3 << 3) | (w2 << 2) | (w1 << 1) | w0;
    }
    switch (key & 0xFF) {
    case 0x90:
        return ((Vec *) b)[1].f2D;
    case 0x91:
        break;
    case 0x92:
        return ((Vec *) b)[1].f39;
    }
    return 0;
}
