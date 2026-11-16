#include "types.h"

extern const f32 lbl_8038AE28;
extern const f32 lbl_8038AE2C;

#define RDF32(dst, s)                                                         \
    {                                                                         \
        u8 b[4];                                                              \
        b[3] = (s)[0];                                                        \
        b[2] = (s)[1];                                                        \
        b[1] = (s)[2];                                                        \
        b[0] = (s)[3];                                                        \
        (dst) = *(f32 *)(void *)b;                                            \
    }

#define RDU16(dst, s)                                                         \
    {                                                                         \
        u8 b[2];                                                              \
        b[0] = (s)[1];                                                        \
        b[1] = (s)[0];                                                        \
        (dst) = *(u16 *)(void *)b;                                            \
    }

void fn_801781FC(u8 *arg0, u8 *arg1, u8 *arg2) {
    u8 *hdr1;
    u8 *hdr2;
    u8 *p1;
    u8 *p2;
    u8 *d1;
    u8 *d2;
    s32 n1;
    s32 n2;
    u32 fmt;
    s32 t1;
    s32 t2;
    s32 i;
    s32 off;

    off = 0;
    for (i = 0; i < *(u16 *)(*(u8 **)arg1 + 2); i++) {
        hdr1 = *(u8 **)arg1;
        n1 = *(s32 *)(arg1 + 0x18);
        if (*(u16 *)hdr1 & 2) {
            if (*(u8 *)(*(u8 **)(arg1 + 8) + off + 7) & 2) {
                d1 = NULL;
                goto have1;
            }
        }
        if (*(u16 *)hdr1 & 4) {
            if (n1 != 0) {
                p1 = *(u8 **)(arg1 + 8) + off;
                if (*(u8 *)(p1 + 7) & 4) {
                    n1 = 0;
                } else {
                    fmt = (u32) * (u8 *)(hdr1 + 0xF) & 0xF;
                    if (!(fmt <= 1)) {
                        n1 = n1 / (s32)fmt;
                    }
                    d1 = (u8 *)(*(s32 *)(*(u8 **)(arg1 + 4) + 0xC) +
                                (n1 - 1) * *(u16 *)(hdr1 + 6) +
                                *(u32 *)(p1 + 8) + *(s32 *)(arg1 + 0x10));
                    goto have1;
                }
            }
        }
        t2 = *(u8 *)(hdr1 + 0xF) & 0xF;
        t1 = *(s32 *)(arg1 + 0x10);
        if (t2 == 0 || t2 == 1) {
            d1 = (u8 *)(*(u32 *)(*(u8 **)(arg1 + 8) + off + 0xC) +
                        n1 * *(s32 *)(*(u8 **)(arg1 + 4) + 0xC) + t1);
        } else {
            d1 = (u8 *)(*(u32 *)(*(u8 **)(arg1 + 8) + off + 0xC) +
                        (n1 / t2) * *(s32 *)(*(u8 **)(arg1 + 4) + 0xC) + t1);
        }
    have1:
        if (arg2 == NULL) {
            d2 = NULL;
        } else {
            u8 *cur;
            hdr2 = *(u8 **)arg2;
            n2 = *(s32 *)(arg2 + 0x18);
            if (*(u16 *)hdr2 & 2) {
                if (*(u8 *)(*(u8 **)(arg2 + 8) + off + 7) & 2) {
                    cur = NULL;
                    goto have2;
                }
            }
            if (*(u16 *)hdr2 & 4) {
                if (n2 != 0) {
                    p2 = *(u8 **)(arg2 + 8) + off;
                    if (*(u8 *)(p2 + 7) & 4) {
                        n2 = 0;
                    } else {
                        cur = (u8 *)(*(s32 *)(*(u8 **)(arg2 + 4) + 0xC) +
                                     (n2 - 1) * *(u16 *)(hdr2 + 6) +
                                     *(u32 *)(p2 + 8) + *(s32 *)(arg2 + 0x10));
                        goto have2;
                    }
                }
            }
            cur = (u8 *)(*(u32 *)(*(u8 **)(arg2 + 8) + off + 0xC) +
                         n2 * *(s32 *)(*(u8 **)(arg2 + 4) + 0xC) +
                         *(s32 *)(arg2 + 0x10));
        have2:
            d2 = cur;
        }
        p1 = *(u8 **)(arg1 + 8) + off;
        *(f32 *)(arg0 + 8) = lbl_8038AE2C;
        *(f32 *)(arg0 + 4) = lbl_8038AE2C;
        *(f32 *)(arg0 + 0) = lbl_8038AE2C;
        *(u16 *)(arg0 + 0x1C) = 0;
        *(u16 *)(arg0 + 0x1A) = 0;
        *(u16 *)(arg0 + 0x18) = 0;
        *(f32 *)(arg0 + 0x14) = lbl_8038AE28;
        *(f32 *)(arg0 + 0x10) = lbl_8038AE28;
        *(f32 *)(arg0 + 0x0C) = lbl_8038AE28;
        if (d1 == NULL) {
            if (d2 != NULL) {
                if (*(u8 *)(p1 + 4) == 7) {
                    RDF32(*(f32 *)(arg0 + 0), d2 + 0);
                    RDF32(*(f32 *)(arg0 + 4), d2 + 4);
                    RDF32(*(f32 *)(arg0 + 8), d2 + 8);
                }
            }
        } else {
            switch (*(u8 *)(p1 + 4)) {
            case 0:
                RDF32(*(f32 *)(arg0 + 0xC), d1 + 0);
                break;
            case 1:
                RDF32(*(f32 *)(arg0 + 0x10), d1 + 0);
                break;
            case 2:
                RDF32(*(f32 *)(arg0 + 0x14), d1 + 0);
                break;
            case 3:
                RDF32(*(f32 *)(arg0 + 0xC), d1 + 0);
                RDF32(*(f32 *)(arg0 + 0x10), d1 + 4);
                RDF32(*(f32 *)(arg0 + 0x14), d1 + 8);
                break;
            case 4:
                RDU16(*(u16 *)(arg0 + 0x18), d1 + 0);
                break;
            case 5:
                RDU16(*(u16 *)(arg0 + 0x1A), d1 + 0);
                break;
            case 6:
                RDU16(*(u16 *)(arg0 + 0x1C), d1 + 0);
                break;
            case 7:
                if (d2 != NULL) {
                    RDF32(*(f32 *)(arg0 + 0), d2 + 0);
                    RDF32(*(f32 *)(arg0 + 4), d2 + 4);
                    RDF32(*(f32 *)(arg0 + 8), d2 + 8);
                }
                t2 = *(u8 *)(*(u8 **)arg1 + 0xF) & 0xF;
                if (t2 < 6 && t2 >= 0) {
                    RDU16(*(u16 *)(arg0 + 0x18), d1 + 0);
                    RDU16(*(u16 *)(arg0 + 0x1A), d1 + 2);
                    RDU16(*(u16 *)(arg0 + 0x1C), d1 + 4);
                } else {
                    u16 a = d1[0];
                    u16 b = d1[1];
                    u16 c = d1[2];
                    u8 d = d1[3];
                    *(u16 *)(arg0 + 0x18) = (u16)((d << 8) | ((c >> 5) << 5));
                    *(u16 *)(arg0 + 0x1A) = (u16)(((c & 0x1F) << 11) | ((b >> 2) << 5));
                    *(u16 *)(arg0 + 0x1C) = (u16)(((b & 3) << 14) | (a << 6));
                }
                break;
            case 8:
                RDF32(*(f32 *)(arg0 + 0), d1 + 0);
                break;
            case 9:
                RDF32(*(f32 *)(arg0 + 4), d1 + 0);
                break;
            case 10:
                RDF32(*(f32 *)(arg0 + 8), d1 + 0);
                break;
            case 11:
                RDF32(*(f32 *)(arg0 + 0), d1 + 0);
                RDF32(*(f32 *)(arg0 + 4), d1 + 4);
                RDF32(*(f32 *)(arg0 + 8), d1 + 8);
                break;
            }
        }
        off += 0x10;
        arg0 += 0x20;
    }
}
