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

u8 fn_19_9340(u16 key) {
    u8 *b = lbl_19_bss_18;
    Ctl *c;
    Sub *s;
    u8 v0;
    u8 v1;
    u8 v2;

    if (key == 0x5015) {
        c = (Ctl *) (b + 0x358);
        if (c->f06 == 0) {
            v0 = b[0x178];
        }
        c = (Ctl *) (b + 0x358);
        if (c->f07 == 0) {
            v1 = b[0x1C4];
        }
        c = (Ctl *) (b + 0x358);
        if (c->f08 == 0) {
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
        c = (Ctl *) (b + 0x358);
        if (c->f00 != 0) {
            w0 = c->f00 - 1;
        }
        w1 = b[0x70];
        c = (Ctl *) (b + 0x358);
        if (c->f01 != 0) {
            w1 = c->f01 - 1;
        }
        w2 = b[0xBC];
        c = (Ctl *) (b + 0x358);
        if (c->f02 != 0) {
            w2 = c->f02 - 1;
        }
        w3 = b[0x108];
        c = (Ctl *) (b + 0x358);
        if (c->f03 != 0) {
            w3 = c->f03 - 1;
        }
        w4 = b[0x154];
        c = (Ctl *) (b + 0x358);
        if (c->f04 != 0) {
            w4 = c->f04 - 1;
        }
        s = (Sub *) (b + 0x154);
        return (s->f20 << 7) | (w4 << 4) | (w3 << 3) | (w2 << 2) | (w1 << 1) | w0;
    }
    switch (key & 0xFF) {
    case 0x90:
        return b[0x321];
    case 0x91:
        break;
    case 0x92:
        return b[0x32D];
    }
    return 0;
}
