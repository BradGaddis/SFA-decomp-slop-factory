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
    u8 pad09[0x18 - 9];
} Ctl;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x24 - 0x21];
} Sub;

typedef struct {
    u8 key[0x20];
    u8 b20[0x4];
    u8 b24;
    u8 pad25[0x70 - 0x25];
    u8 b70;
    u8 pad71[0xbc - 0x71];
    u8 bbc;
    u8 padbd[0x108 - 0xbd];
    u8 b108;
    u8 pad109[0x154 - 0x109];
    Sub sub;
    u8 b178;
    u8 pad179[0x1c4 - 0x179];
    u8 b1c4;
    u8 pad1c5[0x210 - 0x1c5];
    u8 b210;
    u8 pad211[0x2f4 - 0x211];
    u8 t2f4[0x40];
    u8 pad334[0x358 - 0x334];
    Ctl ctl;
} Big;

extern Big lbl_19_bss_18;

u8 fn_19_9340(u16 key) {
    u8 v0;
    u8 v1;
    u8 v2;

    if (key == 0x5015) {
        if (lbl_19_bss_18.ctl.f06 == 0) {
            v0 = lbl_19_bss_18.b178;
        }
        if (lbl_19_bss_18.ctl.f07 == 0) {
            v1 = lbl_19_bss_18.b1c4;
        }
        if (lbl_19_bss_18.ctl.f08 == 0) {
            v2 = lbl_19_bss_18.b210;
        }
        return (v2 << 2) | (v1 << 1) | v0;
    }
    if (key == 0x4015) {
        u8 w0;
        u8 w1;
        u8 w2;
        u8 w3;
        u8 w4;
        w0 = lbl_19_bss_18.b24;
        if (lbl_19_bss_18.ctl.f00 != 0) {
            w0 = lbl_19_bss_18.ctl.f00 - 1;
        }
        w1 = lbl_19_bss_18.b70;
        if (lbl_19_bss_18.ctl.f01 != 0) {
            w1 = lbl_19_bss_18.ctl.f01 - 1;
        }
        w2 = lbl_19_bss_18.bbc;
        if (lbl_19_bss_18.ctl.f02 != 0) {
            w2 = lbl_19_bss_18.ctl.f02 - 1;
        }
        w3 = lbl_19_bss_18.b108;
        if (lbl_19_bss_18.ctl.f03 != 0) {
            w3 = lbl_19_bss_18.ctl.f03 - 1;
        }
        w4 = lbl_19_bss_18.sub.pad00[0];
        if (lbl_19_bss_18.ctl.f04 != 0) {
            w4 = lbl_19_bss_18.ctl.f04 - 1;
        }
        return (lbl_19_bss_18.sub.f20 << 7) | (w4 << 4) | (w3 << 3) | (w2 << 2) | (w1 << 1) | w0;
    }
    switch (key & 0xFF) {
        case 0x90:
            return lbl_19_bss_18.t2f4[0x2D];
        case 0x92:
            return lbl_19_bss_18.t2f4[0x39];
    }
    return 0;
}
